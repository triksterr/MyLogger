// @file MouseHook.h
// Низкоуровневый хук мыши (только нажатия кнопок) и чистые помощники классификации.

#pragma once

#include <cstdint>

#include "KeyboardHook.h"
#include "LogWriter.h"
#include "PasswordGuard.h"

namespace mylogger
{
/// @brief Проверяет, является ли сообщение мыши нажатием поддерживаемой кнопки.
/// @param message Сообщение мыши (WM_*BUTTONDOWN).
/// @return true для левой/правой/средней/X кнопки.
bool isSupportedMouseButtonDown(UINT message) noexcept;

/// @brief Формирует POD-событие нажатия кнопки мыши.
/// @param message Сообщение мыши.
/// @param flags Флаги MSLLHOOKSTRUCT (проверяется синтетический ввод).
/// @param modifiers Маска модификаторов на момент клика.
/// @param toggles Маска переключателей на момент клика.
/// @param wallTime Локальное время события.
/// @param monotonicMs Монотонное время события, мс.
/// @param event Получатель события.
/// @return true, если событие сформировано; false для игнорируемого/синтетического события.
bool buildMouseButtonEvent(
    UINT message,
    DWORD flags,
    std::uint32_t modifiers,
    std::uint32_t toggles,
    const LocalTime& wallTime,
    std::uint64_t monotonicMs,
    WriterEvent& event) noexcept;

/// @brief Глобальный низкоуровневый хук мыши (WH_MOUSE_LL).
class MouseHook
{
public:
    MouseHook() = default;
    ~MouseHook();

    MouseHook(const MouseHook&) = delete;
    MouseHook& operator=(const MouseHook&) = delete;

    /// @brief Устанавливает хук мыши.
    /// @param writer Поток-писатель, получающий POD-события.
    /// @param state Трекер состояния клавиатуры (тоглы; модификаторы читаются из ОС).
    /// @param passwordGuard Защита секретов (может быть nullptr).
    /// @return true при успешной установке хука.
    bool start(
        LogWriter& writer,
        const KeyboardStateTracker& state,
        const PasswordGuard* passwordGuard = nullptr);

    /// @brief Снимает хук (идемпотентно).
    void stop();

    /// @brief Проверяет, установлен ли хук.
    /// @return true, если хук установлен.
    bool isInstalled() const noexcept;

private:
    /// @brief Статический колбэк низкоуровневого хука мыши.
    /// @param nCode Код хука.
    /// @param wParam Сообщение мыши.
    /// @param lParam Указатель на MSLLHOOKSTRUCT.
    /// @return Результат CallNextHookEx.
    static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);

    /// @brief Обрабатывает событие мыши без аллокаций и блокировок.
    /// @param wParam Сообщение мыши.
    /// @param data Данные MSLLHOOKSTRUCT.
    void handleMouseEvent(WPARAM wParam, const MSLLHOOKSTRUCT& data) noexcept;

    LogWriter* m_writer = nullptr;                  ///< Поток-писатель (не владеет).
    const KeyboardStateTracker* m_state = nullptr;  ///< Состояние клавиатуры (не владеет).
    const PasswordGuard* m_passwordGuard = nullptr; ///< Защита секретов (не владеет).
    HHOOK m_hook = nullptr;                         ///< Хэндл установленного хука.
};
}
