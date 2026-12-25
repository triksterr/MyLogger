// @file StartupDialog.h
// Стартовый диалог приложения: TaskDialog (EN + RU) с кнопками OK/Exit и fallback на MessageBox.

#pragma once

#include <string>

#include <windows.h>

namespace mylogger
{
/// @brief Результат стартового диалога.
enum class StartupDialogResult
{
    Proceed,
    Exit,
    Failed
};

/// @brief Показывает стартовый TaskDialog без звука (EN + RU).
/// @param instance Экземпляр приложения.
/// @param owner Окно-владелец (может быть nullptr).
/// @param logPath Путь к файлу лога для отображения пользователю.
/// @param version Версия приложения для заголовка окна.
/// @return Proceed — нажата кнопка OK; Exit — Exit, Esc или закрытие окна;
///         Failed — не удалось показать ни TaskDialog, ни fallback MessageBox.
StartupDialogResult showStartupDialog(
    HINSTANCE instance,
    HWND owner,
    const std::wstring& logPath,
    const std::wstring& version);
}
