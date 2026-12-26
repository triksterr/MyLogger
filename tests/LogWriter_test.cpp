// @file LogWriter_test.cpp
// Unit-тесты потока-писателя LogWriter (очередь, таймер, остановка/join, ошибки).

#include "LogWriter.h"

#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <string>
#include <system_error>
#include <thread>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// V802: поля WriterEvent упорядочены по убыванию размера — структура занимает 72 байта на x64.
static_assert(sizeof(WriterEvent) == 72, "WriterEvent must be 72 bytes on x64");

const LocalTime kCreatedAt{2026, 12, 25, 11, 0, 0};
const LocalTime kEventTime{2026, 12, 25, 11, 0, 5};
const LocalTime kClipboardTime{2026, 12, 25, 11, 0, 7};

const std::string kHeader =
    "MyLogger 1.0.0\r\nFile created: 25.12.2026 11:00:00\r\n\r\n";

/// @brief Временный файл, удаляемый при выходе из области видимости.
class TempFile
{
public:
    TempFile()
    {
        static int counter = 0;
        ++counter;
        const auto* testInfo = ::testing::UnitTest::GetInstance()->current_test_info();
        const std::string testName = (testInfo != nullptr) ? testInfo->name() : "test";
        const std::wstring wideTestName(testName.begin(), testName.end());
        const std::filesystem::path path = std::filesystem::temp_directory_path()
            / (L"mylogger_logwriter_" + wideTestName + L"_" + std::to_wstring(counter) + L".txt");
        m_path = path.wstring();
    }

    ~TempFile()
    {
        std::error_code error;
        std::filesystem::remove(std::filesystem::path(m_path), error);
    }

    const std::wstring& path() const
    {
        return m_path;
    }

private:
    std::wstring m_path;
};

