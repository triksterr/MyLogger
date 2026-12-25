// @file TrayIcon.h
// Иконка приложения в системном трее и её контекстное меню.

#pragma once

#include <functional>
#include <string>

#include <windows.h>

namespace mylogger
{
/// @brief Сообщение окну о событиях иконки в трее.
constexpr UINT kMsgTrayCallback = WM_APP + 2;

/// @brief Колбэки действий пользователя в контекстном меню и на иконке трея.
struct TrayIconCallbacks
{
    std::function<void()> onOpenFile;              // Двойной клик или пункт Open file.
    std::function<void(bool)> onKeyboardToggled;   // Переключение пункта Keyboard.
    std::function<void(bool)> onClipboardToggled;  // Переключение пункта Clipboard.
    std::function<void()> onExit;                  // Пункт Exit.
};

/// @brief Иконка приложения в трее с контекстным меню.
class TrayIcon
{
public:
    TrayIcon() = default;
    ~TrayIcon();

    TrayIcon(const TrayIcon&) = delete;
    TrayIcon& operator=(const TrayIcon&) = delete;

    /// @brief Добавляет иконку в трей (NIM_ADD).
    /// @param owner Окно-владелец, получающее сообщения иконки.
    /// @param instance Экземпляр приложения для загрузки иконки.
    /// @param tooltip Всплывающая подсказка иконки.
    /// @param callbacks Колбэки действий пользователя.
    /// @return true при успешном добавлении иконки.
    bool add(
        HWND owner,
        HINSTANCE instance,
        const std::wstring& tooltip,
        TrayIconCallbacks callbacks);

    /// @brief Удаляет иконку из трея (NIM_DELETE, идемпотентно).
    void remove() noexcept;

    /// @brief Восстанавливает иконку после перезапуска Explorer (NIM_ADD).
    /// @return true при успешном восстановлении.
    bool restore();

    /// @brief Проверяет, добавлена ли иконка в трей.
    /// @return true, если иконка добавлена.
    bool isAdded() const noexcept;

    /// @brief Проверяет, включён ли канал клавиатуры в меню.
    /// @return true, если пункт Keyboard отмечен.
    bool isKeyboardEnabled() const noexcept;

    /// @brief Проверяет, включён ли канал буфера обмена в меню.
    /// @return true, если пункт Clipboard отмечен.
    bool isClipboardEnabled() const noexcept;

    /// @brief Устанавливает состояние пункта Keyboard без вызова колбэка.
    /// @param enabled Новое состояние галочки.
    void setKeyboardEnabled(bool enabled) noexcept;

    /// @brief Устанавливает состояние пункта Clipboard без вызова колбэка.
    /// @param enabled Новое состояние галочки.
    void setClipboardEnabled(bool enabled) noexcept;

    /// @brief Обрабатывает сообщение иконки трея (kMsgTrayCallback).
    /// @param wParam Параметр сообщения (идентификатор иконки).
    /// @param lParam Событие мыши над иконкой (WM_LBUTTONDBLCLK, WM_RBUTTONUP и т.п.).
    void handleCallbackMessage(WPARAM wParam, LPARAM lParam);

private:
    /// @brief Показывает контекстное меню и обрабатывает выбранный пункт.
    void showContextMenu();

    /// @brief Выполняет команду контекстного меню.
    /// @param command Идентификатор выбранного пункта меню.
    void handleCommand(UINT command);

    NOTIFYICONDATAW m_data{};        // Данные иконки трея.
    TrayIconCallbacks m_callbacks;   // Колбэки действий пользователя.
    bool m_added = false;            // Признак добавленной иконки.
    bool m_keyboardEnabled = true;   // Состояние пункта Keyboard (только текущая сессия).
    bool m_clipboardEnabled = true;  // Состояние пункта Clipboard (только текущая сессия).
};
}
