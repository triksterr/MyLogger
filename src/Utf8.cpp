// @file Utf8.cpp
// Реализация преобразования строк UTF-16 в UTF-8.

#include "Utf8.h"

#include <windows.h>

namespace mylogger
{
std::string toUtf8(std::wstring_view text)
{
    if (text.empty())
    {
        return {};
    }

    const int length = static_cast<int>(text.size());
    const int required = WideCharToMultiByte(
        CP_UTF8, 0, text.data(), length, nullptr, 0, nullptr, nullptr);
    if (required <= 0)
    {
        return {};
    }

    std::string result(static_cast<size_t>(required), '\0');
    const int written = WideCharToMultiByte(
        CP_UTF8, 0, text.data(), length, result.data(), required, nullptr, nullptr);
    if (written <= 0)
    {
        return {};
    }

    result.resize(static_cast<size_t>(written));
    return result;
}
}
