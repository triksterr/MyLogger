// @file TrayIcon.cpp
// Реализация иконки приложения в системном трее и её контекстного меню.

#include "TrayIcon.h"

#include <cwchar>
#include <utility>

#include <windows.h>

#include "resource.h"

namespace mylogger
{
namespace
{
constexpr UINT kIconId = 1;
constexpr UINT kCmdOpenFile = 1;
constexpr UINT kCmdKeyboard = 2;
constexpr UINT kCmdClipboard = 3;
constexpr UINT kCmdExit = 4;

constexpr wchar_t kMenuOpenFile[] = L"Open file";
constexpr wchar_t kMenuKeyboard[] = L"Keyboard";
constexpr wchar_t kMenuClipboard[] = L"Clipboard";
constexpr wchar_t kMenuExit[] = L"Exit";
}

TrayIcon::~TrayIcon()
{
    remove();
}

bool TrayIcon::add(
    HWND owner,
    HINSTANCE instance,
    const std::wstring& tooltip,
    TrayIconCallbacks callbacks)
{
    if (m_added)
    {
        return true;
    }

    m_callbacks = std::move(callbacks);
    m_keyboardEnabled = true;
    m_clipboardEnabled = true;

    m_data = {};
    m_data.cbSize = sizeof(m_data);
    m_data.hWnd = owner;
    m_data.uID = kIconId;
    m_data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    m_data.uCallbackMessage = kMsgTrayCallback;

    HICON icon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_APP_ICON));
    if (icon == nullptr)
    {
        icon = LoadIconW(nullptr, IDI_APPLICATION);
    }
    m_data.hIcon = icon;

    wcsncpy_s(m_data.szTip, _countof(m_data.szTip), tooltip.c_str(), _TRUNCATE);

    if (!Shell_NotifyIconW(NIM_ADD, &m_data))
    {
        m_callbacks = {};
        return false;
    }

    m_added = true;
    return true;
}

void TrayIcon::remove() noexcept
{
    if (m_added)
    {
        Shell_NotifyIconW(NIM_DELETE, &m_data);
        m_added = false;
    }
}

bool TrayIcon::restore()
{
    if (m_data.hWnd == nullptr)
    {
        return false;
    }

    if (!Shell_NotifyIconW(NIM_ADD, &m_data))
    {
        return false;
    }

    m_added = true;
    return true;
}

bool TrayIcon::isAdded() const noexcept
{
    return m_added;
}

bool TrayIcon::isKeyboardEnabled() const noexcept
{
    return m_keyboardEnabled;
}

bool TrayIcon::isClipboardEnabled() const noexcept
{
    return m_clipboardEnabled;
}

void TrayIcon::setKeyboardEnabled(bool enabled) noexcept
{
    m_keyboardEnabled = enabled;
}

void TrayIcon::setClipboardEnabled(bool enabled) noexcept
{
    m_clipboardEnabled = enabled;
}

void TrayIcon::handleCallbackMessage(WPARAM wParam, LPARAM lParam)
{
    (void)wParam;

    switch (static_cast<UINT>(lParam))
    {
    case WM_LBUTTONDBLCLK:
        if (m_callbacks.onOpenFile)
        {
            m_callbacks.onOpenFile();
        }
        break;

    case WM_RBUTTONUP:
    case WM_CONTEXTMENU:
        showContextMenu();
        break;

    default:
        break;
    }
}

void TrayIcon::showContextMenu()
{
    HMENU menu = CreatePopupMenu();
    if (menu == nullptr)
    {
        return;
    }

    AppendMenuW(menu, MF_STRING, kCmdOpenFile, kMenuOpenFile);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(
        menu,
        MF_STRING | (m_keyboardEnabled ? MF_CHECKED : MF_UNCHECKED),
        kCmdKeyboard,
        kMenuKeyboard);
    AppendMenuW(
        menu,
        MF_STRING | (m_clipboardEnabled ? MF_CHECKED : MF_UNCHECKED),
        kCmdClipboard,
        kMenuClipboard);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, kCmdExit, kMenuExit);

    POINT cursor{};
    if (!GetCursorPos(&cursor))
    {
        DestroyMenu(menu);
        return;
    }

    SetForegroundWindow(m_data.hWnd);
    const UINT command = static_cast<UINT>(TrackPopupMenuEx(
        menu,
        TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY,
        cursor.x,
        cursor.y,
        m_data.hWnd,
        nullptr));
    // Документированный приём: закрывает меню при клике вне него.
    PostMessageW(m_data.hWnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    if (command != 0)
    {
        handleCommand(command);
    }
}

void TrayIcon::handleCommand(UINT command)
{
    switch (command)
    {
    case kCmdOpenFile:
        if (m_callbacks.onOpenFile)
        {
            m_callbacks.onOpenFile();
        }
        break;

    case kCmdKeyboard:
        m_keyboardEnabled = !m_keyboardEnabled;
        if (m_callbacks.onKeyboardToggled)
        {
            m_callbacks.onKeyboardToggled(m_keyboardEnabled);
        }
        break;

    case kCmdClipboard:
        m_clipboardEnabled = !m_clipboardEnabled;
        if (m_callbacks.onClipboardToggled)
        {
            m_callbacks.onClipboardToggled(m_clipboardEnabled);
        }
        break;

    case kCmdExit:
        if (m_callbacks.onExit)
        {
            m_callbacks.onExit();
        }
        break;

    default:
        break;
    }
}
}
