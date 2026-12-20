// @file LogFormatter.h
// Форматирование шапки и блоков файла лога, временных меток и переводов строк.

#pragma once

#include <string>
#include <string_view>

namespace mylogger
{
/// @brief UTF-8 BOM (байты EF BB BF).
inline constexpr std::string_view kUtf8Bom = "\xEF\xBB\xBF";

/// @brief Перевод строки CRLF.
inline constexpr std::string_view kCrlf = "\r\n";

/// @brief Локальные дата и время для временной метки лога.
struct LocalTime
{
    int year = 0;
    int month = 0;
    int day = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;
};

/// @brief Форматирует дату и время в строку `DD.MM.YYYY HH:MM:SS`.
/// @param time Локальные дата и время.
/// @return Строка временной метки.
std::string formatTimestamp(const LocalTime& time);

/// @brief Возвращает текущее локальное время системы.
/// @return Текущие локальные дата и время.
LocalTime getCurrentLocalTime();

/// @brief Заменяет переводы строк (LF, CRLF, CR) на CRLF.
/// @param text Исходный текст.
/// @return Текст с переводами строк CRLF.
std::string normalizeLineEndingsToCrlf(std::string_view text);

/// @brief Форматирует шапку нового файла лога (без BOM).
/// @param version Версия программы (например, `1.0.0`).
/// @param createdAt Время создания файла.
/// @return Текст шапки, завершённый CRLF и пустой строкой.
std::string formatHeader(std::string_view version, const LocalTime& createdAt);

/// @brief Форматирует блок лога (без BOM).
/// @param timestamp Временная метка блока.
/// @param textUtf8 Текст блока в UTF-8; переводы строк нормализуются в CRLF.
/// @return Текст блока с завершающей пустой строкой или пустая строка, если текст пуст.
std::string formatBlock(const LocalTime& timestamp, std::string_view textUtf8);
}
