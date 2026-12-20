// @file LogFormatter_test.cpp
// Unit-тесты форматирования временных меток, шапки и блоков лога.

#include "LogFormatter.h"

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// Временная метка форматируется как DD.MM.YYYY HH:MM:SS.
TEST(LogFormatterTests, Should_FormatTimestamp_When_LocalTimeGiven)
{
    const LocalTime time{2026, 12, 20, 9, 5, 7};

    EXPECT_EQ(formatTimestamp(time), "20.12.2026 09:05:07");
}

// Однозначные день, месяц, часы, минуты и секунды дополняются нулями.
TEST(LogFormatterTests, Should_PadDateTimeWithZeros_When_SingleDigitsGiven)
{
    const LocalTime time{2026, 1, 2, 3, 4, 5};

    EXPECT_EQ(formatTimestamp(time), "02.01.2026 03:04:05");
}

// Шапка содержит название программы, версию, дату создания и завершается пустой строкой.
TEST(LogFormatterTests, Should_FormatHeader_When_CreatedAtGiven)
{
    const LocalTime time{2026, 12, 20, 9, 5, 7};

    EXPECT_EQ(
        formatHeader("1.0.0", time),
        "MyLogger 1.0.0\r\nFile created: 20.12.2026 09:05:07\r\n\r\n");
}

// Блок содержит временную метку строкой, текст и завершается пустой строкой.
TEST(LogFormatterTests, Should_FormatBlock_When_TextGiven)
{
    const LocalTime time{2026, 12, 20, 9, 5, 7};

    const std::string expected =
        std::string("20.12.2026 09:05:07\r\n") + u8"Привет, мир!" + "\r\n\r\n";
    EXPECT_EQ(formatBlock(time, u8"Привет, мир!"), expected);
}

// Функция нормализации заменяет LF, CRLF и одиночный CR на CRLF.
TEST(LogFormatterTests, Should_NormalizeLineEndings_When_MixedEndingsGiven)
{
    EXPECT_EQ(normalizeLineEndingsToCrlf("a\nb\r\nc\rd"), "a\r\nb\r\nc\r\nd");
}

// Текст блока с разными переводами строк приводится к CRLF внутри блока.
TEST(LogFormatterTests, Should_FormatBlockWithCrlf_When_TextHasMixedEndings)
{
    const LocalTime time{2026, 12, 20, 9, 5, 7};

    EXPECT_EQ(
        formatBlock(time, "a\nb\r\nc\rd"),
        "20.12.2026 09:05:07\r\na\r\nb\r\nc\r\nd\r\n\r\n");
}

// Два блока, записанные подряд, разделяются ровно одной пустой строкой.
TEST(LogFormatterTests, Should_SeparateBlocksByEmptyLine_When_TwoBlocksConcatenated)
{
    const LocalTime firstTime{2026, 12, 20, 9, 5, 7};
    const LocalTime secondTime{2026, 12, 20, 9, 5, 12};

    const std::string combined =
        formatBlock(firstTime, u8"Первый") + formatBlock(secondTime, u8"Второй");

    const std::string expected =
        std::string("20.12.2026 09:05:07\r\n") + u8"Первый" + "\r\n\r\n"
        + "20.12.2026 09:05:12\r\n" + u8"Второй" + "\r\n\r\n";
    EXPECT_EQ(combined, expected);
}

// Пустой текст блока не форматируется — возвращается пустая строка.
TEST(LogFormatterTests, Should_ReturnEmpty_When_BlockTextEmpty)
{
    const LocalTime time{2026, 12, 20, 9, 5, 7};

    EXPECT_EQ(formatBlock(time, ""), "");
}

// Строка [file] <путь> записывается как обычный текст блока без особой обработки.
TEST(LogFormatterTests, Should_KeepFileLineAsText_When_BlockContainsFilePrefix)
{
    const LocalTime time{2026, 12, 20, 9, 5, 7};

    const std::string expected =
        "20.12.2026 09:05:07\r\n[file] C:\\Temp\\file.txt\r\n\r\n";
    EXPECT_EQ(formatBlock(time, "[file] C:\\Temp\\file.txt"), expected);
}

// Константа BOM содержит три байта EF BB BF, а CRLF — два байта 0D 0A.
TEST(LogFormatterTests, Should_HaveUtf8BomAndCrlfConstants)
{
    EXPECT_EQ(kUtf8Bom.size(), 3u);
    EXPECT_EQ(static_cast<unsigned char>(kUtf8Bom[0]), 0xEFu);
    EXPECT_EQ(static_cast<unsigned char>(kUtf8Bom[1]), 0xBBu);
    EXPECT_EQ(static_cast<unsigned char>(kUtf8Bom[2]), 0xBFu);
    EXPECT_EQ(kCrlf, "\r\n");
}

// Текущее локальное время возвращает корректные диапазоны года, месяца, дня и времени.
TEST(LogFormatterTests, Should_ReturnValidRanges_When_CurrentLocalTimeRequested)
{
    const LocalTime now = getCurrentLocalTime();

    EXPECT_GE(now.year, 2020);
    EXPECT_GE(now.month, 1);
    EXPECT_LE(now.month, 12);
    EXPECT_GE(now.day, 1);
    EXPECT_LE(now.day, 31);
    EXPECT_GE(now.hour, 0);
    EXPECT_LE(now.hour, 23);
    EXPECT_GE(now.minute, 0);
    EXPECT_LE(now.minute, 59);
    EXPECT_GE(now.second, 0);
    EXPECT_LE(now.second, 59);
}
}
}
