// @file PasswordGuard.cpp
// Реализация определения полей пароля (ES_PASSWORD) и разбора ключа -no-secret.

#include "PasswordGuard.h"

#include <cwchar>

#include <windows.h>

namespace mylogger
{
namespace
{
constexpr wchar_t kDisableSecretSwitch[] = L"-no-secret";
}

bool isPasswordStyle(long style) noexcept
{
    return (style & ES_PASSWORD) != 0;
}

bool isPasswordFieldFocused() noexcept
{
    const HWND foreground = GetForegroundWindow();
    if (foreground == nullptr)
    {
        return false;
    }

    const DWORD foregroundThread = GetWindowThreadProcessId(foreground, nullptr);
    if (foregroundThread == 0)
    {
        return false;
    }

    GUITHREADINFO threadInfo{};
    threadInfo.cbSize = sizeof(threadInfo);
    if (!GetGUIThreadInfo(foregroundThread, &threadInfo) || threadInfo.hwndFocus == nullptr)
    {
        return false;
    }

    const LONG_PTR style = GetWindowLongPtrW(threadInfo.hwndFocus, GWL_STYLE);
    return isPasswordStyle(static_cast<long>(style));
}

bool isSecretProtectionDisabled(int argc, const wchar_t* const* argv) noexcept
{
    if (argc <= 0 || argv == nullptr)
    {
        return false;
    }

    for (int i = 1; i < argc; ++i)
    {
        if (argv[i] != nullptr && _wcsicmp(argv[i], kDisableSecretSwitch) == 0)
        {
            return true;
        }
    }
    return false;
}

PasswordGuard::PasswordGuard(bool enabled) noexcept
    : m_enabled(enabled)
{
}

bool PasswordGuard::isEnabled() const noexcept
{
    return m_enabled;
}

void PasswordGuard::setEnabled(bool enabled) noexcept
{
    m_enabled = enabled;
}

bool PasswordGuard::shouldBlockInput() const noexcept
{
    return m_enabled && isPasswordFieldFocused();
}
}
