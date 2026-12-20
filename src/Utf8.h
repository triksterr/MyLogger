// @file Utf8.h
// Преобразование строк UTF-16 в UTF-8.

#pragma once

#include <string>
#include <string_view>

namespace mylogger
{
/// @brief Преобразует строку UTF-16 в UTF-8.
/// @param text Строка UTF-16.
/// @return Строка UTF-8; пустая строка при пустом входе или ошибке преобразования.
std::string toUtf8(std::wstring_view text);
}
