// @file LogFile_test.cpp
// Unit-тесты файлового писателя лога на временных файлах.

#include "LogFile.h"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
/// @brief Временный файл, удаляемый при выходе из области видимости.
class TempFile
{
public:
    explicit TempFile(const std::string& tag)
    {
        static int counter = 0;
        ++counter;
        const auto* testInfo = ::testing::UnitTest::GetInstance()->current_test_info();
        const std::string testName = (testInfo != nullptr) ? testInfo->name() : "test";
        const std::wstring wideTestName(testName.begin(), testName.end());
        const std::filesystem::path path = std::filesystem::temp_directory_path()
            / (L"mylogger_logfile_" + wideTestName + L"_" + std::to_wstring(counter) + L".txt");
        m_path = path.wstring();
        (void)tag;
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

void writeRawBytes(const std::wstring& filePath, std::string_view data)
{
    std::ofstream output(std::filesystem::path(filePath), std::ios::binary | std::ios::trunc);
    output.write(data.data(), static_cast<std::streamsize>(data.size()));
}

const LocalTime kCreatedAt{2026, 12, 20, 10, 0, 0};
const LocalTime kFirstBlockAt{2026, 12, 20, 10, 0, 5};
const LocalTime kSecondBlockAt{2026, 12, 20, 10, 0, 12};

// Новый файл создаётся с BOM, шапкой и записанным блоком.
TEST(LogFileTests, Should_CreateNewFileWithBomHeaderAndBlock_When_Opened)
{
    TempFile file("new");
    LogFile log;

    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    ASSERT_TRUE(log.isOpen());
    ASSERT_EQ(log.writeBlock(kFirstBlockAt, u8"Привет"), LogFileStatus::Success);
    log.close();

    const std::string expected = std::string(kUtf8Bom)
        + "MyLogger 1.0.0\r\nFile created: 20.12.2026 10:00:00\r\n\r\n"
        + "20.12.2026 10:00:05\r\n" + u8"Привет" + "\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Для существующего непустого файла BOM и шапка не добавляются, блок дописывается в конец.
TEST(LogFileTests, Should_AppendWithoutHeader_When_ExistingFileNonEmpty)
{
    TempFile file("existing");
    writeRawBytes(file.path(), "existing\r\n\r\n");
    LogFile log;

    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    ASSERT_EQ(log.writeBlock(kFirstBlockAt, u8"Блок"), LogFileStatus::Success);
    log.close();

    const std::string expected = std::string("existing\r\n\r\n")
        + "20.12.2026 10:00:05\r\n" + u8"Блок" + "\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Существующий пустой файл (0 байт) получает BOM и шапку, как новый.
TEST(LogFileTests, Should_WriteBomAndHeader_When_ExistingFileEmpty)
{
    TempFile file("empty");
    writeRawBytes(file.path(), "");
    LogFile log;

    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    ASSERT_EQ(log.writeBlock(kFirstBlockAt, u8"Текст"), LogFileStatus::Success);
    log.close();

    const std::string expected = std::string(kUtf8Bom)
        + "MyLogger 1.0.0\r\nFile created: 20.12.2026 10:00:00\r\n\r\n"
        + "20.12.2026 10:00:05\r\n" + u8"Текст" + "\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Файл, содержащий только UTF-8 BOM, считается пустым: шапка дописывается после BOM без дублирования BOM.
TEST(LogFileTests, Should_WriteHeaderAfterBom_When_ExistingFileContainsOnlyBom)
{
    TempFile file("bom_only");
    writeRawBytes(file.path(), kUtf8Bom);
    LogFile log;

    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    ASSERT_EQ(log.writeBlock(kFirstBlockAt, u8"Текст"), LogFileStatus::Success);
    log.close();

    const std::string expected = std::string(kUtf8Bom)
        + "MyLogger 1.0.0\r\nFile created: 20.12.2026 10:00:00\r\n\r\n"
        + "20.12.2026 10:00:05\r\n" + u8"Текст" + "\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Несколько блоков разделяются ровно одной пустой строкой, переводы строк — CRLF.
TEST(LogFileTests, Should_SeparateMultipleBlocksByEmptyLine_When_Written)
{
    TempFile file("blocks");
    LogFile log;

    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    ASSERT_EQ(log.writeBlock(kFirstBlockAt, u8"Первый"), LogFileStatus::Success);
    ASSERT_EQ(log.writeBlock(kSecondBlockAt, u8"Второй"), LogFileStatus::Success);
    log.close();

    const std::string expected = std::string(kUtf8Bom)
        + "MyLogger 1.0.0\r\nFile created: 20.12.2026 10:00:00\r\n\r\n"
        + "20.12.2026 10:00:05\r\n" + u8"Первый" + "\r\n\r\n"
        + "20.12.2026 10:00:12\r\n" + u8"Второй" + "\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Если существующий файл не заканчивается пустой строкой, перед блоком добавляется разделитель.
TEST(LogFileTests, Should_AddSeparator_When_ExistingFileHasNoBlankLine)
{
    TempFile file("no_blank");
    writeRawBytes(file.path(), "old line");
    LogFile log;

    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    ASSERT_EQ(log.writeBlock(kFirstBlockAt, u8"Новый"), LogFileStatus::Success);
    log.close();

    const std::string expected = std::string("old line\r\n\r\n")
        + "20.12.2026 10:00:05\r\n" + u8"Новый" + "\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Повторное открытие файла не дублирует BOM и шапку; блоки остаются разделены пустой строкой.
TEST(LogFileTests, Should_NotDuplicateHeader_When_OpenedSecondTime)
{
    TempFile file("second_session");

    {
        LogFile first;
        ASSERT_EQ(first.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
        ASSERT_EQ(first.writeBlock(kFirstBlockAt, u8"Первый"), LogFileStatus::Success);
        first.close();
    }

    {
        LogFile second;
        ASSERT_EQ(second.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
        ASSERT_EQ(second.writeBlock(kSecondBlockAt, u8"Второй"), LogFileStatus::Success);
        second.close();
    }

    const std::string expected = std::string(kUtf8Bom)
        + "MyLogger 1.0.0\r\nFile created: 20.12.2026 10:00:00\r\n\r\n"
        + "20.12.2026 10:00:05\r\n" + u8"Первый" + "\r\n\r\n"
        + "20.12.2026 10:00:12\r\n" + u8"Второй" + "\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// Пустой блок не записывается и не добавляет данных в файл.
TEST(LogFileTests, Should_IgnoreEmptyBlock_When_WriteBlockEmpty)
{
    TempFile file("empty_block");
    LogFile log;

    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    ASSERT_EQ(log.writeBlock(kFirstBlockAt, ""), LogFileStatus::Success);
    log.close();

    const std::string expected = std::string(kUtf8Bom)
        + "MyLogger 1.0.0\r\nFile created: 20.12.2026 10:00:00\r\n\r\n";
    EXPECT_EQ(readAllBytes(file.path()), expected);
}

// flush и close работают корректно; повторный open и операции после close возвращают статусы.
TEST(LogFileTests, Should_ReturnStatuses_When_FlushCloseAndReopenCalled)
{
    TempFile file("statuses");
    LogFile log;

    EXPECT_EQ(log.flush(), LogFileStatus::NotOpen);
    EXPECT_EQ(log.writeBlock(kFirstBlockAt, u8"Текст"), LogFileStatus::NotOpen);
    ASSERT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::Success);
    EXPECT_EQ(log.open(file.path(), "1.0.0", kCreatedAt), LogFileStatus::AlreadyOpen);
    EXPECT_EQ(log.flush(), LogFileStatus::Success);
    log.close();
    log.close();
    EXPECT_FALSE(log.isOpen());
    EXPECT_EQ(log.flush(), LogFileStatus::NotOpen);
    EXPECT_EQ(log.writeBlock(kFirstBlockAt, u8"Текст"), LogFileStatus::NotOpen);
}

// Открытие файла в недоступном каталоге возвращает ошибку без падения.
TEST(LogFileTests, Should_ReturnOpenFailed_When_PathUnavailable)
{
    const std::filesystem::path unavailable = std::filesystem::temp_directory_path()
        / L"mylogger_no_such_directory" / L"log.txt";
    LogFile log;

    const LogFileStatus status = log.open(unavailable.wstring(), "1.0.0", kCreatedAt);

    EXPECT_EQ(status, LogFileStatus::OpenFailed);
    EXPECT_FALSE(log.isOpen());
}
}
}
