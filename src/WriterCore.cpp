// @file WriterCore.cpp
// Реализация чистой логики формирования блоков лога.

#include "WriterCore.h"

#include "BlockBuffer.h"
#include "Utf8.h"

namespace mylogger
{
WriterCore::WriterCore(std::uint64_t idleTimeoutMs)
    : m_idleTimeoutMs(idleTimeoutMs)
{
}

void WriterCore::onText(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    if (text.empty())
    {
        return;
    }

    expireIfNeeded(monotonicMs);
    beginOrContinueBlock(wallTime, monotonicMs);

    for (const wchar_t ch : text)
    {
        m_buffer.append(ch);
    }
    m_lastDataMs = monotonicMs;
}

void WriterCore::onEnter(const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    (void)wallTime;
    expireIfNeeded(monotonicMs);
    appendLineBreak(monotonicMs);
}

void WriterCore::onTab(const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    expireIfNeeded(monotonicMs);
    beginOrContinueBlock(wallTime, monotonicMs);
    m_buffer.appendTab();
    m_lastDataMs = monotonicMs;
}

void WriterCore::onSeparator(const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    (void)wallTime;
    expireIfNeeded(monotonicMs);
    appendLineBreak(monotonicMs);
}

void WriterCore::appendLineBreak(std::uint64_t monotonicMs)
{
    if (!m_isBlockOpen || m_buffer.isEmpty())
    {
        return;
    }

    const std::wstring& text = m_buffer.getText();
    if (!text.empty() && text.back() == L'\n')
    {
        return;
    }

    m_buffer.appendNewLine();
    m_lastDataMs = monotonicMs;
}

void WriterCore::onBackspace(std::uint64_t monotonicMs)
{
    expireIfNeeded(monotonicMs);
    if (!m_isBlockOpen)
    {
        return;
    }

    if (m_buffer.removeLastChar())
    {
        m_lastDataMs = monotonicMs;
    }
}

void WriterCore::onClipboard(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    (void)monotonicMs;
    if (text.empty())
    {
        return;
    }

    flushActiveBlock();

    WriterBlock block;
    block.timestamp = wallTime;
    block.textUtf8 = toUtf8(text);
    if (!block.textUtf8.empty())
    {
        m_completed.push_back(std::move(block));
    }
}

void WriterCore::onTick(std::uint64_t monotonicMs)
{
    expireIfNeeded(monotonicMs);
}

void WriterCore::flushActiveBlock()
{
    if (!m_isBlockOpen)
    {
        return;
    }

    const std::wstring& rawText = m_buffer.getText();
    size_t first = 0;
    while (first < rawText.size() && rawText[first] == L'\n')
    {
        ++first;
    }
    size_t last = rawText.size();
    while (last > first && rawText[last - 1] == L'\n')
    {
        --last;
    }

    if (first < last)
    {
        WriterBlock block;
        block.timestamp = m_blockStartTime;
        block.textUtf8 = toUtf8(std::wstring_view(rawText).substr(first, last - first));
        if (!block.textUtf8.empty())
        {
            m_completed.push_back(std::move(block));
        }
    }

    m_buffer.clear();
    m_isBlockOpen = false;
    m_lastDataMs = 0;
}

std::vector<WriterBlock> WriterCore::takeCompletedBlocks()
{
    std::vector<WriterBlock> result;
    result.swap(m_completed);
    return result;
}

bool WriterCore::hasActiveBlock() const noexcept
{
    return m_isBlockOpen;
}

std::uint64_t WriterCore::idleTimeoutMs() const noexcept
{
    return m_idleTimeoutMs;
}

void WriterCore::expireIfNeeded(std::uint64_t monotonicMs)
{
    if (m_isBlockOpen && monotonicMs >= m_lastDataMs
        && (monotonicMs - m_lastDataMs) >= m_idleTimeoutMs)
    {
        flushActiveBlock();
    }
}

void WriterCore::beginOrContinueBlock(const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    if (!m_isBlockOpen)
    {
        m_isBlockOpen = true;
        m_blockStartTime = wallTime;
    }
    m_lastDataMs = monotonicMs;
}
}
