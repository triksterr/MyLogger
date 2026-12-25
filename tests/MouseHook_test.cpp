// @file MouseHook_test.cpp
// Unit-тесты классификации кликов мыши и формирования событий MouseButton.

#include "MouseHook.h"

#include "KeyConverter.h"

#include <filesystem>
#include <string>
#include <system_error>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
const LocalTime kMouseTime{2026, 12, 25, 12, 0, 0};

/// @brief Формирует временный путь для файла лога теста хука мыши.
/// @param tag Короткий тег имени файла.
/// @return Полный путь во временном каталоге.
std::wstring makeTempMouseLogPath(const std::wstring& tag)
{
    static int counter = 0;
    ++counter;
    std::error_code error;
    const std::filesystem::path base = std::filesystem::temp_directory_path(error);
    return (base / (L"mylogger_mousehook_" + tag + L"_" + std::to_wstring(counter) + L".txt")).wstring();
}

// Хук мыши устанавливается и снимается (в неинтерактивной сессии допускается пропуск).
TEST(MouseHookTests, Should_InstallAndUninstall_When_Started)
{
    const std::wstring path = makeTempMouseLogPath(L"mouse");
    std::error_code error;
    std::filesystem::remove(std::filesystem::path(path), error);

    LogWriter writer([](const WriterEvent&) { return KeyTranslation{}; });
    ASSERT_EQ(writer.start(path, "1.0.0", LocalTime{2026, 12, 25, 12, 0, 0}), LogWriterStatus::Success);

    KeyboardStateTracker state;
    MouseHook hook;
    if (!hook.start(writer, state))
    {
        writer.stop();
        std::filesystem::remove(std::filesystem::path(path), error);
        GTEST_SKIP() << "SetWindowsHookEx(WH_MOUSE_LL) недоступен в текущей сессии";
    }

    EXPECT_TRUE(hook.isInstalled());
    hook.stop();
    EXPECT_FALSE(hook.isInstalled());
    writer.stop();
    std::filesystem::remove(std::filesystem::path(path), error);
}

// Нажатия левой/правой/средней/X кнопок поддерживаются; движение, колесо и отпускание — нет.
TEST(MouseHookTests, Should_SupportButtonDownMessages_When_Classifying)
{
    EXPECT_TRUE(isSupportedMouseButtonDown(WM_LBUTTONDOWN));
    EXPECT_TRUE(isSupportedMouseButtonDown(WM_RBUTTONDOWN));
    EXPECT_TRUE(isSupportedMouseButtonDown(WM_MBUTTONDOWN));
    EXPECT_TRUE(isSupportedMouseButtonDown(WM_XBUTTONDOWN));

    EXPECT_FALSE(isSupportedMouseButtonDown(WM_MOUSEMOVE));
    EXPECT_FALSE(isSupportedMouseButtonDown(WM_MOUSEWHEEL));
    EXPECT_FALSE(isSupportedMouseButtonDown(WM_MOUSEHWHEEL));
    EXPECT_FALSE(isSupportedMouseButtonDown(WM_LBUTTONUP));
    EXPECT_FALSE(isSupportedMouseButtonDown(WM_RBUTTONUP));
    EXPECT_FALSE(isSupportedMouseButtonDown(WM_MBUTTONUP));
    EXPECT_FALSE(isSupportedMouseButtonDown(WM_XBUTTONUP));
}

// Сформированное событие кнопки без модификаторов классифицируется как разделитель.
TEST(MouseHookTests, Should_BuildSeparatorEvent_When_ButtonDownWithoutModifiers)
{
    WriterEvent event;

    ASSERT_TRUE(buildMouseButtonEvent(
        WM_LBUTTONDOWN, 0, 0, 0, kMouseTime, 1234, event));

    EXPECT_EQ(event.type, WriterEventType::MouseButton);
    EXPECT_EQ(event.vkCode, static_cast<std::uint32_t>(WM_LBUTTONDOWN));
    EXPECT_EQ(event.monotonicMs, 1234u);
    EXPECT_EQ(event.wallTime.year, kMouseTime.year);
    EXPECT_EQ(event.flags, 0u);
    EXPECT_EQ(classifyKey(event), KeyClass::Separator);
}

// Все поддерживаемые кнопки без модификаторов дают разделитель; с модификаторами — игнорируются.
TEST(MouseHookTests, Should_ClassifyClicks_When_ModifiersUsed)
{
    const UINT messages[] = {WM_LBUTTONDOWN, WM_RBUTTONDOWN, WM_MBUTTONDOWN, WM_XBUTTONDOWN};
    for (const UINT message : messages)
    {
        WriterEvent event;
        ASSERT_TRUE(buildMouseButtonEvent(message, 0, 0, 0, kMouseTime, 1000, event));
        EXPECT_EQ(classifyKey(event), KeyClass::Separator);

        ASSERT_TRUE(buildMouseButtonEvent(message, 0, KeyModifier::kShift, 0, kMouseTime, 1000, event));
        EXPECT_EQ(classifyKey(event), KeyClass::Ignore);
        ASSERT_TRUE(buildMouseButtonEvent(message, 0, KeyModifier::kCtrl, 0, kMouseTime, 1000, event));
        EXPECT_EQ(classifyKey(event), KeyClass::Ignore);
        ASSERT_TRUE(buildMouseButtonEvent(message, 0, KeyModifier::kAlt, 0, kMouseTime, 1000, event));
        EXPECT_EQ(classifyKey(event), KeyClass::Ignore);
        ASSERT_TRUE(buildMouseButtonEvent(message, 0, KeyModifier::kWin, 0, kMouseTime, 1000, event));
        EXPECT_EQ(classifyKey(event), KeyClass::Ignore);
    }
}

// Синтетические клики (LLMHF_INJECTED / LLMHF_LOWER_IL_INJECTED) игнорируются.
TEST(MouseHookTests, Should_IgnoreInjectedClicks_When_InjectedFlagSet)
{
    WriterEvent event;

    EXPECT_FALSE(buildMouseButtonEvent(
        WM_LBUTTONDOWN, LLMHF_INJECTED, 0, 0, kMouseTime, 1000, event));
    EXPECT_FALSE(buildMouseButtonEvent(
        WM_LBUTTONDOWN, LLMHF_LOWER_IL_INJECTED, 0, 0, kMouseTime, 1000, event));
}

// Движение и колесо не формируют событие.
TEST(MouseHookTests, Should_NotBuildEvent_When_MouseMoveOrWheel)
{
    WriterEvent event;

    EXPECT_FALSE(buildMouseButtonEvent(
        WM_MOUSEMOVE, 0, 0, 0, kMouseTime, 1000, event));
    EXPECT_FALSE(buildMouseButtonEvent(
        WM_MOUSEWHEEL, 0, 0, 0, kMouseTime, 1000, event));
    EXPECT_FALSE(buildMouseButtonEvent(
        WM_MOUSEHWHEEL, 0, 0, 0, kMouseTime, 1000, event));
}
}
}
