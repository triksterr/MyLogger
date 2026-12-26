// @file PasswordGuard_test.cpp
// Unit-тесты определения полей пароля и разбора ключа -no-secret.

#include "PasswordGuard.h"

#include <windows.h>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
// Стиль ES_PASSWORD определяется независимо от остальных битов стиля.
TEST(PasswordGuardTests, Should_DetectPasswordStyle_WhenEsPasswordSet)
{
    EXPECT_TRUE(isPasswordStyle(ES_PASSWORD));
    EXPECT_TRUE(isPasswordStyle(WS_CHILD | WS_VISIBLE | ES_PASSWORD | ES_AUTOHSCROLL));
    EXPECT_FALSE(isPasswordStyle(0));
    EXPECT_FALSE(isPasswordStyle(ES_AUTOHSCROLL));
}

// Ключ -no-secret (без учёта регистра) отключает защиту секретов.
TEST(PasswordGuardTests, Should_DisableSecretProtection_When_NoSecretArgumentPresent)
{
    const wchar_t* withoutFlag[] = {L"MyLogger.exe", L"other"};
    EXPECT_FALSE(isSecretProtectionDisabled(2, withoutFlag));

    const wchar_t* withFlag[] = {L"MyLogger.exe", L"-no-secret"};
    EXPECT_TRUE(isSecretProtectionDisabled(2, withFlag));

    const wchar_t* upperFlag[] = {L"MyLogger.exe", L"-NO-SECRET"};
    EXPECT_TRUE(isSecretProtectionDisabled(2, upperFlag));

    const wchar_t* similarFlag[] = {L"MyLogger.exe", L"-no-secret-x"};
    EXPECT_FALSE(isSecretProtectionDisabled(2, similarFlag));

    EXPECT_FALSE(isSecretProtectionDisabled(0, nullptr));
}

// Отключённая защита не блокирует ввод; setEnabled меняет состояние.
TEST(PasswordGuardTests, Should_NotBlockInput_When_Disabled)
{
    PasswordGuard guard(false);
    EXPECT_FALSE(guard.isEnabled());
    EXPECT_FALSE(guard.shouldBlockInput());

    guard.setEnabled(true);
    EXPECT_TRUE(guard.isEnabled());
}
}
}
