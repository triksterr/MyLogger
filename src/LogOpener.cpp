// @file LogOpener.cpp
// Реализация открытия файла лога и безопасной прокрутки редактора в конец.

#include "LogOpener.h"

#include <windows.h>
#include <shellapi.h>

namespace mylogger
{
namespace
{
constexpr wchar_t kVerbOpenReadonly[] = L"openreadonly";
constexpr wchar_t kVerbOpen[] = L"open";
constexpr DWORD kForegroundPollMs = 50;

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

/// @brief Ждёт, пока активным станет окно процесса редактора (или процесс завершится/таймаут).
/// @param processHandle Хэндл процесса редактора (может быть nullptr).
/// @param processId PID процесса редактора.
/// @param timeoutMs Таймаут ожидания, мс.
/// @return true, если активное окно принадлежит процессу редактора.
bool waitForEditorForeground(HANDLE processHandle, DWORD processId, std::uint32_t timeoutMs)
{
    if (processId == 0 || timeoutMs == 0)
    {
        return false;
    }

    const ULONGLONG deadline = GetTickCount64() + timeoutMs;
    while (GetTickCount64() < deadline)
    {
        if (processHandle != nullptr && WaitForSingleObject(processHandle, 0) == WAIT_OBJECT_0)
        {
            // Процесс-лаунчер завершился — безопасно не отправлять ввод.
            return false;
        }

        HWND foreground = GetForegroundWindow();
        DWORD foregroundPid = 0;
        if (foreground != nullptr)
        {
            GetWindowThreadProcessId(foreground, &foregroundPid);
        }
        if (canSendScrollToProcess(processId, foregroundPid))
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

    if (processHandle != nullptr)
    {
        if (waitForEditorForeground(processHandle, processId, scrollTimeoutMs))
        {
            // Финальная проверка непосредственно перед вводом: не отправлять чужому окну.
            HWND foreground = GetForegroundWindow();
            DWORD foregroundPid = 0;
            if (foreground != nullptr)
            {
                GetWindowThreadProcessId(foreground, &foregroundPid);
            }
            if (canSendScrollToProcess(processId, foregroundPid))
            {
                sendCtrlEnd();
            }
        }
        CloseHandle(processHandle);
    }

    return LogOpenStatus::Success;
}
}
