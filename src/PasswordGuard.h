// @file PasswordGuard.h
// Best-effort защита секретов: пауза ввода в полях пароля и отключающий ключ CLI.

#pragma once

#include <cstdint>

namespace mylogger
{
/// @brief Проверяет, что стиль окна содержит ES_PASSWORD.
/// @param style Стиль окна (GWL_STYLE).
/// @return true, если установлен бит ES_PASSWORD.
bool isPasswordStyle(long style) noexcept;

/// @brief Проверяет, что фокус сейчас находится в стандартном поле пароля (ES_PASSWORD).
/// @return true, если активный контрол foreground-окна имеет стиль ES_PASSWORD.
bool isPasswordFieldFocused() noexcept;

/// @brief Проверяет наличие ключа командной строки `-no-secret`.
/// @param argc Количество аргументов командной строки.
/// @param argv Массив аргументов (первый — имя программы).
/// @return true, если защита секретов отключена ключом `-no-secret`.
bool isSecretProtectionDisabled(int argc, const wchar_t* const* argv) noexcept;

/// @brief Настройка защиты секретов на текущий запуск.
class PasswordGuard
{
public:
    /// @brief Конструктор.
    /// @param enabled Включена ли защита секретов (по умолчанию true).
    explicit PasswordGuard(bool enabled = true) noexcept;

    /// @brief Проверяет, включена ли защита секретов.
    /// @return true, если защита включена.
    bool isEnabled() const noexcept;

    /// @brief Включает или отключает защиту секретов.
    /// @param enabled Новое состояние.
    void setEnabled(bool enabled) noexcept;

    /// @brief Проверяет, нужно ли блокировать текущий ввод.
    /// @return true, если защита включена и фокус в поле пароля (ES_PASSWORD).
    bool shouldBlockInput() const noexcept;

private:
    bool m_enabled = true;  // Признак включённой защиты секретов.
};
}
