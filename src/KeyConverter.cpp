// @file KeyConverter.cpp
// Реализация классификации и преобразования событий клавиатуры/мыши.

#include "KeyConverter.h"

#include <string>
#include <utility>

#include <windows.h>

#ifndef LLKHF_INJECTED
#define LLKHF_INJECTED 0x00000010
#endif

namespace mylogger
{
namespace
{
/// @brief Проверяет, является ли виртуальная клавиша модификатором.
/// @param vk Виртуальный код клавиши.
/// @return true для Shift/Ctrl/Alt/Win (общих и левых/правых).
bool isModifierKey(UINT vk)
{
    return vk == VK_SHIFT || vk == VK_LSHIFT || vk == VK_RSHIFT
        || vk == VK_CONTROL || vk == VK_LCONTROL || vk == VK_RCONTROL
        || vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU
        || vk == VK_LWIN || vk == VK_RWIN;
}

/// @brief Проверяет, является ли клавиша навигационной (разделителем).
/// @param vk Виртуальный код клавиши.
/// @return true для стрелок, Home, End, PageUp, PageDown.
bool isNavigationKey(UINT vk)
{
    return vk == VK_LEFT || vk == VK_RIGHT || vk == VK_UP || vk == VK_DOWN
        || vk == VK_HOME || vk == VK_END || vk == VK_PRIOR || vk == VK_NEXT;
}

/// @brief Проверяет, является ли клавиша игнорируемой служебной.
/// @param vk Виртуальный код клавиши.
/// @return true для Backspace/Del/Insert, F-клавиш, Escape, CapsLock/NumLock/ScrollLock и т.п.
bool isIgnoredKey(UINT vk)
{
    if (vk >= VK_F1 && vk <= VK_F24)
    {
        return true;
    }

    switch (vk)
    {
    case VK_BACK:
    case VK_CLEAR:
    case VK_ESCAPE:
    case VK_PAUSE:
    case VK_CAPITAL:
    case VK_NUMLOCK:
    case VK_SCROLL:
    case VK_SNAPSHOT:
    case VK_INSERT:
    case VK_DELETE:
    case VK_HELP:
    case VK_APPS:
    case VK_SLEEP:
    case VK_CANCEL:
    case VK_PACKET:
    case VK_PROCESSKEY:
        return true;
    default:
        return false;
    }
}

/// @brief Заполняет 256-байтовое состояние клавиатуры из модификаторов/тоглов события.
/// @param event Сырое событие клавиатуры.
/// @param keyState Массив состояния клавиатуры (256 байт).
void buildKeyboardState(const WriterEvent& event, BYTE keyState[256])
{
    ZeroMemory(keyState, 256);

    if ((event.modifiers & KeyModifier::kShift) != 0)
    {
        keyState[VK_SHIFT] = 0x80;
    }
    if ((event.modifiers & KeyModifier::kCtrl) != 0)
    {
        keyState[VK_CONTROL] = 0x80;
    }
    if ((event.modifiers & KeyModifier::kAlt) != 0)
    {
        keyState[VK_MENU] = 0x80;
    }
    if ((event.toggles & KeyToggle::kCapsLock) != 0)
    {
        keyState[VK_CAPITAL] = 0x01;
    }
    if ((event.toggles & KeyToggle::kNumLock) != 0)
    {
        keyState[VK_NUMLOCK] = 0x01;
    }
    if ((event.toggles & KeyToggle::kScrollLock) != 0)
    {
        keyState[VK_SCROLL] = 0x01;
    }
}

/// @brief Преобразует печатаемую клавишу в текст через ToUnicodeEx.
/// @param event Сырое событие клавиатуры.
/// @return KeyAction::Text с печатаемыми символами либо Ignore.
KeyTranslation translatePrintable(const WriterEvent& event)
{
    KeyTranslation result;

    // Инъектированный Unicode-символ свитчера раскладки (KEYEVENTF_UNICODE): scanCode содержит символ.
    if (static_cast<UINT>(event.vkCode) == VK_PACKET)
    {
        const wchar_t ch = static_cast<wchar_t>(event.scanCode & 0xFFFFu);
        if (ch >= 0x20 && ch != 0x7F)
        {
            result.action = KeyAction::Text;
            result.text.assign(1, ch);
        }
        return result;
    }

    BYTE keyState[256] = {};
    buildKeyboardState(event, keyState);

    HKL layout = reinterpret_cast<HKL>(event.hkl);
    if (layout == nullptr)
    {
        layout = GetKeyboardLayout(0);
    }

    wchar_t buffer[8] = {};
    const int count = ToUnicodeEx(
        static_cast<UINT>(event.vkCode),
        static_cast<UINT>(event.scanCode),
        keyState,
        buffer,
        static_cast<int>(sizeof(buffer) / sizeof(buffer[0])),
        0,
        layout);
    if (count <= 0)
    {
        // count < 0 — dead key (символ ещё не завершён), count == 0 — нет символа.
        return result;
    }

    std::wstring text;
    text.reserve(static_cast<size_t>(count));
    for (int i = 0; i < count; ++i)
    {
        const wchar_t ch = buffer[i];
        if (ch >= 0x20 && ch != 0x7F)
        {
            text.push_back(ch);
        }
    }

    if (text.empty())
    {
        return result;
    }

    result.action = KeyAction::Text;
    result.text = std::move(text);
    return result;
}
}

KeyClass classifyKey(const WriterEvent& event)
{
    if (event.type == WriterEventType::MouseButton)
    {
        return ((event.modifiers & KeyModifier::kMask) == 0)
            ? KeyClass::Separator
            : KeyClass::Ignore;
    }

    if (event.type == WriterEventType::Clipboard)
    {
        return KeyClass::Ignore;
    }

    // Инъектированные события: учитываем только исправления свитчеров раскладки
    // (Backspace и Unicode-символы VK_PACKET), остальная синтетика игнорируется.
    if ((event.flags & LLKHF_INJECTED) != 0)
    {
        const UINT vk = static_cast<UINT>(event.vkCode);
        if (vk == VK_BACK)
        {
            return KeyClass::Backspace;
        }
        if (vk == VK_PACKET)
        {
            return KeyClass::Printable;
        }
        return KeyClass::Ignore;
    }

    const std::uint32_t modifiers = event.modifiers & KeyModifier::kMask;
    if ((modifiers & KeyModifier::kWin) != 0)
    {
        return KeyClass::Ignore;
    }

    const UINT vk = static_cast<UINT>(event.vkCode);
    if (isModifierKey(vk))
    {
        return KeyClass::Ignore;
    }

    if (vk == VK_RETURN)
    {
        // Shift+Enter трактуется как Enter; Ctrl/Alt+Enter и Win+Enter игнорируются.
        return (modifiers == 0 || modifiers == KeyModifier::kShift)
            ? KeyClass::Enter
            : KeyClass::Ignore;
    }

    if (vk == VK_TAB)
    {
        return (modifiers == 0) ? KeyClass::Tab : KeyClass::Ignore;
    }

    if (isNavigationKey(vk))
    {
        return (modifiers == 0) ? KeyClass::Separator : KeyClass::Ignore;
    }

    if (isIgnoredKey(vk))
    {
        return KeyClass::Ignore;
    }

    if ((modifiers & (KeyModifier::kCtrl | KeyModifier::kAlt)) != 0)
    {
        const bool isCtrlAlt = (modifiers & KeyModifier::kCtrl) != 0
            && (modifiers & KeyModifier::kAlt) != 0;
        return isCtrlAlt ? KeyClass::Printable : KeyClass::Ignore;
    }

    return KeyClass::Printable;
}

KeyTranslation KeyConverter::translate(const WriterEvent& event) const
{
    KeyTranslation result;

    switch (classifyKey(event))
    {
    case KeyClass::Enter:
        result.action = KeyAction::Enter;
        return result;
    case KeyClass::Tab:
        result.action = KeyAction::Tab;
        return result;
    case KeyClass::Separator:
        result.action = KeyAction::Separator;
        return result;
    case KeyClass::Backspace:
        result.action = KeyAction::Backspace;
        return result;
    case KeyClass::Printable:
        return translatePrintable(event);
    case KeyClass::Ignore:
    default:
        return result;
    }
}
}
