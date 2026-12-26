// @file LogOpener.cpp
// Реализация открытия файла лога и безопасной прокрутки редактора в конец.

#include "LogOpener.h"

#include <cwchar>
#include <filesystem>
#include <string>

#include <windows.h>
#include <shellapi.h>
#include <shlwapi.h>

namespace mylogger
{
namespace
{
constexpr wchar_t kVerbOpenReadonly[] = L"openreadonly";
constexpr wchar_t kVerbOpen[] = L"open";
constexpr DWORD kForegroundPollMs = 50;
constexpr DWORD kPathBufferSize = 1024;

/// @brief Возвращает путь к исполняемому файлу обработчика `.txt` по умолчанию.
/// @return Полный путь к exe либо пустая строка, если ассоциация недоступна.
std::wstring getDefaultTextEditorExecutable()
{
    wchar_t buffer[kPathBufferSize] = {};
    DWORD size = kPathBufferSize;
    const HRESULT hr = AssocQueryStringW(
        ASSOCF_NONE,
        ASSOCSTR_EXECUTABLE,
        L".txt",
        L"open",
        buffer,
        &size);
    if (FAILED(hr))
    {
        return {};
    }
    return std::wstring(buffer);
}

/// @brief Проверяет, что процесс с указанным PID запущен из заданного exe-файла.
/// @param processId PID процесса.
/// @param executablePath Ожидаемый полный путь к exe.
/// @return true, если путь к образу процесса совпадает с ожидаемым.
bool processMatchesExecutable(DWORD processId, const std::wstring& executablePath)
{
    if (processId == 0 || executablePath.empty())
    {
        return false;
    }

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (process == nullptr)
    {
        return false;
    }

    wchar_t imagePath[kPathBufferSize] = {};
    DWORD size = kPathBufferSize;
    const BOOL isQueried = QueryFullProcessImageNameW(process, 0, imagePath, &size);
    CloseHandle(process);
    if (!isQueried)
    {
        return false;
    }

    return _wcsicmp(imagePath, executablePath.c_str()) == 0;
}

/// @brief Проверяет, что активное окно — окно редактора с открытым файлом лога.
/// @param window Хэндл активного окна.
/// @param launchedProcessId PID процесса, возвращённый ShellExecuteExW (может быть 0).
/// @param editorExecutable Путь к exe обработчика `.txt` по умолчанию (может быть пустым).
/// @param fileName Имя файла лога для проверки в заголовке окна.
/// @return true, если окно принадлежит редактору и показывает файл лога.
bool isEditorForegroundWindow(
    HWND window,
    DWORD launchedProcessId,
    const std::wstring& editorExecutable,
    const std::wstring& fileName)
{
    if (window == nullptr || fileName.empty())
    {
        return false;
    }

    wchar_t title[1024] = {};
    if (GetWindowTextW(window, title, static_cast<int>(_countof(title))) <= 0)
    {
        return false;
    }
    if (StrStrIW(title, fileName.c_str()) == nullptr)
    {
        return false;
    }

    DWORD windowProcessId = 0;
    GetWindowThreadProcessId(window, &windowProcessId);
    if (canSendScrollToProcess(launchedProcessId, windowProcessId))
    {
        return true;
    }

    // Одноэкземплярный редактор (например, уже запущенный Notepad++): ShellExecuteExW
    // возвращает короткоживущий лаунчер, а окно принадлежит существующему процессу редактора.
    return processMatchesExecutable(windowProcessId, editorExecutable);
}

/// @brief Запускает ShellExecuteExW с указанным verb.
/// @param logPath Путь к файлу лога.
/// @param verb Глагол запуска.
/// @param processHandle Получает хэндл процесса (может быть nullptr).
/// @param processId Получает PID процесса (0, если хэндл недоступен).
/// @return true при успешном запуске.
bool shellOpen(
    const std::wstring& logPath,
    const wchar_t* verb,
    HANDLE& processHandle,
    DWORD& processId)
{
    processHandle = nullptr;
    processId = 0;

    SHELLEXECUTEINFOW info{};
    info.cbSize = sizeof(info);
    info.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI;
    info.lpVerb = verb;
    info.lpFile = logPath.c_str();
    info.nShow = SW_SHOWNORMAL;

    if (!ShellExecuteExW(&info))
    {
        if (info.hProcess != nullptr)
        {
            CloseHandle(info.hProcess);
        }
        return false;
    }

    processHandle = info.hProcess;
    if (processHandle != nullptr)
    {
        processId = GetProcessId(processHandle);
    }
    return true;
}

/// @brief Ждёт, пока активным станет окно редактора с файлом лога.
/// @param processId PID процесса из ShellExecuteExW (может быть 0).
/// @param editorExecutable Путь к exe обработчика `.txt` по умолчанию.
/// @param fileName Имя файла лога.
/// @param timeoutMs Таймаут ожидания, мс.
/// @return true, если активное окно принадлежит редактору и показывает файл лога.
bool waitForEditorForeground(
    DWORD processId,
    const std::wstring& editorExecutable,
    const std::wstring& fileName,
    std::uint32_t timeoutMs)
{
    if (timeoutMs == 0)
    {
        return false;
    }

    const ULONGLONG deadline = GetTickCount64() + timeoutMs;
    while (GetTickCount64() < deadline)
    {
        if (isEditorForegroundWindow(
                GetForegroundWindow(),
                processId,
                editorExecutable,
                fileName))
        {
            return true;
        }

        Sleep(kForegroundPollMs);
    }

    return false;
}

/// @brief Отправляет синтетическое сочетание Ctrl+End через SendInput.
void sendCtrlEnd()
{
    INPUT inputs[4]{};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = VK_END;
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = VK_END;
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, inputs, sizeof(INPUT));
}
}

bool canSendScrollToProcess(
    std::uint32_t targetProcessId,
    std::uint32_t foregroundProcessId) noexcept
{
    return targetProcessId != 0 && targetProcessId == foregroundProcessId;
}

LogOpenStatus openLogFile(const std::wstring& logPath, std::uint32_t scrollTimeoutMs)
{
    if (logPath.empty())
    {
        return LogOpenStatus::LaunchFailed;
    }

    HANDLE processHandle = nullptr;
    DWORD processId = 0;
    if (!shellOpen(logPath, kVerbOpenReadonly, processHandle, processId))
    {
        if (!shellOpen(logPath, kVerbOpen, processHandle, processId))
        {
            return LogOpenStatus::LaunchFailed;
        }
    }

    const std::wstring fileName = std::filesystem::path(logPath).filename().wstring();
    const std::wstring editorExecutable = getDefaultTextEditorExecutable();

    if (waitForEditorForeground(processId, editorExecutable, fileName, scrollTimeoutMs))
    {
        // Финальная проверка непосредственно перед вводом: не отправлять чужому окну.
        if (isEditorForegroundWindow(
                GetForegroundWindow(),
                processId,
                editorExecutable,
                fileName))
        {
            sendCtrlEnd();
        }
    }

    if (processHandle != nullptr)
    {
        CloseHandle(processHandle);
    }

    return LogOpenStatus::Success;
}
}
