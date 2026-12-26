// @file App.cpp
// Реализация каркаса GUI-приложения: single instance, TaskDialog, скрытое окно, цикл сообщений.

#include "App.h"

#include <atomic>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

#include <windows.h>

#include "ClipboardMonitor.h"
#include "KeyConverter.h"
#include "KeyboardHook.h"
#include "LogFormatter.h"
#include "LogOpener.h"
#include "LogPath.h"
#include "LogWriter.h"
#include "MouseHook.h"
#include "PasswordGuard.h"
#include "SingleInstance.h"
#include "StartupDialog.h"
#include "TrayIcon.h"

#ifndef MYLOGGER_VERSION
#define MYLOGGER_VERSION "1.0.0"
#endif

namespace mylogger
{
namespace
{
constexpr wchar_t kWindowClassName[] = L"MyLoggerHiddenWindow";
constexpr wchar_t kMutexName[] = L"MyLogger";
constexpr char kVersion[] = MYLOGGER_VERSION;

/// @brief Возвращает версию приложения в виде узкой строки.
/// @return Версия приложения.
std::string_view appVersionString()
{
    return std::string_view(kVersion, sizeof(kVersion) - 1);
}

/// @brief Возвращает версию приложения в виде широкой строки.
/// @return Версия приложения.
std::wstring appVersion()
{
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
        text += L"\n\nError code: " + std::to_wstring(errorCode);


    MessageBoxW(
        nullptr,
        text.c_str(),
        appTitle().c_str(),
        MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
}

/// @brief Показывает предупреждение о некритичной ошибке в UI-потоке (на английском).
/// @param message Текст предупреждения на английском.
void showWarning(const std::wstring& message)
{
    MessageBoxW(
        nullptr,
        message.c_str(),
        appTitle().c_str(),
        MB_OK | MB_ICONWARNING | MB_SETFOREGROUND);
}

/// @brief Класс приложения: владеет мьютексом, окном и классом окна.
class Application
{
public:
    /// @brief Конструктор.
    /// @param instance Экземпляр приложения.
    /// @param secretProtectionEnabled Включена ли защита секретов.
    explicit Application(HINSTANCE instance, bool secretProtectionEnabled)
        : m_instance(instance)
        , m_passwordGuard(secretProtectionEnabled)
        , m_writer(
              [this](const WriterEvent& event)
              {
                  return m_keyConverter.translate(event);
              },
              [this](LogFileStatus status)
              {
                  reportWriterError(status);
              })
        , m_clipboardMonitor(m_writer, 10, m_passwordGuard.isEnabled())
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

    /// @brief Обрабатывает двойной клик/Open file: flush лога и открытие в редакторе.
    void handleOpenFile();

    /// @brief Пробрасывает ошибку записи из потока-писателя в UI-поток через PostMessage.
    /// @param status Статус ошибки файлового писателя.
    void reportWriterError(LogFileStatus status);

    /// @brief Обрабатывает переключение канала клавиатуры из меню трея.
    /// @param enabled Новое состояние пункта Keyboard.
    void handleKeyboardToggled(bool enabled);

    /// @brief Обрабатывает переключение канала буфера обмена из меню трея.
    /// @param enabled Новое состояние пункта Clipboard.
    void handleClipboardToggled(bool enabled);

    /// @brief Инициирует штатное завершение приложения.
    void requestExit() const;

    /// @brief Освобождает приём событий, трей, писатель, окно, класс окна и мьютекс (идемпотентно).
    void cleanup() noexcept;

    HINSTANCE m_instance = nullptr;            // Экземпляр приложения.
    SingleInstance m_singleInstance;           // Защита от второго экземпляра.
    PasswordGuard m_passwordGuard;             // Защита секретов (ES_PASSWORD, форматы буфера).
    KeyConverter m_keyConverter;               // Конвертер событий клавиатуры/мыши.
    LogWriter m_writer;                        // Поток-писатель лога.
    ClipboardMonitor m_clipboardMonitor;       // Мониторинг буфера обмена.
    HWND m_window = nullptr;                   // Скрытое top-level окно.
    std::atomic<HWND> m_notifyWindow{nullptr}; // Окно для PostMessage из потока-писателя.
    KeyboardHook m_keyboardHook;               // Хук клавиатуры.
    MouseHook m_mouseHook;                     // Хук мыши.
    TrayIcon m_tray;                           // Иконка приложения в трее.
    std::wstring m_logPath;                    // Полный путь к файлу лога.
    UINT m_taskbarCreatedMessage = 0;          // Зарегистрированное сообщение TaskbarCreated.
    bool m_classRegistered = false;            // Класс окна зарегистрирован этим объектом.
    bool m_keyboardEnabled = true;             // Состояние канала клавиатуры (сессия).
    bool m_clipboardEnabled = true;            // Состояние канала буфера обмена (сессия).
    int m_exitCode = 0;                        // Код выхода процесса.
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

void Application::handleOpenFile()
{
    if (m_logPath.empty())
    {
        return;
    }

    // Перед открытием активный блок и файл лога должны быть сброшены на диск.
    if (!m_writer.flushActiveBlockAndWait())
    {
        showWarning(L"Failed to flush the log file before opening.");
        return;
    }

    if (openLogFile(m_logPath) != LogOpenStatus::Success)
    {
        showWarning(L"Failed to open the log file in the default editor.");
    }
}

void Application::reportWriterError(LogFileStatus status)
{
    HWND window = m_notifyWindow.load(std::memory_order_acquire);
    if (window != nullptr)
    {
        PostMessageW(
            window,
            kMsgAppFatalError,
            static_cast<WPARAM>(status),
            0);
    }
}

void Application::handleKeyboardToggled(bool enabled)
{
    m_keyboardEnabled = enabled;
    if (!enabled)
    {
        // Снятие Keyboard: приём событий клавиатуры/мыши остановлен,
        // активный текстовый блок немедленно закрывается и сбрасывается на диск.
        m_mouseHook.stop();
        m_keyboardHook.stop();
        m_writer.flushActiveBlock();
        return;
    }

    if (!m_keyboardHook.start(m_writer, &m_passwordGuard))
    {
        m_keyboardEnabled = false;
        m_tray.setKeyboardEnabled(false);
        showWarning(L"Failed to install the keyboard hook. Keyboard logging remains disabled.");
        return;
    }
    if (!m_mouseHook.start(m_writer, m_keyboardHook.state(), &m_passwordGuard))
    {
        m_keyboardHook.stop();
        m_keyboardEnabled = false;
        m_tray.setKeyboardEnabled(false);
        showWarning(L"Failed to install the mouse hook. Keyboard logging remains disabled.");
    }
}

void Application::handleClipboardToggled(bool enabled)
{
    if (!enabled)
    {
        // Снятие Clipboard: события WM_CLIPBOARDUPDATE игнорируются, активный текстовый блок не затрагивается.
        m_clipboardEnabled = false;
        return;
    }

    if (!m_clipboardMonitor.isListening())
    {
        if (!m_clipboardMonitor.start(m_window))
        {
            m_clipboardEnabled = false;
            m_tray.setClipboardEnabled(false);
            showWarning(L"Failed to enable clipboard monitoring. Clipboard logging remains disabled.");
            return;
        }
    }

    m_clipboardEnabled = true;
}

void Application::requestExit() const
{
    if (m_window != nullptr)
    {
        PostMessageW(m_window, WM_CLOSE, 0, 0);
    }
}

LRESULT Application::handleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (m_taskbarCreatedMessage != 0 && msg == m_taskbarCreatedMessage)
    {
        // Ошибка повторного добавления иконки не прерывает логирование.
        m_tray.restore();
        return 0;
    }

    switch (msg)
    {
    case kMsgTrayCallback:
        m_tray.handleCallbackMessage(wParam, lParam);
        return 0;

    case WM_CLIPBOARDUPDATE:
        if (m_clipboardEnabled)
        {
            m_clipboardMonitor.handleClipboardUpdate();
        }
        return 0;

    case WM_CLOSE:
        m_tray.remove();
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        m_notifyWindow.store(nullptr, std::memory_order_release);
        m_window = nullptr;
        PostQuitMessage(0);
        return 0;

    case WM_QUERYENDSESSION:
        return TRUE;

    case WM_ENDSESSION:
        if (wParam != FALSE)
        {
            m_tray.remove();
            DestroyWindow(hwnd);
        }
        return 0;

    case kMsgAppFatalError:
    {
        const unsigned long errorCode = static_cast<unsigned long>(wParam);
        m_exitCode = 1;
        m_tray.remove();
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
    m_notifyWindow.store(nullptr, std::memory_order_release);
    m_tray.remove();
    m_clipboardMonitor.stop();
    m_mouseHook.stop();
    m_keyboardHook.stop();
    m_writer.stop();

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
        return 0; // Вторая копия тихо завершается с кодом 0.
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
    m_logPath = logPath.path;

    const StartupDialogResult dialogResult = showStartupDialog(
        m_instance,
        nullptr,
        logPath.path,
        appVersion());
    if (dialogResult == StartupDialogResult::Exit)
    {
        return 0; // Выход без установки хука и без записи лога.
    }
    if (dialogResult == StartupDialogResult::Failed)
    {
        showFatalError(L"Failed to show the startup dialog. MyLogger will exit.");
        return 1;
    }

    std::wstring errorMessage;
    unsigned long errorCode = 0;;
    if (!createHiddenWindow(errorMessage, errorCode))
    {
        showFatalError(errorMessage, errorCode);
        return 1;
    }

    m_notifyWindow.store(m_window, std::memory_order_release);

    const LogWriterStatus writerStatus = m_writer.start(
        logPath.path,
        appVersionString(),
        getCurrentLocalTime());
    if (writerStatus != LogWriterStatus::Success)
    {
        std::wstring message = L"Failed to start the log writer. MyLogger will exit.";
        if (writerStatus == LogWriterStatus::LogOpenFailed)
        {
            message = L"Failed to open the log file. MyLogger will exit.";
        }
        else if (writerStatus == LogWriterStatus::LogWriteFailed)
        {
            message = L"Failed to write the log file header. MyLogger will exit.";
        }
        else if (writerStatus == LogWriterStatus::ThreadStartFailed)
        {
            message = L"Failed to start the writer thread. MyLogger will exit.";
        }
        showFatalError(message);
        return 1;
    }

    if (!m_keyboardHook.start(m_writer, &m_passwordGuard))
    {
        showFatalError(L"Failed to install the keyboard hook. MyLogger will exit.");
        return 1;
    }
    if (!m_mouseHook.start(m_writer, m_keyboardHook.state(), &m_passwordGuard))
    {
        showFatalError(L"Failed to install the mouse hook. MyLogger will exit.");
        return 1;
    }

    if (!m_clipboardMonitor.start(m_window))
    {
        // Некритичная ошибка: предупреждение, канал Clipboard отключён, клавиатура продолжает работать.
        m_clipboardEnabled = false;
        showWarning(L"Failed to enable clipboard monitoring. Clipboard logging is disabled. "
                    L"Keyboard logging will continue.");
    }

    m_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");

    TrayIconCallbacks trayCallbacks;
    trayCallbacks.onOpenFile = [this]()
    {
        handleOpenFile();
    };
    trayCallbacks.onKeyboardToggled = [this](bool enabled)
    {
        handleKeyboardToggled(enabled);
    };
    trayCallbacks.onClipboardToggled = [this](bool enabled)
    {
        handleClipboardToggled(enabled);
    };
    trayCallbacks.onExit = [this]()
    {
        requestExit();
    };

    if (!m_tray.add(m_window, m_instance, appTitle(), std::move(trayCallbacks)))
    {
        showFatalError(L"Failed to add the tray icon. MyLogger will exit.");
        return 1;
    }
    m_tray.setKeyboardEnabled(m_keyboardEnabled);
    m_tray.setClipboardEnabled(m_clipboardEnabled);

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

int runApplication(HINSTANCE instance, int showCommand, bool secretProtectionEnabled)
{
    (void)showCommand;

    try
    {
        // Application содержит LogWriter с очередью событий (~295 КБ) — размещаем в куче, а не на стеке.
        auto app = std::make_unique<Application>(instance, secretProtectionEnabled);
        return app->run();
    }
    catch (...)
    {
        showFatalError(L"An unexpected error occurred. MyLogger will exit.");
        return 1;
    }
}
}
