// @file Utf8_test.cpp
// Unit-тесты преобразования UTF-16 → UTF-8.

#include "Utf8.h"

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// Пустая строка UTF-16 преобразуется в пустую строку UTF-8.
TEST(Utf8Tests, Should_ReturnEmpty_When_InputEmpty)
{
    EXPECT_EQ(toUtf8(L""), "");
}

// ASCII-символы переходят в UTF-8 без изменений.
TEST(Utf8Tests, Should_ConvertAscii_When_AsciiGiven)
{
    EXPECT_EQ(toUtf8(L"Hello"), "Hello");
}

// Кириллица корректно преобразуется в двухбайтовый UTF-8.
TEST(Utf8Tests, Should_ConvertCyrillic_When_CyrillicGiven)
{
    EXPECT_EQ(toUtf8(L"Привет"), std::string(u8"Привет"));
}

// Символ вне BMP (эмодзи) преобразуется в четырёхбайтовую последовательность UTF-8.
TEST(Utf8Tests, Should_ConvertSurrogatePair_When_EmojiGiven)
{
    EXPECT_EQ(toUtf8(L"\U0001F600"), std::string("\xF0\x9F\x98\x80", 4));
}

// Управляющие символы (табуляция и перевод строки) сохраняются при преобразовании.
TEST(Utf8Tests, Should_PreserveTabAndNewLine_When_ControlCharsGiven)
{
    EXPECT_EQ(toUtf8(L"a\tb\n"), "a\tb\n");
}

// Смешанный текст (кириллица, пробел и эмодзи) преобразуется без потерь.
TEST(Utf8Tests, Should_ConvertMixedText_When_RussianAndEmojiGiven)
{
    const std::string expected = std::string(u8"Привет ") + std::string("\xF0\x9F\x98\x80", 4);
    EXPECT_EQ(toUtf8(L"Привет \U0001F600"), expected);
}
}
}
