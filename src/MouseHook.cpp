// @file MouseHook.cpp
// Реализация чистых помощников и низкоуровневого хука мыши.

#include "MouseHook.h"

#include <windows.h>

#ifndef LLMHF_LOWER_IL_INJECTED
#define LLMHF_LOWER_IL_INJECTED 0x00000002
#endif

namespace mylogger
{
namespace
{
/// @brief Активный экземпляр хука мыши (колбэк WH_MOUSE_LL статический).
MouseHook* s_activeMouseHook = nullptr;
}

bool isSupportedMouseButtonDown(UINT message) noexcept
{
    switch (message)
    {
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
    case WM_XBUTTONDOWN:
        return true;
    default:
        return false;
    }
}

bool buildMouseButtonEvent(
    UINT message,
    DWORD flags,
    std::uint32_t modifiers,
    std::uint32_t toggles,
    const LocalTime& wallTime,
    std::uint64_t monotonicMs,
    WriterEvent& event) noexcept
{
    if (!isSupportedMouseButtonDown(message))
    {
        return false;
    }

    if ((flags & (LLMHF_INJECTED | LLMHF_LOWER_IL_INJECTED)) != 0)
    {
        return false;
    }

    event = WriterEvent{};
    event.type = WriterEventType::MouseButton;
    event.wallTime = wallTime;
    event.monotonicMs = monotonicMs;
    event.vkCode = static_cast<std::uint32_t>(message);
    event.flags = static_cast<std::uint32_t>(flags);
    event.modifiers = modifiers;
    event.toggles = toggles;
    return true;
}

MouseHook::~MouseHook()
{
    stop();
}

bool MouseHook::start(
    LogWriter& writer,
    const KeyboardStateTracker& state,
    const PasswordGuard* passwordGuard)
{
    if (m_hook != nullptr || s_activeMouseHook != nullptr)
    {
        return false;
    }

    m_writer = &writer;
    m_state = &state;
    m_passwordGuard = passwordGuard;

    HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, &MouseHook::hookProc, GetModuleHandleW(nullptr), 0);
    if (hook == nullptr)
    {
        m_writer = nullptr;
        m_state = nullptr;
        m_passwordGuard = nullptr;
        return false;
    }

    m_hook = hook;
    s_activeMouseHook = this;
    return true;
}

void MouseHook::stop()
{
    if (s_activeMouseHook == this)
    {
        s_activeMouseHook = nullptr;
    }
    if (m_hook != nullptr)
    {
        UnhookWindowsHookEx(m_hook);
        m_hook = nullptr;
    }
    m_writer = nullptr;
    m_state = nullptr;
    m_passwordGuard = nullptr;
}

bool MouseHook::isInstalled() const noexcept
{
    return m_hook != nullptr;
}

LRESULT CALLBACK MouseHook::hookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION && s_activeMouseHook != nullptr)
    {
        s_activeMouseHook->handleMouseEvent(wParam, *reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam));
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

void MouseHook::handleMouseEvent(WPARAM wParam, const MSLLHOOKSTRUCT& data) noexcept
{
    if (m_writer == nullptr || m_state == nullptr)
    {
        return;
    }

    if (m_passwordGuard != nullptr && m_passwordGuard->shouldBlockInput()
        && isSupportedMouseButtonDown(static_cast<UINT>(wParam)))
    {
        // Клик в поле пароля: не добавляем разделитель и закрываем активный блок.
        m_writer->flushActiveBlock();
        return;
    }

    WriterEvent event;
    if (!buildMouseButtonEvent(
            static_cast<UINT>(wParam),
            data.flags,
            getSystemModifiers(),
            m_state->toggles(),
            getCurrentLocalTime(),
            static_cast<std::uint64_t>(GetTickCount64()),
            event))
    {
        return;
    }

    m_writer->postEvent(event);
}
}
