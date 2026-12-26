// @file LogWriter.h
// Поток-писатель: очередь событий, WriterCore, LogFile, корректная остановка/join.

#pragma once

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>

#include <windows.h>

#include "EventQueue.h"
#include "LogFile.h"
#include "LogFormatter.h"
#include "WriterCore.h"

namespace mylogger
{
/// @brief Тип события для потока-писателя.
enum class WriterEventType : std::uint8_t
{
    Key,
    MouseButton,
    Clipboard,
    FlushActiveBlock,
    FlushActiveBlockSync
};

/// @brief POD-событие, передаваемое от UI-потока к потоку-писателю.
/// @note Для Clipboard поле clipboardText указывает на heap-строку, владение переходит писателю.
struct WriterEvent
{
    LocalTime wallTime{};
    std::uint64_t monotonicMs = 0;
    std::uintptr_t hkl = 0;
    std::wstring* clipboardText = nullptr;
    std::uint32_t vkCode = 0;
    std::uint32_t scanCode = 0;
    std::uint32_t flags = 0;
    std::uint32_t modifiers = 0;
    std::uint32_t toggles = 0;
    WriterEventType type = WriterEventType::Key;
};

/// @brief Действие, полученное из сырого события клавиатуры/мыши.
enum class KeyAction : std::uint8_t
{
    Ignore,
    Text,
    Enter,
    Tab,
    Separator,
    Backspace
};

/// @brief Результат преобразования сырого события (текст или действие).
struct KeyTranslation
{
    KeyAction action = KeyAction::Ignore;
    std::wstring text;
};

using KeyTranslator = std::function<KeyTranslation(const WriterEvent&)>;
using WriterErrorCallback = std::function<void(LogFileStatus)>;
using MonotonicClock = std::function<std::uint64_t()>;
using BlockWriterFunction = std::function<LogFileStatus(const WriterBlock&)>;

/// @brief Статус запуска потока-писателя.
enum class LogWriterStatus
{
    Success,
    AlreadyRunning,
    LogOpenFailed,
    LogWriteFailed,
    ThreadStartFailed
};

/// @brief Поток-писатель лога с неблокирующей очередью и корректным завершением.
class LogWriter
{
public:
    /// @brief Конструктор.
    /// @param translator Преобразователь сырых событий клавиатуры/мыши (может быть пустым).
    /// @param errorCallback Колбэк ошибок записи (вызывается из потока-писателя; UI-поток обязан
    ///        пробросить его через PostMessage).
    /// @param idleTimeoutMs Таймаут простоя текстового блока, мс (по умолчанию 5000).
    /// @param clock Источник монотонного времени, мс (по умолчанию GetTickCount64).
    /// @param blockWriter Необязательная подмена записи блока (по умолчанию LogFile::writeBlock).
    explicit LogWriter(
        KeyTranslator translator,
        WriterErrorCallback errorCallback = {},
        std::uint64_t idleTimeoutMs = 5000,
        MonotonicClock clock = {},
        BlockWriterFunction blockWriter = {});

    ~LogWriter();

    LogWriter(const LogWriter&) = delete;
    LogWriter& operator=(const LogWriter&) = delete;

    /// @brief Открывает файл лога и запускает поток-писатель.
    /// @param logPath Полный путь к файлу лога.
    /// @param version Версия программы для шапки.
    /// @param createdAt Время создания файла (для шапки нового/пустого файла).
    /// @return Статус запуска.
    LogWriterStatus start(const std::wstring& logPath, std::string_view version, const LocalTime& createdAt);

    /// @brief Останавливает поток, дописывает активный блок, закрывает файл и выполняет join.
    /// @note Безопасен при повторном вызове; detach не используется.
    void stop();

    /// @brief Проверяет, запущен ли поток-писатель.
    bool isRunning() const noexcept;

    /// @brief Неблокирующе добавляет событие клавиатуры/мыши в очередь.
    /// @param event Событие (не Clipboard).
    /// @return true при успешной постановке в очередь.
    bool postEvent(const WriterEvent& event);

    /// @brief Неблокирующе добавляет событие буфера обмена (копирует текст в heap).
    /// @param text Непустой текст буфера в UTF-16.
    /// @param wallTime Локальное время события.
    /// @param monotonicMs Монотонное время события, мс.
    /// @return true при успешной постановке в очередь.
    bool postClipboard(const std::wstring& text, const LocalTime& wallTime, std::uint64_t monotonicMs);

    /// @brief Неблокирующе запрашивает немедленное закрытие активного текстового блока.
    /// @note Событие обрабатывается в хронологическом порядке очереди (снятие Keyboard).
    /// @return true при успешной постановке запроса в очередь.
    bool flushActiveBlock();

    /// @brief Синхронно закрывает активный блок и сбрасывает файл на диск (перед открытием лога).
    /// @param timeoutMs Таймаут ожидания завершения сброса, мс (по умолчанию 2000).
    /// @return true, если сброс выполнен до истечения таймаута.
    bool flushActiveBlockAndWait(std::uint32_t timeoutMs = 2000);

    /// @brief Количество событий, отброшенных очередью при переполнении.
    size_t droppedEventCount() const noexcept;

private:
    void threadMain();
    bool processEvent(const WriterEvent& event);
    bool flushCompletedBlocks();
    void reportError(LogFileStatus status);
    void cleanupQueuedEvents();
    std::uint64_t nowMs() const;
    DWORD computeWaitMs() const;

    KeyTranslator m_translator;
    WriterErrorCallback m_errorCallback;
    BlockWriterFunction m_blockWriter;
    MonotonicClock m_clock;
    std::uint64_t m_idleTimeoutMs = 5000;

    SpscQueue<WriterEvent, 4096> m_queue;
    std::atomic<HANDLE> m_wakeEvent{nullptr};
    std::atomic<bool> m_running{false};
    std::atomic<bool> m_stopRequested{false};
    std::atomic<bool> m_errorReported{false};

    WriterCore m_core;
    LogFile m_logFile;
    std::thread m_thread;
    std::mutex m_flushMutex;
    std::condition_variable m_flushCv;
    bool m_flushDone = false;
};
}