std::string readAllBytes(const std::wstring& filePath)
{
    std::ifstream input(std::filesystem::path(filePath), std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
}

bool waitUntil(const std::function<bool()>& predicate, std::chrono::milliseconds timeout)
{
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    while (std::chrono::steady_clock::now() < deadline)
    {
        if (predicate())
        {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return predicate();
}

WriterEvent makeKey(std::uint32_t vkCode, const LocalTime& wallTime, std::uint64_t monotonicMs)
{
    WriterEvent event;
    event.vkCode = vkCode;
    event.wallTime = wallTime;
    event.monotonicMs = monotonicMs;
    return event;
}

KeyTranslation translateTestKey(const WriterEvent& event)
{
    switch (event.vkCode)
    {
    case 1:
        return KeyTranslation{KeyAction::Text, L"Hello"};
    case 2:
        return KeyTranslation{KeyAction::Text, L"A"};
    case 3:
        return KeyTranslation{KeyAction::Text, L"B"};
    case 4:
        return KeyTranslation{KeyAction::Text, L"C"};
    case 5:
        return KeyTranslation{KeyAction::Text, L"D"};
    case 10:
        return KeyTranslation{KeyAction::Text, L"При"};
    case 11:
        return KeyTranslation{KeyAction::Text, L"вет"};
    case 100:
        return KeyTranslation{KeyAction::Backspace, L""};
    case 13:
        return KeyTranslation{KeyAction::Enter, L""};
    case 14:
        return KeyTranslation{KeyAction::Separator, L""};
    default:
        return KeyTranslation{KeyAction::Ignore, L""};
    }
}

// Поток-писатель записывает текстовый блок и корректно завершается по stop() с join.
TEST(LogWriterTests, Should_WriteTextBlockAndJoin_When_StopCalled)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    EXPECT_TRUE(writer.isRunning());
    ASSERT_TRUE(writer.postEvent(makeKey(1, kEventTime, 1000)));

    writer.stop();
    EXPECT_FALSE(writer.isRunning());

    const std::string expected = std::string(kUtf8Bom) + kHeader
        + "25.12.2026 11:00:05\r\nHello\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Блок закрывается по таймауту простоя (настраиваемый короткий интервал для теста).
TEST(LogWriterTests, Should_CloseBlockByTimeout_When_IdleTimeoutElapsed)
{
    TempFile file;
    LogWriter writer(translateTestKey, {}, 50);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    const std::uint64_t now = static_cast<std::uint64_t>(GetTickCount64());
    ASSERT_TRUE(writer.postEvent(makeKey(2, kEventTime, now)));

    const std::string expected = std::string(kUtf8Bom) + kHeader
        + "25.12.2026 11:00:05\r\nA\r\n\r\n";
    EXPECT_TRUE(waitUntil([&file, &expected]()
    {
        return readAllBytes(file.path()) == expected;
    }, std::chrono::milliseconds(2000)));

    writer.stop();
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// События обрабатываются в порядке очереди; Enter и разделитель превращаются в переводы строк.
TEST(LogWriterTests, Should_PreserveOrder_When_MultipleEventsPostedBeforeStop)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    ASSERT_TRUE(writer.postEvent(makeKey(2, kEventTime, 1000)));
    ASSERT_TRUE(writer.postEvent(makeKey(3, kEventTime, 1100)));
    ASSERT_TRUE(writer.postEvent(makeKey(13, kEventTime, 1200)));
    ASSERT_TRUE(writer.postEvent(makeKey(4, kEventTime, 1300)));
    ASSERT_TRUE(writer.postEvent(makeKey(14, kEventTime, 1400)));
    ASSERT_TRUE(writer.postEvent(makeKey(5, kEventTime, 1500)));

    writer.stop();

    const std::string expected = std::string(kUtf8Bom) + kHeader
        + "25.12.2026 11:00:05\r\nAB\r\nC\r\nD\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Буфер обмена закрывает текстовый блок и пишется отдельным блоком со своим временем.
TEST(LogWriterTests, Should_EmitSeparateClipboardBlocks_When_PostClipboard)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    ASSERT_TRUE(writer.postEvent(makeKey(2, kEventTime, 1000)));
    ASSERT_TRUE(writer.postClipboard(L"Clip1", kClipboardTime, 1100));
    ASSERT_TRUE(writer.postClipboard(L"Clip2", kClipboardTime, 50000));

    writer.stop();

    const std::string expected = std::string(kUtf8Bom) + kHeader
        + "25.12.2026 11:00:05\r\nA\r\n\r\n"
        + "25.12.2026 11:00:07\r\nClip1\r\n\r\n"
        + "25.12.2026 11:00:07\r\nClip2\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Запрос flushActiveBlock сразу закрывает активный блок без ожидания таймаута 5 с.
TEST(LogWriterTests, Should_FlushActiveBlockImmediately_When_FlushRequested)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    ASSERT_TRUE(writer.postEvent(makeKey(2, kEventTime, 1000)));
    ASSERT_TRUE(writer.flushActiveBlock());

    const std::string expected = std::string(kUtf8Bom) + kHeader
        + "25.12.2026 11:00:05\r\nA\r\n\r\n";
    EXPECT_TRUE(waitUntil([&file, &expected]()
    {
        return readAllBytes(file.path()) == expected;
    }, std::chrono::milliseconds(2000)));

    writer.stop();
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Исправление свитчера раскладки: Backspace удаляет ранее набранные символы, новый текст дописывается.
TEST(LogWriterTests, Should_ApplyLayoutSwitcherCorrections_When_BackspaceAndTextPosted)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    ASSERT_TRUE(writer.postEvent(makeKey(2, kEventTime, 1000)));
    ASSERT_TRUE(writer.postEvent(makeKey(3, kEventTime, 1100)));
    ASSERT_TRUE(writer.postEvent(makeKey(4, kEventTime, 1200)));
    ASSERT_TRUE(writer.postEvent(makeKey(100, kEventTime, 1300)));
    ASSERT_TRUE(writer.postEvent(makeKey(100, kEventTime, 1400)));
    ASSERT_TRUE(writer.postEvent(makeKey(100, kEventTime, 1500)));
    ASSERT_TRUE(writer.postEvent(makeKey(10, kEventTime, 1600)));
    ASSERT_TRUE(writer.postEvent(makeKey(11, kEventTime, 1700)));

    writer.stop();

    const std::string expected = std::string(kUtf8Bom) + kHeader
        + "25.12.2026 11:00:05\r\nПривет\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// flushActiveBlockAndWait синхронно закрывает активный блок и сбрасывает файл на диск.
TEST(LogWriterTests, Should_FlushActiveBlockSynchronously_When_FlushAndWaitCalled)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    ASSERT_TRUE(writer.postEvent(makeKey(2, kEventTime, 1000)));
    ASSERT_TRUE(writer.flushActiveBlockAndWait(2000));

    const std::string expected = std::string(kUtf8Bom) + kHeader
        + "25.12.2026 11:00:05\r\nA\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);

    writer.stop();
}

// Игнорируемые события не создают блок; в файле остаётся только шапка.
TEST(LogWriterTests, Should_NotCreateBlock_When_TranslatorReturnsIgnore)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    ASSERT_TRUE(writer.postEvent(makeKey(999, kEventTime, 1000)));

    writer.stop();

    const std::string expected = std::string(kUtf8Bom) + kHeader;
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Повторный stop() безопасен; после stop() постановка событий возвращает false.
TEST(LogWriterTests, Should_BeSafe_When_StopCalledTwice)
{
    TempFile file;
    LogWriter writer(translateTestKey);

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    writer.stop();
    writer.stop();

    EXPECT_FALSE(writer.isRunning());
    EXPECT_FALSE(writer.postEvent(makeKey(2, kEventTime, 1000)));
    EXPECT_FALSE(writer.postClipboard(L"text", kEventTime, 1000));
}

// Открытие файла в недоступном каталоге возвращает LogOpenFailed и не запускает поток.
TEST(LogWriterTests, Should_ReturnLogOpenFailed_When_PathUnavailable)
{
    const std::filesystem::path unavailable = std::filesystem::temp_directory_path()
        / L"mylogger_no_such_logwriter_dir" / L"log.txt";
    LogWriter writer(translateTestKey);

    const LogWriterStatus status = writer.start(unavailable.wstring(), "1.0.0", kCreatedAt);

    EXPECT_EQ(status, LogWriterStatus::LogOpenFailed);
    EXPECT_FALSE(writer.isRunning());
    writer.stop();
}

// Ошибка записи блока передаётся в error-callback и поток завершается без падения.
TEST(LogWriterTests, Should_ReportError_When_BlockWriteFailed)
{
    TempFile file;
    std::atomic<bool> isErrorReported{false};
    std::atomic<int> errorStatus{0};

    LogWriter writer(
        translateTestKey,
        [&isErrorReported, &errorStatus](LogFileStatus status)
        {
            errorStatus.store(static_cast<int>(status), std::memory_order_relaxed);
            isErrorReported.store(true, std::memory_order_release);
        },
        5000,
        {},
        [](const WriterBlock&) { return LogFileStatus::WriteFailed; });

    ASSERT_EQ(writer.start(file.path(), "1.0.0", kCreatedAt), LogWriterStatus::Success);
    ASSERT_TRUE(writer.postClipboard(L"X", kEventTime, 1000));

    EXPECT_TRUE(waitUntil([&isErrorReported]()
    {
        return isErrorReported.load(std::memory_order_acquire);
    }, std::chrono::milliseconds(2000)));
    EXPECT_EQ(errorStatus.load(), static_cast<int>(LogFileStatus::WriteFailed));

    writer.stop();
    EXPECT_FALSE(writer.isRunning());
}
}
}
