// @file WriterCore_test.cpp
// Unit-тесты чистой логики формирования блоков лога (WriterCore).

#include "WriterCore.h"

#include <cstdint>
#include <string>
#include <vector>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
const LocalTime kWall1{2026, 12, 25, 10, 0, 0};
const LocalTime kWall2{2026, 12, 25, 10, 0, 5};
const LocalTime kWall3{2026, 12, 25, 10, 0, 10};

// Пока нет событий с данными, блок не открывается; пустой текст и разделитель игнорируются.
TEST(WriterCoreTests, Should_NotOpenBlock_When_NoDataEvents)
{
    WriterCore core;

    core.onText(L"", kWall1, 1000);
    core.onSeparator(kWall1, 1100);
    core.onTick(2000);
    EXPECT_FALSE(core.hasActiveBlock());
    EXPECT_TRUE(core.takeCompletedBlocks().empty());

    core.flushActiveBlock();
    EXPECT_TRUE(core.takeCompletedBlocks().empty());
}

// Первый печатаемый символ открывает блок с временем первого события; таймер закрывает его через 5 с.
TEST(WriterCoreTests, Should_StartBlockOnFirstText_And_CloseAfterIdleTimeout)
{
    WriterCore core;

    core.onText(L"П", kWall1, 1000);
    EXPECT_TRUE(core.hasActiveBlock());

    core.onText(L"р", kWall2, 2000);

    core.onTick(6999);
    EXPECT_TRUE(core.hasActiveBlock());
    EXPECT_TRUE(core.takeCompletedBlocks().empty());

    core.onTick(7000);
    EXPECT_FALSE(core.hasActiveBlock());
    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].timestamp.year, kWall1.year);
    EXPECT_EQ(blocks[0].timestamp.hour, kWall1.hour);
    EXPECT_EQ(blocks[0].timestamp.second, kWall1.second);
    EXPECT_EQ(blocks[0].textUtf8, std::string(u8"Пр"));
}

// Enter добавляет перевод строки, Tab — табуляцию; оба события продлевают таймер блока.
TEST(WriterCoreTests, Should_AppendNewLineAndTab_When_EnterAndTabGiven)
{
    WriterCore core;

    core.onText(L"a", kWall1, 1000);
    core.onEnter(kWall1, 3000);
    core.onText(L"b", kWall1, 5000);
    core.onTab(kWall1, 7000);
    core.onText(L"c", kWall1, 9000);

    core.onTick(13999);
    EXPECT_TRUE(core.hasActiveBlock());
    core.onTick(14000);
    EXPECT_FALSE(core.hasActiveBlock());

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "a\nb\tc");
}

// Разделитель при активном блоке добавляет перевод строки и сбрасывает 5-секундный таймер.
TEST(WriterCoreTests, Should_AddNewLineAndResetTimer_When_SeparatorInActiveBlock)
{
    WriterCore core;

    core.onText(L"a", kWall1, 1000);
    core.onSeparator(kWall1, 4000);
    core.onText(L"b", kWall1, 4500);

    core.onTick(9499);
    EXPECT_TRUE(core.hasActiveBlock());
    core.onTick(9500);
    EXPECT_FALSE(core.hasActiveBlock());

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "a\nb");
}

// Серия разделителей подряд схлопывается в один перевод строки; лишние разделители не продлевают таймер.
TEST(WriterCoreTests, Should_CollapseConsecutiveSeparators_When_SeriesGiven)
{
    WriterCore core;

    core.onText(L"a", kWall1, 1000);
    core.onSeparator(kWall1, 2000);
    core.onSeparator(kWall1, 2500);
    core.onSeparator(kWall1, 3000);

    // Последний учтённый разделитель был в 2000, значит блок должен закрыться в 7000.
    core.onTick(6999);
    EXPECT_TRUE(core.hasActiveBlock());
    core.onTick(7000);
    EXPECT_FALSE(core.hasActiveBlock());

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "a");
}

// Enter без активного/непустого блока не создаёт блок; серия Enter схлопывается и обрезается на краях.
TEST(WriterCoreTests, Should_IgnoreEnterWithoutText_AndCollapseNewlines)
{
    WriterCore core;

    core.onEnter(kWall1, 500);
    EXPECT_FALSE(core.hasActiveBlock());

    core.onText(L"a", kWall1, 1000);
    core.onEnter(kWall1, 1100);
    core.onEnter(kWall1, 1200);
    core.onEnter(kWall1, 1300);
    core.onText(L"b", kWall1, 1400);
    core.onEnter(kWall1, 1500);
    core.flushActiveBlock();

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "a\nb");
}

