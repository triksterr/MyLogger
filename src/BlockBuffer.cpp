// @file BlockBuffer.cpp
// Реализация буфера текста текущего блока ввода.

#include "BlockBuffer.h"

namespace mylogger
{
void BlockBuffer::append(wchar_t ch)
{
    m_text.push_back(ch);
}

void BlockBuffer::append(const std::wstring& text)
{
    m_text += text;
}

void BlockBuffer::appendNewLine()
{
    m_text.push_back(L'\n');
}

void BlockBuffer::appendTab()
{
    m_text.push_back(L'\t');
}

void BlockBuffer::clear()
{
    m_text.clear();
}

bool BlockBuffer::isEmpty() const
{
    return m_text.empty();
}

const std::wstring& BlockBuffer::getText() const
{
    return m_text;
}
}
