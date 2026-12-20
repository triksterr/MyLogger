// @file smoke_test.cpp
// Проверка работоспособности цепочки сборки и GoogleTest.
// Временный smoke-тест: будет дополнен/заменён реальными unit-тестами ядра.

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
TEST(SmokeTests, Should_HaveTwoByteWcharOnWindows)
{
    EXPECT_EQ(sizeof(wchar_t), 2u);
}
}
}