// Блок только из переводов строк (в т.ч. от разделителей) не пишется.
TEST(WriterCoreTests, Should_NotWriteNewlineOnlyBlock_When_BlockHasOnlyNewlines)
{
    WriterCore core;

    core.onEnter(kWall1, 1000);
    core.onSeparator(kWall1, 1100);
    core.flushActiveBlock();

    EXPECT_TRUE(core.takeCompletedBlocks().empty());
}

// Разделитель при неоткрытом блоке игнорируется и не создаёт ведущий перевод строки.
TEST(WriterCoreTests, Should_IgnoreSeparator_When_BlockNotOpen)
{
    WriterCore core;

    core.onSeparator(kWall1, 1000);
    EXPECT_FALSE(core.hasActiveBlock());

    core.onText(L"x", kWall1, 2000);
    core.flushActiveBlock();

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "x");
}

// Если между событиями прошёл таймаут, старый блок закрывается до начала нового.
TEST(WriterCoreTests, Should_FlushExpiredBlockBeforeStartingNext_When_IdleExceeded)
{
    WriterCore core;

    core.onText(L"old", kWall1, 1000);
    core.onText(L"new", kWall2, 6000);

    const auto first = core.takeCompletedBlocks();
    ASSERT_EQ(first.size(), 1u);
    EXPECT_EQ(first[0].textUtf8, "old");
    EXPECT_EQ(first[0].timestamp.year, kWall1.year);

    core.flushActiveBlock();
    const auto second = core.takeCompletedBlocks();
    ASSERT_EQ(second.size(), 1u);
    EXPECT_EQ(second[0].textUtf8, "new");
    EXPECT_EQ(second[0].timestamp.year, kWall2.year);
    EXPECT_EQ(second[0].timestamp.second, kWall2.second);
}

// Непустое событие буфера закрывает текущий текстовый блок и даёт отдельный блок буфера.
TEST(WriterCoreTests, Should_FlushTextBlockAndEmitClipboardBlock_When_ClipboardGiven)
{
    WriterCore core;

    core.onText(L"typed", kWall1, 1000);
    core.onClipboard(L"copy", kWall2, 1500);

    EXPECT_FALSE(core.hasActiveBlock());
    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 2u);
    EXPECT_EQ(blocks[0].textUtf8, "typed");
    EXPECT_EQ(blocks[0].timestamp.hour, kWall1.hour);
    EXPECT_EQ(blocks[1].textUtf8, "copy");
    EXPECT_EQ(blocks[1].timestamp.second, kWall2.second);
}

// Каждое буферное событие — отдельный блок, даже если копирования разделены большим интервалом.
TEST(WriterCoreTests, Should_EmitSeparateBlocks_When_MultipleClipboardEvents)
{
    WriterCore core;

    core.onClipboard(L"first", kWall1, 1000);
    core.onClipboard(L"second", kWall3, 60000);
    core.onClipboard(L"third", kWall3, 120000);

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 3u);
    EXPECT_EQ(blocks[0].textUtf8, "first");
    EXPECT_EQ(blocks[1].textUtf8, "second");
    EXPECT_EQ(blocks[2].textUtf8, "third");
}

// Пустой текст буфера игнорируется и не закрывает активный текстовый блок.
TEST(WriterCoreTests, Should_IgnoreEmptyClipboard_When_OnClipboardEmpty)
{
    WriterCore core;

    core.onText(L"text", kWall1, 1000);
    core.onClipboard(L"", kWall2, 1500);

    EXPECT_TRUE(core.hasActiveBlock());
    EXPECT_TRUE(core.takeCompletedBlocks().empty());

    core.flushActiveBlock();
    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "text");
}

// onBackspace удаляет последние символы активного блока (исправление свитчера раскладки).
TEST(WriterCoreTests, Should_RemoveLastChars_When_BackspaceBeforeCorrection)
{
    WriterCore core;

    core.onBackspace(500);
    EXPECT_FALSE(core.hasActiveBlock());

    core.onText(L"ghb", kWall1, 1000);
    core.onBackspace(1100);
    core.onBackspace(1200);
    core.onBackspace(1300);
    core.onText(L"При", kWall1, 1400);
    core.flushActiveBlock();

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "При");
    EXPECT_EQ(blocks[0].timestamp.hour, kWall1.hour);
}

// flushActiveBlock закрывает активный блок один раз; takeCompletedBlocks очищает список.
TEST(WriterCoreTests, Should_FlushOnce_When_FlushActiveBlockCalledTwice)
{
    WriterCore core;

    core.onText(L"abc", kWall1, 1000);
    core.flushActiveBlock();
    core.flushActiveBlock();

    const auto blocks = core.takeCompletedBlocks();
    ASSERT_EQ(blocks.size(), 1u);
    EXPECT_EQ(blocks[0].textUtf8, "abc");
    EXPECT_TRUE(core.takeCompletedBlocks().empty());
    EXPECT_FALSE(core.hasActiveBlock());
}
}
}
