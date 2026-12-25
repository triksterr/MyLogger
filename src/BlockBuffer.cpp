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

bool BlockBuffer::removeLastChar()
{
    if (m_text.empty())
    {
        return false;
    }

    const wchar_t last = m_text.back();
    m_text.pop_back();

    // Если удалён младший суррогат, удаляем и предшествующий старший суррогат.
    if (last >= 0xDC00 && last <= 0xDFFF && !m_text.empty())
    {
        const wchar_t previous = m_text.back();
        if (previous >= 0xD800 && previous <= 0xDBFF)
        {
            m_text.pop_back();
        }
    }
    return true;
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
