// @file App.cpp
// Реализация каркаса GUI-приложения: single instance, TaskDialog, скрытое окно, цикл сообщений.

#include "App.h"

#include <string>

#include <windows.h>

#include "LogPath.h"
#include "SingleInstance.h"
#include "StartupDialog.h"

#ifndef MYLOGGER_VERSION
#define MYLOGGER_VERSION "1.0.0"
#endif

namespace mylogger
{
namespace
{
constexpr wchar_t kWindowClassName[] = L"MyLoggerHiddenWindow";
constexpr wchar_t kMutexName[] = L"MyLogger";

/// @brief Возвращает версию приложения в виде широкой строки.
/// @return Версия приложения.
std::wstring appVersion()
{
    constexpr char kVersion[] = MYLOGGER_VERSION;
    return std::wstring(kVersion, kVersion + sizeof(kVersion) - 1);
}

/// @brief Возвращает заголовок приложения с версией.
/// @return Строка `MyLogger <версия>`.
std::wstring appTitle()
{
    return L"MyLogger " + appVersion();
}

/// @brief Показывает фатальную ошибку в UI-потоке (MessageBox на английском).
/// @param message Текст ошибки на английском.
/// @param errorCode Код ошибки WinAPI (0 — не выводить).
void showFatalError(const std::wstring& message, unsigned long errorCode = 0)
{
    std::wstring text = message;
    if (errorCode != 0)
    {
        text += L"\n\nError code: " + std::to_wstring(errorCode);
    }

    MessageBoxW(
        nullptr,
        text.c_str(),
        appTitle().c_str(),
        MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
}

/// @brief Класс приложения: владеет мьютексом, окном и классом окна.
class Application
{
public:
    /// @brief Конструктор.
    /// @param instance Экземпляр приложения.
    explicit Application(HINSTANCE instance) : m_instance(instance)
    {
    }

    ~Application()
    {
        cleanup();
    }

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    /// @brief Выполняет полный цикл запуска и работы приложения.
    /// @return Код выхода процесса.
    int run();

    /// @brief Обрабатывает сообщения скрытого окна.
    /// @param hwnd Хэндл окна.
    /// @param msg Сообщение.
    /// @param wParam Параметр сообщения.
    /// @param lParam Параметр сообщения.
    /// @return Результат обработки сообщения.
    LRESULT handleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
    /// @brief Регистрирует класс и создаёт скрытое top-level окно.
    /// @param errorMessage Текст ошибки на английском при неудаче.
    /// @param errorCode Код ошибки WinAPI при неудаче.
    /// @return true, если окно создано.
    bool createHiddenWindow(std::wstring& errorMessage, unsigned long& errorCode);

    /// @brief Освобождает окно, класс окна и мьютекс (идемпотентно).
    void cleanup() noexcept;

    HINSTANCE m_instance = nullptr;         // Экземпляр приложения.
    SingleInstance m_singleInstance;        // Защита от второго экземпляра.
    HWND m_window = nullptr;                // Скрытое top-level окно.
    bool m_classRegistered = false;         // Класс окна зарегистрирован этим объектом.
    int m_exitCode = 0;                     // Код выхода процесса.
};

/// @brief Процедура окна скрытого top-level окна.
/// @param hwnd Хэндл окна.
/// @param msg Сообщение.
/// @param wParam Параметр сообщения.
/// @param lParam Параметр сообщения.
/// @return Результат обработки сообщения.
LRESULT CALLBACK windowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_NCCREATE)
    {
        const auto* createStruct = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(
            hwnd,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(createStruct->lpCreateParams));
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    auto* app = reinterpret_cast<Application*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (app != nullptr)
    {
        return app->handleMessage(hwnd, msg, wParam, lParam);
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool Application::createHiddenWindow(std::wstring& errorMessage, unsigned long& errorCode)
{
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = &windowProc;
    windowClass.hInstance = m_instance;
    windowClass.lpszClassName = kWindowClassName;

    if (RegisterClassExW(&windowClass) == 0)
    {
        const DWORD lastError = GetLastError();
        if (lastError != ERROR_CLASS_ALREADY_EXISTS)
        {
            errorMessage = L"Failed to register the application window class. MyLogger will exit.";
            errorCode = static_cast<unsigned long>(lastError);
            return false;
        }
    }
    else
    {
        m_classRegistered = true;
    }

    // Скрытое top-level окно (не message-only), чтобы позже получать TaskbarCreated для трея.
    m_window = CreateWindowExW(
        0,
        kWindowClassName,
        appTitle().c_str(),
        WS_OVERLAPPED,
        0,
        0,
        0,
        0,
        nullptr,
        nullptr,
        m_instance,
        this);
    if (m_window == nullptr)
    {
        errorMessage = L"Failed to create the hidden application window. MyLogger will exit.";
        errorCode = static_cast<unsigned long>(GetLastError());
        return false;
    }

    return true;
}

LRESULT Application::handleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        m_window = nullptr;
        PostQuitMessage(0);
        return 0;

    case WM_QUERYENDSESSION:
        return TRUE;

    case WM_ENDSESSION:
        if (wParam != FALSE)
        {
            DestroyWindow(hwnd);
        }
        return 0;

    case kMsgAppFatalError:
    {
        const unsigned long errorCode = static_cast<unsigned long>(wParam);
        m_exitCode = 1;
        showFatalError(L"An error occurred while writing the log file. MyLogger will exit.", errorCode);
        DestroyWindow(hwnd);
        return 0;
    }

    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

void Application::cleanup() noexcept
{
    if (m_window != nullptr)
    {
        DestroyWindow(m_window);
        m_window = nullptr;
    }

    if (m_classRegistered)
    {
        UnregisterClassW(kWindowClassName, m_instance);
        m_classRegistered = false;
    }

    m_singleInstance.release();
}

int Application::run()
{
    const SingleInstanceResult instanceResult = m_singleInstance.acquire(kMutexName);
    if (instanceResult.status == SingleInstanceStatus::AlreadyRunning)
    {
        // Вторая копия тихо завершается с кодом 0.
        return 0;
    }
    if (instanceResult.status == SingleInstanceStatus::Failed)
    {
        showFatalError(
            L"Failed to create the single-instance mutex. MyLogger will exit.",
            instanceResult.errorCode);
        return 1;
    }

    const LogPathResult logPath = getLogFilePath();
    if (!logPath.isSuccess())
    {
        std::wstring message = L"Failed to determine the log file path. ";
        if (logPath.status == LogPathStatus::DocumentsUnavailable)
        {
            message += L"The Documents folder is unavailable.";
        }
        else
        {
            message += L"The user name is unavailable.";
        }
        message += L" MyLogger will exit.";
        showFatalError(message, logPath.errorCode);
        return 1;
    }

    const StartupDialogResult dialogResult = showStartupDialog(
        m_instance,
        nullptr,
        logPath.path,
        appVersion());
    if (dialogResult == StartupDialogResult::Exit)
    {
        // Выход без установки хука и без записи лога.
        return 0;
    }
    if (dialogResult == StartupDialogResult::Failed)
    {
        showFatalError(L"Failed to show the startup dialog. MyLogger will exit.");
        return 1;
    }

    std::wstring errorMessage;
    unsigned long errorCode = 0;
    if (!createHiddenWindow(errorMessage, errorCode))
    {
        showFatalError(errorMessage, errorCode);
        return 1;
    }

    MSG msg{};
    for (;;)
    {
        const BOOL getMessageResult = GetMessageW(&msg, nullptr, 0, 0);
        if (getMessageResult == -1)
        {
            showFatalError(
                L"Failed to retrieve window messages. MyLogger will exit.",
                static_cast<unsigned long>(GetLastError()));
            m_exitCode = 1;
            break;
        }
        if (getMessageResult == 0)
        {
            break;
        }

        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return m_exitCode;
}
}

int runApplication(HINSTANCE instance, int showCommand)
{
    (void)showCommand;

    try
    {
        Application app(instance);
        return app.run();
    }
    catch (...)
    {
        showFatalError(L"An unexpected error occurred. MyLogger will exit.");
        return 1;
    }
}
}
