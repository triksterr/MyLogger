// @file KeyboardHook.cpp
// Реализация трекера состояния клавиатуры и низкоуровневого хука клавиатуры.

#include "KeyboardHook.h"

#include <windows.h>

#ifndef LLKHF_LOWER_IL_INJECTED
#define LLKHF_LOWER_IL_INJECTED 0x00000002
#endif

namespace mylogger
{
namespace
{
/// @brief Активный экземпляр хука клавиатуры (колбэк WH_KEYBOARD_LL статический).
KeyboardHook* s_activeKeyboardHook = nullptr;

/// @brief Проверяет нажатие клавиши по асинхронному состоянию ОС.
/// @param vk Виртуальный код клавиши.
/// @return true, если клавиша нажата.
bool isKeyDownAsync(int vk) noexcept
{
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}
}

std::uint32_t getSystemModifiers() noexcept
{
    std::uint32_t result = 0;
    if (isKeyDownAsync(VK_LSHIFT) || isKeyDownAsync(VK_RSHIFT) || isKeyDownAsync(VK_SHIFT))
    {
        result |= KeyModifier::kShift;
    }
    if (isKeyDownAsync(VK_LCONTROL) || isKeyDownAsync(VK_RCONTROL) || isKeyDownAsync(VK_CONTROL))
    {
        result |= KeyModifier::kCtrl;
    }
    if (isKeyDownAsync(VK_LMENU) || isKeyDownAsync(VK_RMENU) || isKeyDownAsync(VK_MENU))
    {
        result |= KeyModifier::kAlt;
    }
    if (isKeyDownAsync(VK_LWIN) || isKeyDownAsync(VK_RWIN))
    {
        result |= KeyModifier::kWin;
    }
    return result;
}

KeyboardStateTracker::KeyboardStateTracker(bool capsLock, bool numLock, bool scrollLock) noexcept
    : m_capsLock(capsLock)
    , m_numLock(numLock)
    , m_scrollLock(scrollLock)
{
}

void KeyboardStateTracker::update(std::uint32_t vkCode, bool isKeyDown) noexcept
{
    switch (vkCode)
    {
    case VK_LSHIFT:
        m_leftShift = isKeyDown;
        break;
    case VK_RSHIFT:
        m_rightShift = isKeyDown;
        break;
    case VK_SHIFT:
        m_genericShift = isKeyDown;
        break;
    case VK_LCONTROL:
        m_leftCtrl = isKeyDown;
        break;
    case VK_RCONTROL:
        m_rightCtrl = isKeyDown;
        break;
    case VK_CONTROL:
        m_genericCtrl = isKeyDown;
        break;
    case VK_LMENU:
        m_leftAlt = isKeyDown;
        break;
    case VK_RMENU:
        m_rightAlt = isKeyDown;
        break;
    case VK_MENU:
        m_genericAlt = isKeyDown;
        break;
    case VK_LWIN:
        m_leftWin = isKeyDown;
        break;
    case VK_RWIN:
        m_rightWin = isKeyDown;
        break;
    case VK_CAPITAL:
        if (isKeyDown && !m_capsDown)
        {
            m_capsLock = !m_capsLock;
        }
        m_capsDown = isKeyDown;
        break;
    case VK_NUMLOCK:
        if (isKeyDown && !m_numDown)
        {
            m_numLock = !m_numLock;
        }
        m_numDown = isKeyDown;
        break;
    case VK_SCROLL:
        if (isKeyDown && !m_scrollDown)
        {
            m_scrollLock = !m_scrollLock;
        }
        m_scrollDown = isKeyDown;
        break;
    default:
        break;
    }
}

std::uint32_t KeyboardStateTracker::modifiers() const noexcept
{
    std::uint32_t result = 0;
    if (m_leftShift || m_rightShift || m_genericShift)
    {
        result |= KeyModifier::kShift;
    }
    if (m_leftCtrl || m_rightCtrl || m_genericCtrl)
    {
        result |= KeyModifier::kCtrl;
    }
    if (m_leftAlt || m_rightAlt || m_genericAlt)
    {
        result |= KeyModifier::kAlt;
    }
    if (m_leftWin || m_rightWin)
    {
        result |= KeyModifier::kWin;
    }
    return result;
}

std::uint32_t KeyboardStateTracker::toggles() const noexcept
{
    std::uint32_t result = 0;
    if (m_capsLock)
    {
        result |= KeyToggle::kCapsLock;
    }
    if (m_numLock)
    {
        result |= KeyToggle::kNumLock;
    }
    if (m_scrollLock)
    {
        result |= KeyToggle::kScrollLock;
    }
    return result;
}

KeyboardHook::~KeyboardHook()
{
    stop();
}

bool KeyboardHook::start(LogWriter& writer, const PasswordGuard* passwordGuard)
{
    if (m_hook != nullptr || s_activeKeyboardHook != nullptr)
    {
        return false;
    }

    m_state = KeyboardStateTracker(
        (GetKeyState(VK_CAPITAL) & 0x0001) != 0,
        (GetKeyState(VK_NUMLOCK) & 0x0001) != 0,
        (GetKeyState(VK_SCROLL) & 0x0001) != 0);
    m_writer = &writer;
    m_passwordGuard = passwordGuard;

    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, &KeyboardHook::hookProc, GetModuleHandleW(nullptr), 0);
    if (hook == nullptr)
    {
        m_writer = nullptr;
        m_passwordGuard = nullptr;
        return false;
    }

