// @file LogFormatter.cpp
// Реализация форматирования шапки и блоков файла лога.

#include "LogFormatter.h"

#include <cstdio>

#include <windows.h>

namespace mylogger
{
std::string formatTimestamp(const LocalTime& time)
{
    char buffer[32] = {};
    std::snprintf(
        buffer,
        sizeof(buffer),
        "%02d.%02d.%04d %02d:%02d:%02d",
        time.day,
        time.month,
        time.year,
        time.hour,
        time.minute,
        time.second);
    return std::string(buffer);
}

LocalTime getCurrentLocalTime()
{
    SYSTEMTIME systemTime = {};
    GetLocalTime(&systemTime);

    LocalTime result;
    result.year = systemTime.wYear;
    result.month = systemTime.wMonth;
    result.day = systemTime.wDay;
    result.hour = systemTime.wHour;
    result.minute = systemTime.wMinute;
    result.second = systemTime.wSecond;
    return result;
}

std::string normalizeLineEndingsToCrlf(std::string_view text)
{
    std::string result;
    result.reserve(text.size() + text.size() / 16);

    for (size_t i = 0; i < text.size(); ++i)
    {
        const char ch = text[i];
        if (ch == '\r')
        {
            if (i + 1 < text.size() && text[i + 1] == '\n')
            {
                ++i;
            }
            result += kCrlf;
        }
        else if (ch == '\n')
        {
            result += kCrlf;
        }
        else
        {
            result.push_back(ch);
        }
    }

    return result;
}

std::string formatHeader(std::string_view version, const LocalTime& createdAt)
{
    std::string result;
    result.reserve(32 + version.size());
    result += "MyLogger ";
    result += version;
    result += kCrlf;
    result += "File created: ";
    result += formatTimestamp(createdAt);
    result += kCrlf;
    result += kCrlf;
    return result;
}

std::string formatBlock(const LocalTime& timestamp, std::string_view textUtf8)
{
    if (textUtf8.empty())
    {
        return {};
    }

    std::string normalized = normalizeLineEndingsToCrlf(textUtf8);

    std::string result;
    result.reserve(20 + normalized.size() + 4);
    result += formatTimestamp(timestamp);
    result += kCrlf;
    result += normalized;

    const bool endsWithCrlf = normalized.size() >= 2
        && normalized[normalized.size() - 2] == '\r'
        && normalized.back() == '\n';
    if (!endsWithCrlf)
    {
        result += kCrlf;
    }
    result += kCrlf;
    return result;
}
}
