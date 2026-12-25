// @file SingleInstance_test.cpp
// Unit-тесты защиты от запуска второго экземпляра приложения.

#include <gtest/gtest.h>

#include <string>

#include <windows.h>

#include "SingleInstance.h"

namespace mylogger
{
namespace
{
std::wstring makeUniqueMutexName(const wchar_t* suffix)
{
    return L"SingleInstanceTest_" + std::to_wstring(GetCurrentProcessId()) + L"_" + suffix;
}

// Проверяет, что первый экземпляр захватывает мьютекс, а release освобождает его.
TEST(SingleInstanceTests, Should_AcquireAndRelease_When_NotHeld)
{
    SingleInstance instance;
    const SingleInstanceResult result = instance.acquire(makeUniqueMutexName(L"basic"));

    ASSERT_EQ(result.status, SingleInstanceStatus::Acquired);
    EXPECT_TRUE(result.isAcquired());
    EXPECT_TRUE(instance.isAcquired());

    instance.release();
    EXPECT_FALSE(instance.isAcquired());
}

// Проверяет, что второй экземпляр получает AlreadyRunning, пока первый держит мьютекс.
TEST(SingleInstanceTests, Should_ReportAlreadyRunning_When_SecondInstanceCreated)
{
    const std::wstring name = makeUniqueMutexName(L"second");
    SingleInstance first;
    ASSERT_EQ(first.acquire(name).status, SingleInstanceStatus::Acquired);

    SingleInstance second;
    const SingleInstanceResult result = second.acquire(name);
    EXPECT_EQ(result.status, SingleInstanceStatus::AlreadyRunning);
    EXPECT_FALSE(result.isAcquired());
    EXPECT_FALSE(second.isAcquired());

    first.release();
}

// Проверяет, что после освобождения мьютекса новый экземпляр снова его захватывает.
TEST(SingleInstanceTests, Should_AcquireAgain_When_PreviousReleased)
{
    const std::wstring name = makeUniqueMutexName(L"reacquire");
    SingleInstance first;
    ASSERT_EQ(first.acquire(name).status, SingleInstanceStatus::Acquired);
    first.release();

    SingleInstance second;
    const SingleInstanceResult result = second.acquire(name);
    EXPECT_EQ(result.status, SingleInstanceStatus::Acquired);
    EXPECT_TRUE(second.isAcquired());
}

// Проверяет формирование имени мьютекса с префиксом Local\ и сохранение явного префикса.
TEST(SingleInstanceTests, Should_AddLocalPrefix_When_NameHasNoNamespace)
{
    EXPECT_EQ(SingleInstance::makeMutexName(L"MyLogger"), L"Local\\MyLogger");
    EXPECT_EQ(SingleInstance::makeMutexName(L"Local\\MyLogger"), L"Local\\MyLogger");
    EXPECT_EQ(SingleInstance::makeMutexName(L"Global\\MyLogger"), L"Global\\MyLogger");
}
}
}