    m_hook = hook;
    s_activeKeyboardHook = this;
    return true;
}

void KeyboardHook::stop()
{
    if (s_activeKeyboardHook == this)
    {
        s_activeKeyboardHook = nullptr;
    }
    if (m_hook != nullptr)
    {
        UnhookWindowsHookEx(m_hook);
        m_hook = nullptr;
    }
    m_writer = nullptr;
    m_passwordGuard = nullptr;
}

bool KeyboardHook::isInstalled() const noexcept
{
    return m_hook != nullptr;
}

const KeyboardStateTracker& KeyboardHook::state() const noexcept
{
    return m_state;
}

LRESULT CALLBACK KeyboardHook::hookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION && s_activeKeyboardHook != nullptr)
    {
        s_activeKeyboardHook->handleKeyEvent(wParam, *reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam));
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

void KeyboardHook::handleKeyEvent(WPARAM wParam, const KBDLLHOOKSTRUCT& data) noexcept
{
    const bool isDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
    const bool isUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);
    if (!isDown && !isUp)
    {
        return;
    }

    const bool isInjected = (data.flags & (LLKHF_INJECTED | LLKHF_LOWER_IL_INJECTED)) != 0;
    if (isInjected)
    {
        // Учитываем только исправления свитчеров раскладки: инъектированные Backspace
        // и Unicode-символы (VK_PACKET); состояние клавиатуры они не меняют.
        if (!isDown || m_writer == nullptr || (data.vkCode != VK_BACK && data.vkCode != VK_PACKET))
        {
            return;
        }
    }
    else
    {
        m_state.update(data.vkCode, isDown);
        if (!isDown || m_writer == nullptr)
        {
            return;
        }
    }

    if (m_passwordGuard != nullptr && m_passwordGuard->shouldBlockInput())
    {
        // Фокус в поле пароля: не логируем ввод и принудительно закрываем активный блок.
        m_writer->flushActiveBlock();
        return;
    }

    WriterEvent event;
    event.wallTime = getCurrentLocalTime();
    event.monotonicMs = static_cast<std::uint64_t>(GetTickCount64());
    event.vkCode = data.vkCode;
    event.scanCode = data.scanCode;
    event.flags = data.flags;

    const HWND foreground = GetForegroundWindow();
    const DWORD foregroundThread = GetWindowThreadProcessId(foreground, nullptr);
    const HKL layout = GetKeyboardLayout(foregroundThread);
    event.hkl = reinterpret_cast<std::uintptr_t>(layout);

    // Синхронизация модификаторов с ОС: потерянный/перехваченный keyup не должен
    // приводить к «залипанию» Shift/Ctrl/Alt/Win. Тоглы (CapsLock/NumLock/ScrollLock)
    // ведутся трекером по физическим нажатиям (младший бит GetAsyncKeyState — не тогл).
    event.modifiers = getSystemModifiers();
    event.toggles = m_state.toggles();

    m_writer->postEvent(event);
}
}
