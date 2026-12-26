// @file LogWriter.cpp
// Реализация потока-писателя лога.

#include "LogWriter.h"

#include <algorithm>
#include <chrono>
#include <new>
#include <utility>

namespace mylogger
{
namespace
{
constexpr std::uint64_t kDefaultIdleTimeoutMs = 5000;
constexpr DWORD kMinWaitMs = 10;
constexpr DWORD kMaxWaitMs = 100;
}

LogWriter::LogWriter(
    KeyTranslator translator,
    WriterErrorCallback errorCallback,
    std::uint64_t idleTimeoutMs,
    MonotonicClock clock,
    BlockWriterFunction blockWriter)
    : m_translator(std::move(translator))
    , m_errorCallback(std::move(errorCallback))
    , m_blockWriter(std::move(blockWriter))
    , m_clock(std::move(clock))
    , m_idleTimeoutMs(idleTimeoutMs == 0 ? kDefaultIdleTimeoutMs : idleTimeoutMs)
    , m_core(m_idleTimeoutMs)
{
}

LogWriter::~LogWriter()
{
    stop();
}

LogWriterStatus LogWriter::start(const std::wstring& logPath, std::string_view version, const LocalTime& createdAt)
{
    if (m_running.load(std::memory_order_acquire))
    {
        return LogWriterStatus::AlreadyRunning;
    }

    if (m_thread.joinable() || m_wakeEvent.load(std::memory_order_acquire) != nullptr)
    {
        stop();
    }

    const LogFileStatus fileStatus = m_logFile.open(logPath, version, createdAt);
    if (fileStatus != LogFileStatus::Success)
    {
        return (fileStatus == LogFileStatus::WriteFailed)
            ? LogWriterStatus::LogWriteFailed
            : LogWriterStatus::LogOpenFailed;
    }

    HANDLE wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (wakeEvent == nullptr)
    {
        m_logFile.close();
        return LogWriterStatus::ThreadStartFailed;
    }

    m_wakeEvent.store(wakeEvent, std::memory_order_release);
    m_stopRequested.store(false, std::memory_order_release);
    m_errorReported.store(false, std::memory_order_release);
    m_running.store(true, std::memory_order_release);

    try
    {
        m_thread = std::thread(&LogWriter::threadMain, this);
    }
    catch (...)
    {
        m_running.store(false, std::memory_order_release);
        m_wakeEvent.store(nullptr, std::memory_order_release);
        CloseHandle(wakeEvent);
        m_logFile.close();
        return LogWriterStatus::ThreadStartFailed;
    }

    return LogWriterStatus::Success;
}

void LogWriter::stop()
{
    m_stopRequested.store(true, std::memory_order_release);
    m_running.store(false, std::memory_order_release);

    const HANDLE wakeEvent = m_wakeEvent.load(std::memory_order_acquire);
    if (wakeEvent != nullptr)
    {
        SetEvent(wakeEvent);
    }

    if (m_thread.joinable())
    {
        m_thread.join();
    }

    if (wakeEvent != nullptr)
    {
        CloseHandle(wakeEvent);
        m_wakeEvent.store(nullptr, std::memory_order_release);
    }

    cleanupQueuedEvents();
    m_logFile.close();
}

bool LogWriter::isRunning() const noexcept
{
    return m_running.load(std::memory_order_acquire);
}

bool LogWriter::postEvent(const WriterEvent& event)
{
    if (!m_running.load(std::memory_order_acquire) || event.type == WriterEventType::Clipboard)
    {
        return false;
    }

    if (!m_queue.tryPush(event))
    {
        return false;
    }

    const HANDLE wakeEvent = m_wakeEvent.load(std::memory_order_acquire);
    if (wakeEvent != nullptr)
    {
        SetEvent(wakeEvent);
    }
    return true;
}

bool LogWriter::postClipboard(const std::wstring& text, const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    if (!m_running.load(std::memory_order_acquire) || text.empty())
    {
        return false;
    }

    std::wstring* copy = new (std::nothrow) std::wstring(text);
    if (copy == nullptr)
    {
        return false;
    }

    WriterEvent event;
    event.type = WriterEventType::Clipboard;
    event.wallTime = wallTime;
    event.monotonicMs = monotonicMs;
    event.clipboardText = copy;

    if (!m_queue.tryPush(event))
    {
        delete copy;
        return false;
    }

    const HANDLE wakeEvent = m_wakeEvent.load(std::memory_order_acquire);
    if (wakeEvent != nullptr)
    {
        SetEvent(wakeEvent);
    }
    return true;
}

bool LogWriter::flushActiveBlock()
{
    if (!m_running.load(std::memory_order_acquire))
    {
        return false;
    }

    WriterEvent event;
    event.type = WriterEventType::FlushActiveBlock;

    if (!m_queue.tryPush(event))
    {
        return false;
    }

    const HANDLE wakeEvent = m_wakeEvent.load(std::memory_order_acquire);
    if (wakeEvent != nullptr)
    {
        SetEvent(wakeEvent);
    }
    return true;
}

bool LogWriter::flushActiveBlockAndWait(std::uint32_t timeoutMs)
{
    if (!m_running.load(std::memory_order_acquire))
    {
        return false;
    }

    {
        std::lock_guard<std::mutex> lock(m_flushMutex);
        m_flushDone = false;
    }

    WriterEvent event;
    event.type = WriterEventType::FlushActiveBlockSync;
    if (!m_queue.tryPush(event))
    {
        return false;
    }

    const HANDLE wakeEvent = m_wakeEvent.load(std::memory_order_acquire);
    if (wakeEvent != nullptr)
    {
        SetEvent(wakeEvent);
    }

    std::unique_lock<std::mutex> lock(m_flushMutex);
    return m_flushCv.wait_for(
        lock,
        std::chrono::milliseconds(timeoutMs),
        [this]()
        {
            return m_flushDone;
        });
}

size_t LogWriter::droppedEventCount() const noexcept
{
    return m_queue.droppedCount();
}

void LogWriter::threadMain()
{
    bool hasError = false;

    while (true)
    {
        WriterEvent event;
        while (m_queue.tryPop(event))
        {
            if (!processEvent(event))
            {
                hasError = true;
                break;
            }
        }
        if (hasError)
        {
            break;
        }

        if (m_stopRequested.load(std::memory_order_acquire))
        {
            break;
        }

        m_core.onTick(nowMs());
        if (!flushCompletedBlocks())
        {
            hasError = true;
            break;
        }

        if (m_stopRequested.load(std::memory_order_acquire) || !m_queue.isEmpty())
        {
            continue;
        }

        const HANDLE wakeEvent = m_wakeEvent.load(std::memory_order_acquire);
        if (wakeEvent != nullptr)
        {
            WaitForSingleObject(wakeEvent, computeWaitMs());
        }
    }

    if (!hasError)
    {
        WriterEvent event;
        while (m_queue.tryPop(event))
        {
            if (!processEvent(event))
            {
                hasError = true;
                break;
            }
        }
        if (!hasError)
        {
            m_core.flushActiveBlock();
            if (!flushCompletedBlocks())
            {
                hasError = true;
            }
        }
    }

    if (hasError)
    {
        cleanupQueuedEvents();
    }

    m_logFile.close();
    m_running.store(false, std::memory_order_release);
}

bool LogWriter::processEvent(const WriterEvent& event)
{
    if (event.type == WriterEventType::FlushActiveBlock)
    {
        m_core.flushActiveBlock();
        return flushCompletedBlocks();
    }

    if (event.type == WriterEventType::FlushActiveBlockSync)
    {
        m_core.flushActiveBlock();
        const bool isFlushed = flushCompletedBlocks();
        {
            std::lock_guard<std::mutex> lock(m_flushMutex);
            m_flushDone = true;
        }
        m_flushCv.notify_all();
        return isFlushed;
    }

    if (event.type == WriterEventType::Clipboard)
    {
        std::wstring* textPtr = event.clipboardText;
        if (textPtr != nullptr)
        {
            std::wstring text = std::move(*textPtr);
            delete textPtr;
            m_core.onClipboard(text, event.wallTime, event.monotonicMs);
        }
        return flushCompletedBlocks();
    }

    if (!m_translator)
    {
        return true;
    }

    const KeyTranslation translation = m_translator(event);
    switch (translation.action)
    {
    case KeyAction::Text:
        m_core.onText(translation.text, event.wallTime, event.monotonicMs);
        break;
    case KeyAction::Enter:
        m_core.onEnter(event.wallTime, event.monotonicMs);
        break;
    case KeyAction::Tab:
        m_core.onTab(event.wallTime, event.monotonicMs);
        break;
    case KeyAction::Separator:
        m_core.onSeparator(event.wallTime, event.monotonicMs);
        break;
    case KeyAction::Backspace:
        m_core.onBackspace(event.monotonicMs);
        break;
    case KeyAction::Ignore:
    default:
        break;
    }

    return flushCompletedBlocks();
}

bool LogWriter::flushCompletedBlocks()
{
    const std::vector<WriterBlock> blocks = m_core.takeCompletedBlocks();
    for (const WriterBlock& block : blocks)
    {
        const LogFileStatus status = m_blockWriter
            ? m_blockWriter(block)
            : m_logFile.writeBlock(block.timestamp, block.textUtf8);
        if (status != LogFileStatus::Success)
        {
            reportError(status);
            return false;
        }
    }
    return true;
}

void LogWriter::reportError(LogFileStatus status)
{
    if (m_errorReported.exchange(true, std::memory_order_acq_rel))
    {
        return;
    }

    if (m_errorCallback)
    {
        try
        {
            m_errorCallback(status);
        }
        catch (...)
        {
            // Исключение из колбэка не должно ронять поток-писатель; фиксируем факт в отладочном выводе.
            OutputDebugStringW(L"LogWriter: exception in error callback\n");
        }
    }
}

void LogWriter::cleanupQueuedEvents()
{
    WriterEvent event;
    while (m_queue.tryPop(event))
    {
        if (event.type == WriterEventType::Clipboard && event.clipboardText != nullptr)
        {
            delete event.clipboardText;
            event.clipboardText = nullptr;
        }
    }
}

std::uint64_t LogWriter::nowMs() const
{
    if (m_clock)
    {
        return m_clock();
    }
    return static_cast<std::uint64_t>(GetTickCount64());
}

DWORD LogWriter::computeWaitMs() const
{
    const std::uint64_t scaled = m_idleTimeoutMs / 5;
    const std::uint64_t clamped = std::max<std::uint64_t>(
        kMinWaitMs, std::min<std::uint64_t>(kMaxWaitMs, scaled));
    return static_cast<DWORD>(clamped);
}
}
