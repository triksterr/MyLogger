// @file LogOpener_test.cpp
// Unit-тесты вспомогательных функций открытия файла лога.

#include "LogOpener.h"

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// Ctrl+End разрешён только при совпадении ненулевого PID редактора с PID активного окна.
TEST(LogOpenerTests, Should_AllowScrollOnlyForTargetProcess_When_ProcessIdsProvided)
{
    EXPECT_FALSE(canSendScrollToProcess(0, 0));
    EXPECT_FALSE(canSendScrollToProcess(0, 123));
    EXPECT_FALSE(canSendScrollToProcess(123, 0));
    EXPECT_FALSE(canSendScrollToProcess(123, 456));
    EXPECT_TRUE(canSendScrollToProcess(123, 123));
}

// Пустой путь к логу не запускает редактор и возвращает LaunchFailed.
TEST(LogOpenerTests, Should_Fail_When_LogPathEmpty)
{
    EXPECT_EQ(openLogFile(L"", 0), LogOpenStatus::LaunchFailed);
}
}
}
