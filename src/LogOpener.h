// @file LogOpener.h
// Открытие файла лога в редакторе по умолчанию и безопасная попытка прокрутки в конец.

#pragma once

#include <cstdint>
#include <string>

namespace mylogger
{
/// @brief Статус открытия файла лога редактором по умолчанию.
enum class LogOpenStatus
{
    Success,
    LaunchFailed
};

/// @brief Проверяет, что синтетический ввод можно отправить только целевому процессу.
/// @param targetProcessId PID запущенного редактора (0 — неизвестен).
/// @param foregroundProcessId PID процесса активного (foreground) окна.
/// @return true, если оба PID ненулевые и совпадают.
bool canSendScrollToProcess(
    std::uint32_t targetProcessId,
    std::uint32_t foregroundProcessId) noexcept;

/// @brief Открывает файл лога редактором по умолчанию и best-effort прокручивает в конец.
/// @param logPath Полный путь к файлу лога.
/// @param scrollTimeoutMs Таймаут ожидания окна редактора, мс (0 — не прокручивать).
/// @return Success при успешном запуске редактора; LaunchFailed — не удалось открыть.
/// @note Сначала пробуется verb `openreadonly`, при неудаче — `open`.
///       Ctrl+End отправляется только если активное окно принадлежит процессу редактора.
LogOpenStatus openLogFile(
    const std::wstring& logPath,
    std::uint32_t scrollTimeoutMs = 3000);
}
