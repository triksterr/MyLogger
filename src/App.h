// @file App.h
// Каркас GUI-приложения: single instance, стартовый диалог, скрытое окно и цикл сообщений.

#pragma once

#include <windows.h>

namespace mylogger
{
/// @brief Сообщение UI-потоку о фатальной ошибке из фонового потока.
/// @note wParam — код ошибки; MessageBox показывается в UI-потоке.
constexpr UINT kMsgAppFatalError = WM_APP + 1;

/// @brief Запускает GUI-приложение (вызывается из WinMain).
/// @param instance Экземпляр приложения.
/// @param showCommand Команда показа (скрытое окно не показывается).
/// @param secretProtectionEnabled Включена ли защита секретов (ES_PASSWORD, форматы буфера).
/// @return Код выхода процесса: 0 — штатное завершение/второй экземпляр, ненулевой — ошибка.
int runApplication(HINSTANCE instance, int showCommand, bool secretProtectionEnabled = true);
}
