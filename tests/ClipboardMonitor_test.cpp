// @file ClipboardMonitor_test.cpp
// Unit-тесты чистых функций монитора буфера обмена и дедупликации.

#include "ClipboardMonitor.h"

#include <string>
#include <vector>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// Нормализация переводит LF/CRLF/CR в CRLF.
TEST(ClipboardMonitorTests, Should_NormalizeLineEndings_When_MixedGiven)
{
    EXPECT_EQ(
        normalizeClipboardLineEndings(L"a\nb\r\nc\rd"),
        L"a\r\nb\r\nc\r\nd");
}

// Список файлов формируется как строки `[file] <полный путь>`, разделённые CRLF.
TEST(ClipboardMonitorTests, Should_FormatFileList_When_MultiplePathsGiven)
{
    const std::vector<std::wstring> paths = {L"C:\\one.txt", L"C:\\two words.txt"};

    EXPECT_EQ(
        formatClipboardFileList(paths),
        L"[file] C:\\one.txt\r\n[file] C:\\two words.txt");
}

// Пустой список файлов даёт пустой текст блока.
TEST(ClipboardMonitorTests, Should_ReturnEmpty_When_FileListEmpty)
{
    EXPECT_TRUE(formatClipboardFileList({}).empty());
}

// ANSI-текст CF_TEXT (ASCII) преобразуется в Unicode без изменений.
TEST(ClipboardMonitorTests, Should_DecodeAnsiText_When_AsciiGiven)
{
    EXPECT_EQ(decodeClipboardAnsiText("Hello"), L"Hello");
    EXPECT_TRUE(decodeClipboardAnsiText("").empty());
}

// Формат CanIncludeInClipboardHistory со значением 0 исключает содержимое буфера.
TEST(ClipboardMonitorTests, Should_ExcludeClipboard_When_HistoryFlagValueZero)
{
    EXPECT_TRUE(isClipboardExcludedByHistoryFlag(0));
    EXPECT_FALSE(isClipboardExcludedByHistoryFlag(1));
    EXPECT_FALSE(isClipboardExcludedByHistoryFlag(0xFFFFFFFFu));
}

// После запоминания текст считается дубликатом и находится в истории.
TEST(ClipboardMonitorTests, Should_FindTextAfterRemember_When_TextRemembered)
{
    ClipboardDeduplicator dedup;

    EXPECT_FALSE(dedup.contains(L"text"));
    dedup.remember(L"text");
    EXPECT_EQ(dedup.size(), 1u);
    EXPECT_TRUE(dedup.contains(L"text"));
}

// Повтор одного из последних 10 блоков обнаруживается.
TEST(ClipboardMonitorTests, Should_DetectRepeatWithinLastTen_When_TenBlocksStored)
{
    ClipboardDeduplicator dedup;
    for (int i = 0; i < 10; ++i)
    {
        dedup.remember(L"block-" + std::to_wstring(i));
    }

    EXPECT_EQ(dedup.size(), 10u);
    EXPECT_TRUE(dedup.contains(L"block-0"));
    EXPECT_TRUE(dedup.contains(L"block-9"));
    EXPECT_FALSE(dedup.contains(L"block-10"));
}

// После вытеснения из последних 10 блоков текст снова считается новым.
TEST(ClipboardMonitorTests, Should_AllowRepeat_When_BlockEvictedFromLastTen)
{
    ClipboardDeduplicator dedup;
    dedup.remember(L"old");
    for (int i = 0; i < 10; ++i)
    {
        dedup.remember(L"new-" + std::to_wstring(i));
    }

    EXPECT_FALSE(dedup.contains(L"old"));
    dedup.remember(L"old");
    EXPECT_EQ(dedup.size(), 10u);
}

// Сравнение выполняется после нормализации переводов строк к CRLF.
TEST(ClipboardMonitorTests, Should_CompareAfterCrlfNormalization_When_Deduplicating)
{
    ClipboardDeduplicator dedup;
    dedup.remember(L"line1\nline2");

    EXPECT_TRUE(dedup.contains(L"line1\r\nline2"));
    EXPECT_FALSE(dedup.contains(L"line1\r\nline2\r\n"));
}

// Блоки файлов участвуют в дедупликации так же, как обычный текст.
TEST(ClipboardMonitorTests, Should_DeduplicateFileBlocks_When_FileListStored)
{
    ClipboardDeduplicator dedup;
    const std::wstring files = formatClipboardFileList({L"C:\\one.txt", L"C:\\two.txt"});
    dedup.remember(files);

    EXPECT_TRUE(dedup.contains(files));
    EXPECT_TRUE(dedup.contains(formatClipboardFileList({L"C:\\one.txt", L"C:\\two.txt"})));
}

// clear() очищает историю, а remember() игнорирует пустой текст.
TEST(ClipboardMonitorTests, Should_ClearHistoryAndIgnoreEmpty_When_Called)
{
    ClipboardDeduplicator dedup;
    dedup.remember(L"");
    EXPECT_EQ(dedup.size(), 0u);

    dedup.remember(L"one");
    dedup.remember(L"two");
    EXPECT_EQ(dedup.size(), 2u);

    dedup.clear();
    EXPECT_EQ(dedup.size(), 0u);
    EXPECT_FALSE(dedup.contains(L"one"));
}
}
}
