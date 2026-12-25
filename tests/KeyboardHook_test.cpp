// @file KeyboardHook_test.cpp
// Unit-тесты чистого трекера состояния клавиатуры.

#include "KeyboardHook.h"

#include <filesystem>
#include <string>
#include <system_error>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
/// @brief Формирует временный путь для файла лога теста хука.
/// @param tag Короткий тег имени файла.
/// @return Полный путь во временном каталоге.
std::wstring makeTempHookLogPath(const std::wstring& tag)
{
    static int counter = 0;
    ++counter;
    std::error_code error;
    const std::filesystem::path base = std::filesystem::temp_directory_path(error);
    return (base / (L"mylogger_hook_" + tag + L"_" + std::to_wstring(counter) + L".txt")).wstring();
}

// Хук клавиатуры устанавливается и снимается (в неинтерактивной сессии допускается пропуск).
TEST(KeyboardHookTests, Should_InstallAndUninstall_When_Started)
{
    const std::wstring path = makeTempHookLogPath(L"keyboard");
    std::error_code error;
    std::filesystem::remove(std::filesystem::path(path), error);

    LogWriter writer([](const WriterEvent&) { return KeyTranslation{}; });
    ASSERT_EQ(writer.start(path, "1.0.0", LocalTime{2026, 12, 25, 12, 0, 0}), LogWriterStatus::Success);

    KeyboardHook hook;
    if (!hook.start(writer))
    {
        writer.stop();
        std::filesystem::remove(std::filesystem::path(path), error);
        GTEST_SKIP() << "SetWindowsHookEx(WH_KEYBOARD_LL) недоступен в текущей сессии";
    }

    EXPECT_TRUE(hook.isInstalled());
    hook.stop();
    EXPECT_FALSE(hook.isInstalled());
    writer.stop();
    std::filesystem::remove(std::filesystem::path(path), error);
}

// Новый трекер не имеет зажатых модификаторов; начальные тоглы задаются конструктором.
TEST(KeyboardStateTrackerTests, Should_HaveInitialState_When_Created)
{
    const KeyboardStateTracker emptyTracker;
    EXPECT_EQ(emptyTracker.modifiers(), 0u);
    EXPECT_EQ(emptyTracker.toggles(), 0u);

    const KeyboardStateTracker toggledTracker(true, true, true);
    EXPECT_EQ(
        toggledTracker.toggles(),
        KeyToggle::kCapsLock | KeyToggle::kNumLock | KeyToggle::kScrollLock);
}

// Левый и правый Shift независимо изменяют бит Shift; отпускание одной стороны сохраняет бит, пока зажата другая.
TEST(KeyboardStateTrackerTests, Should_TrackBothShiftSides_WhenKeysPressedAndReleased)
{
    KeyboardStateTracker tracker;

    tracker.update(VK_LSHIFT, true);
    EXPECT_EQ(tracker.modifiers(), KeyModifier::kShift);
    tracker.update(VK_RSHIFT, true);
    EXPECT_EQ(tracker.modifiers(), KeyModifier::kShift);
    tracker.update(VK_LSHIFT, false);
    EXPECT_EQ(tracker.modifiers(), KeyModifier::kShift);
    tracker.update(VK_RSHIFT, false);
    EXPECT_EQ(tracker.modifiers(), 0u);
}

// Ctrl, Alt и Win (левые/правые) отслеживаются независимо и объединяются в маску.
TEST(KeyboardStateTrackerTests, Should_TrackCtrlAltWinModifiers_WhenPressed)
{
    KeyboardStateTracker tracker;

    tracker.update(VK_LCONTROL, true);
    tracker.update(VK_RMENU, true);
    tracker.update(VK_LWIN, true);
    EXPECT_EQ(
        tracker.modifiers(),
        KeyModifier::kCtrl | KeyModifier::kAlt | KeyModifier::kWin);

    tracker.update(VK_RCONTROL, true);
    tracker.update(VK_LCONTROL, false);
    EXPECT_NE(tracker.modifiers() & KeyModifier::kCtrl, 0u);

    tracker.update(VK_RCONTROL, false);
    tracker.update(VK_RMENU, false);
    tracker.update(VK_LWIN, false);
    EXPECT_EQ(tracker.modifiers(), 0u);
}

// Обобщённые коды VK_SHIFT/VK_CONTROL/VK_MENU также учитываются.
TEST(KeyboardStateTrackerTests, Should_TrackGenericModifierKeys_WhenPressed)
{
    KeyboardStateTracker tracker;

    tracker.update(VK_SHIFT, true);
    tracker.update(VK_CONTROL, true);
    tracker.update(VK_MENU, true);
    EXPECT_EQ(
        tracker.modifiers(),
        KeyModifier::kShift | KeyModifier::kCtrl | KeyModifier::kAlt);

    tracker.update(VK_SHIFT, false);
    tracker.update(VK_CONTROL, false);
    tracker.update(VK_MENU, false);
    EXPECT_EQ(tracker.modifiers(), 0u);
}

// CapsLock/NumLock/ScrollLock переключаются по нажатию (без повтора при удержании) и не меняются по keyup.
TEST(KeyboardStateTrackerTests, Should_ToggleLockStates_WhenKeyPressedWithoutRepeat)
{
    KeyboardStateTracker tracker;

    tracker.update(VK_CAPITAL, true);
    tracker.update(VK_CAPITAL, true);
    EXPECT_NE(tracker.toggles() & KeyToggle::kCapsLock, 0u);
    tracker.update(VK_CAPITAL, false);
    tracker.update(VK_CAPITAL, true);
    EXPECT_EQ(tracker.toggles() & KeyToggle::kCapsLock, 0u);

    tracker.update(VK_NUMLOCK, true);
    EXPECT_NE(tracker.toggles() & KeyToggle::kNumLock, 0u);
    tracker.update(VK_NUMLOCK, false);

    tracker.update(VK_SCROLL, true);
    EXPECT_NE(tracker.toggles() & KeyToggle::kScrollLock, 0u);
    tracker.update(VK_SCROLL, false);

    tracker.update(VK_CAPITAL, false);
    tracker.update(VK_NUMLOCK, false);
    tracker.update(VK_SCROLL, false);
    EXPECT_EQ(tracker.toggles() & KeyToggle::kCapsLock, 0u);
}

// Обычные клавиши и keyup переключателей не меняют маску модификаторов.
TEST(KeyboardStateTrackerTests, Should_NotChangeModifiers_When_RegularKeyOrKeyUpGiven)
{
    KeyboardStateTracker tracker;

    tracker.update('A', true);
    tracker.update('A', false);
    tracker.update(VK_CAPITAL, false);
    EXPECT_EQ(tracker.modifiers(), 0u);
}
}
}
