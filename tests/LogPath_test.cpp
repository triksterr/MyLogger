// @file LogPath_test.cpp
// Unit-тесты формирования пути к файлу лога и санитизации имени пользователя.

#include "LogPath.h"

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// Запрещённые символы имени файла заменяются на подчёркивание.
TEST(LogPathTests, Should_SanitizeForbiddenChars_When_UserNameContainsThem)
{
    EXPECT_EQ(sanitizeUserName(L"a\\b/c:d*e?f\"g<h>i|j"), L"a_b_c_d_e_f_g_h_i_j");
}

// Управляющие символы (табуляция, перевод строки и т.п.) заменяются на подчёркивание.
TEST(LogPathTests, Should_ReplaceControlChars_When_UserNameContainsThem)
{
    EXPECT_EQ(sanitizeUserName(L"a\tb\nc"), L"a_b_c");
}

// Пробелы и точки по краям имени удаляются, внутренние символы сохраняются.
TEST(LogPathTests, Should_TrimSpacesAndDots_When_AtEdges)
{
    EXPECT_EQ(sanitizeUserName(L"  .Alex..  "), L"Alex");
}

// Если после очистки имя пустое, используется fallback-имя user.
TEST(LogPathTests, Should_ReturnUserFallback_When_SanitizedEmpty)
{
    EXPECT_EQ(sanitizeUserName(L""), L"user");
    EXPECT_EQ(sanitizeUserName(L"   "), L"user");
    EXPECT_EQ(sanitizeUserName(L". . ."), L"user");
}

// Корректное имя пользователя сохраняется без изменений.
TEST(LogPathTests, Should_KeepValidUserName_When_UserNameValid)
{
    EXPECT_EQ(sanitizeUserName(L"Alex_123"), L"Alex_123");
}

// Имя файла лога формируется как <санитизированное_имя>_keylog.txt.
TEST(LogPathTests, Should_FormLogFileName_When_UserNameGiven)
{
    EXPECT_EQ(makeLogFileName(L"Alex"), L"Alex_keylog.txt");
    EXPECT_EQ(makeLogFileName(L"DOM\\Alex"), L"DOM_Alex_keylog.txt");
    EXPECT_EQ(makeLogFileName(L""), L"user_keylog.txt");
}

// Полный путь соединяет папку «Документы» и имя файла лога.
TEST(LogPathTests, Should_BuildPath_When_DocumentsAndUserGiven)
{
    const LogPathResult result = buildLogPath(L"C:\\Users\\Alex\\Documents", L"Alex");

    EXPECT_TRUE(result.isSuccess());
    EXPECT_EQ(result.status, LogPathStatus::Success);
    EXPECT_EQ(result.path, L"C:\\Users\\Alex\\Documents\\Alex_keylog.txt");
}

// При наличии завершающего слэша в пути папки двойной слэш не добавляется.
TEST(LogPathTests, Should_NotDuplicateSeparator_When_DocumentsPathHasTrailingSlash)
{
    const LogPathResult result = buildLogPath(L"C:\\Users\\Alex\\Documents\\", L"Alex");

    EXPECT_TRUE(result.isSuccess());
    EXPECT_EQ(result.path, L"C:\\Users\\Alex\\Documents\\Alex_keylog.txt");
}

// Пустой путь к папке «Документы» возвращает ошибку DocumentsUnavailable.
TEST(LogPathTests, Should_ReturnDocumentsError_When_DocumentsPathEmpty)
{
    const LogPathResult result = buildLogPath(L"", L"Alex");

    EXPECT_FALSE(result.isSuccess());
    EXPECT_EQ(result.status, LogPathStatus::DocumentsUnavailable);
    EXPECT_TRUE(result.path.empty());
}

// На текущей системе путь к логу успешно получается и оканчивается на _keylog.txt.
TEST(LogPathTests, Should_ReturnLogPath_When_CurrentUserAvailable)
{
    const LogPathResult result = getLogFilePath();

    EXPECT_TRUE(result.isSuccess());
    EXPECT_FALSE(result.path.empty());
    const std::wstring expectedSuffix = L"_keylog.txt";
    ASSERT_GE(result.path.size(), expectedSuffix.size());
    EXPECT_EQ(result.path.compare(result.path.size() - expectedSuffix.size(), expectedSuffix.size(), expectedSuffix), 0);
}
}
}
