// @file BlockBuffer_test.cpp
// Unit-тесты буфера текстового блока BlockBuffer.

#include "BlockBuffer.h"

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// Только что созданный буфер пуст и не содержит текста.
TEST(BlockBufferTests, Should_BeEmpty_When_Created)
{
    BlockBuffer buffer;

    EXPECT_TRUE(buffer.isEmpty());
    EXPECT_EQ(buffer.getText(), L"");
}

// Добавление ASCII-символов и пробела сохраняет их в порядке ввода.
TEST(BlockBufferTests, Should_AppendAsciiAndSpace_When_CharsAdded)
{
    BlockBuffer buffer;

    buffer.append(L'A');
    buffer.append(L' ');
    buffer.append(L'z');

    EXPECT_FALSE(buffer.isEmpty());
    EXPECT_EQ(buffer.getText(), L"A z");
}

// Кириллица в UTF-16 сохраняется без искажений.
TEST(BlockBufferTests, Should_AppendCyrillic_When_CharsAdded)
{
    BlockBuffer buffer;

    buffer.append(L'П');
    buffer.append(L'р');
    buffer.append(L'и');
    buffer.append(L'в');
    buffer.append(L'е');
    buffer.append(L'т');

    EXPECT_EQ(buffer.getText(), L"Привет");
}

// Символ вне BMP (эмодзи) хранится как surrogate pair из двух wchar_t.
TEST(BlockBufferTests, Should_AppendSurrogatePair_When_NonBmpCharAdded)
{
    BlockBuffer buffer;
    const std::wstring emoji = L"\U0001F600";

    buffer.append(emoji);

    EXPECT_FALSE(buffer.isEmpty());
    EXPECT_EQ(buffer.getText(), emoji);
    EXPECT_EQ(buffer.getText().size(), 2u);
}

// Enter добавляет перевод строки '\n' между ранее введённым и следующим символами.
TEST(BlockBufferTests, Should_AppendNewLine_When_EnterAdded)
{
    BlockBuffer buffer;

    buffer.append(L'a');
    buffer.appendNewLine();
    buffer.append(L'b');

    EXPECT_EQ(buffer.getText(), L"a\nb");
}

// Tab добавляет символ табуляции '\t' между ранее введённым и следующим символами.
TEST(BlockBufferTests, Should_AppendTab_When_TabAdded)
{
    BlockBuffer buffer;

    buffer.append(L'a');
    buffer.appendTab();
    buffer.append(L'b');

    EXPECT_EQ(buffer.getText(), L"a\tb");
}

// Добавление строк целиком (включая пустую) дописывает их в конец буфера.
TEST(BlockBufferTests, Should_AppendWholeString_When_StringAdded)
{
    BlockBuffer buffer;

    buffer.append(L"Hello, ");
    buffer.append(L"мир!");
    buffer.append(L"");

    EXPECT_EQ(buffer.getText(), L"Hello, мир!");
}

// removeLastChar удаляет последний символ; на пустом буфере возвращает false.
TEST(BlockBufferTests, Should_RemoveLastChar_When_BufferNotEmpty)
{
    BlockBuffer buffer;

    EXPECT_FALSE(buffer.removeLastChar());
    buffer.append(L"abc");
    EXPECT_TRUE(buffer.removeLastChar());
    EXPECT_EQ(buffer.getText(), L"ab");
    buffer.clear();
    EXPECT_FALSE(buffer.removeLastChar());
}

// removeLastChar удаляет суррогатную пару (не-BMP символ) целиком.
TEST(BlockBufferTests, Should_RemoveSurrogatePair_When_LastCharNonBmp)
{
    BlockBuffer buffer;
    buffer.append(L"A");
    buffer.append(L"\U0001F600");

    EXPECT_TRUE(buffer.removeLastChar());
    EXPECT_EQ(buffer.getText(), L"A");
}

// clear() очищает накопленный текст, после чего буфер снова пуст.
TEST(BlockBufferTests, Should_ClearText_When_ClearCalled)
{
    BlockBuffer buffer;
    buffer.append(L"Текст");

    buffer.clear();

    EXPECT_TRUE(buffer.isEmpty());
    EXPECT_EQ(buffer.getText(), L"");
}
}
}
