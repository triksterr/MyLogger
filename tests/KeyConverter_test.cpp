// @file KeyConverter_test.cpp
// Unit-тесты классификации и преобразования событий клавиатуры/мыши.

#include "KeyConverter.h"

#include <string>

#include <windows.h>

#include <gtest/gtest.h>

namespace mylogger
{
namespace
{
/// @brief Создаёт сырое событие клавиатуры для теста.
/// @param vkCode Виртуальный код клавиши.
/// @param modifiers Битовые флаги модификаторов.
/// @param toggles Битовые флаги переключателей.
/// @return Событие типа Key.
WriterEvent makeKeyEvent(std::uint32_t vkCode, std::uint32_t modifiers = 0, std::uint32_t toggles = 0)
{
    WriterEvent event;
    event.vkCode = vkCode;
    event.modifiers = modifiers;
    event.toggles = toggles;
    return event;
}

/// @brief Создаёт сырое событие клика мыши для теста.
/// @param modifiers Битовые флаги модификаторов.
/// @return Событие типа MouseButton.
WriterEvent makeMouseEvent(std::uint32_t modifiers = 0)
{
    WriterEvent event;
    event.type = WriterEventType::MouseButton;
    event.modifiers = modifiers;
    return event;
}

/// @brief Проверяет, что все символы строки являются печатаемыми.
/// @param text Строка UTF-16.
/// @return true, если нет управляющих символов.
bool hasOnlyPrintableChars(const std::wstring& text)
{
    for (const wchar_t ch : text)
    {
        if (ch < 0x20 || ch == 0x7F)
        {
            return false;
        }
    }
    return true;
}

// Без модификаторов Enter классифицируется как Enter, Tab — как Tab.
TEST(KeyConverterTests, Should_ClassifyEnterAndTab_WhenNoModifiers)
{
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_RETURN)), KeyClass::Enter);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_TAB)), KeyClass::Tab);
}

// Клавиши навигации без модификаторов классифицируются как разделители.
TEST(KeyConverterTests, Should_ClassifyNavigationAsSeparator_WhenNoModifiers)
{
    const std::uint32_t navigationKeys[] = {
        VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN, VK_HOME, VK_END, VK_PRIOR, VK_NEXT
    };
    for (const std::uint32_t vk : navigationKeys)
    {
        EXPECT_EQ(classifyKey(makeKeyEvent(vk)), KeyClass::Separator);
    }
}

// Обычные буквы и Shift+буква — кандидаты на печатаемый текст; тоглы не меняют класс.
TEST(KeyConverterTests, Should_ClassifyPrintable_WhenPlainOrShiftedLetter)
{
    EXPECT_EQ(classifyKey(makeKeyEvent('A')), KeyClass::Printable);
    EXPECT_EQ(classifyKey(makeKeyEvent('A', KeyModifier::kShift)), KeyClass::Printable);
    EXPECT_EQ(
        classifyKey(makeKeyEvent('A', 0, KeyToggle::kCapsLock | KeyToggle::kNumLock)),
        KeyClass::Printable);
}

// Служебные клавиши и модификаторы без комбинаций полностью игнорируются.
TEST(KeyConverterTests, Should_IgnoreServiceKeysAndModifiers_WhenNoModifiers)
{
    const std::uint32_t ignoredKeys[] = {
        VK_BACK, VK_DELETE, VK_INSERT, VK_ESCAPE, VK_F1, VK_F12, VK_F24,
        VK_CAPITAL, VK_NUMLOCK, VK_SCROLL, VK_APPS, VK_PAUSE, VK_SNAPSHOT,
        VK_SHIFT, VK_LSHIFT, VK_RSHIFT, VK_CONTROL, VK_LCONTROL, VK_RCONTROL,
        VK_MENU, VK_LMENU, VK_RMENU, VK_LWIN, VK_RWIN
    };
    for (const std::uint32_t vk : ignoredKeys)
    {
        EXPECT_EQ(classifyKey(makeKeyEvent(vk)), KeyClass::Ignore);
    }
}

// Служебные комбинации с Ctrl/Alt/Win и Shift+навигация/Enter/Tab полностью игнорируются.
TEST(KeyConverterTests, Should_IgnoreShortcutCombinations_WhenModifiersUsed)
{
    EXPECT_EQ(classifyKey(makeKeyEvent('C', KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent('V', KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_TAB, KeyModifier::kAlt)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent('D', KeyModifier::kWin)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_RETURN, KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_RETURN, KeyModifier::kAlt)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_RETURN, KeyModifier::kWin)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_RETURN, KeyModifier::kShift | KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_RETURN, KeyModifier::kShift | KeyModifier::kAlt)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_TAB, KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_TAB, KeyModifier::kShift)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_LEFT, KeyModifier::kShift)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_LEFT, KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_LEFT, KeyModifier::kAlt)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_HOME, KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_END, KeyModifier::kShift)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_PRIOR, KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_NEXT, KeyModifier::kShift)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent('A', KeyModifier::kAlt)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeKeyEvent('A', KeyModifier::kCtrl)), KeyClass::Ignore);
}

// Shift+Enter трактуется как Enter; Shift+Tab и остальные Shift-комбинации остаются служебными.
TEST(KeyConverterTests, Should_TreatShiftEnterAsEnter_WhenShiftHeld)
{
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_RETURN, KeyModifier::kShift)), KeyClass::Enter);
    EXPECT_EQ(classifyKey(makeKeyEvent(VK_TAB, KeyModifier::kShift)), KeyClass::Ignore);
    EXPECT_EQ(
        classifyKey(makeKeyEvent('A', KeyModifier::kCtrl | KeyModifier::kShift)),
        KeyClass::Ignore);
    EXPECT_EQ(
        classifyKey(makeKeyEvent('A', KeyModifier::kAlt | KeyModifier::kShift)),
        KeyClass::Ignore);
}

// Ctrl+Alt является кандидатом AltGr только для печатаемых клавиш; служебные клавиши игнорируются.
TEST(KeyConverterTests, Should_ClassifyCtrlAltAsAltGrCandidate_WhenLetterGiven)
{
    EXPECT_EQ(
        classifyKey(makeKeyEvent('E', KeyModifier::kCtrl | KeyModifier::kAlt)),
        KeyClass::Printable);
    EXPECT_EQ(
        classifyKey(makeKeyEvent('E', KeyModifier::kCtrl | KeyModifier::kAlt | KeyModifier::kShift)),
        KeyClass::Printable);
    EXPECT_EQ(
        classifyKey(makeKeyEvent(VK_RETURN, KeyModifier::kCtrl | KeyModifier::kAlt)),
        KeyClass::Ignore);
    EXPECT_EQ(
        classifyKey(makeKeyEvent(VK_LEFT, KeyModifier::kCtrl | KeyModifier::kAlt)),
        KeyClass::Ignore);
    EXPECT_EQ(
        classifyKey(makeKeyEvent(VK_BACK, KeyModifier::kCtrl | KeyModifier::kAlt)),
        KeyClass::Ignore);
}

// Клик мыши без модификаторов — разделитель; с зажатыми модификаторами — служебная комбинация.
TEST(KeyConverterTests, Should_ClassifyMouseClick_WhenModifiersState)
{
    EXPECT_EQ(classifyKey(makeMouseEvent()), KeyClass::Separator);
    EXPECT_EQ(classifyKey(makeMouseEvent(KeyModifier::kShift)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeMouseEvent(KeyModifier::kCtrl)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeMouseEvent(KeyModifier::kAlt)), KeyClass::Ignore);
    EXPECT_EQ(classifyKey(makeMouseEvent(KeyModifier::kWin)), KeyClass::Ignore);
}

// translate() возвращает действия Enter/Tab/Separator/Ignore без обращения к ToUnicodeEx.
TEST(KeyConverterTests, Should_TranslateSpecialActions_WhenTranslateCalled)
{
    const KeyConverter converter;

    EXPECT_EQ(converter.translate(makeKeyEvent(VK_RETURN)).action, KeyAction::Enter);
    EXPECT_EQ(converter.translate(makeKeyEvent(VK_TAB)).action, KeyAction::Tab);
    EXPECT_EQ(converter.translate(makeKeyEvent(VK_LEFT)).action, KeyAction::Separator);
    EXPECT_EQ(converter.translate(makeMouseEvent()).action, KeyAction::Separator);
    EXPECT_EQ(converter.translate(makeKeyEvent(VK_DELETE)).action, KeyAction::Ignore);
}

// Служебная комбинация Ctrl+C не даёт текста и не вызывает преобразование в символ.
TEST(KeyConverterTests, Should_IgnoreCtrlC_WhenTranslated)
{
    const KeyConverter converter;

    const KeyTranslation translation = converter.translate(makeKeyEvent('C', KeyModifier::kCtrl));

    EXPECT_EQ(translation.action, KeyAction::Ignore);
    EXPECT_TRUE(translation.text.empty());
}

// Инъектированные Backspace и VK_PACKET — исправления свитчера; прочая синтетика и физический Backspace игнорируются.
TEST(KeyConverterTests, Should_ClassifyLayoutSwitcherCorrections_When_Injected)
{
    const KeyConverter converter;

    WriterEvent injectedBackspace = makeKeyEvent(VK_BACK);
    injectedBackspace.flags = LLKHF_INJECTED;
    EXPECT_EQ(classifyKey(injectedBackspace), KeyClass::Backspace);
    EXPECT_EQ(converter.translate(injectedBackspace).action, KeyAction::Backspace);

    EXPECT_EQ(classifyKey(makeKeyEvent(VK_BACK)), KeyClass::Ignore);

    WriterEvent injectedPacket = makeKeyEvent(VK_PACKET);
    injectedPacket.flags = LLKHF_INJECTED;
    injectedPacket.scanCode = L'П';
    EXPECT_EQ(classifyKey(injectedPacket), KeyClass::Printable);
    const KeyTranslation packetTranslation = converter.translate(injectedPacket);
    EXPECT_EQ(packetTranslation.action, KeyAction::Text);
    EXPECT_EQ(packetTranslation.text, L"П");

    WriterEvent injectedLetter = makeKeyEvent('A');
    injectedLetter.flags = LLKHF_INJECTED;
    EXPECT_EQ(classifyKey(injectedLetter), KeyClass::Ignore);
}

// Печатаемая клавиша на текущей раскладке преобразуется ToUnicodeEx в непустой печатаемый текст.
TEST(KeyConverterTests, Should_TranslatePrintableKey_WhenCurrentLayoutUsed)
{
    const KeyConverter converter;
    WriterEvent event = makeKeyEvent('A');
    event.scanCode = MapVirtualKeyW('A', MAPVK_VK_TO_VSC);
    event.hkl = reinterpret_cast<std::uintptr_t>(GetKeyboardLayout(0));

    const KeyTranslation translation = converter.translate(event);

    EXPECT_EQ(translation.action, KeyAction::Text);
    EXPECT_FALSE(translation.text.empty());
    EXPECT_TRUE(hasOnlyPrintableChars(translation.text));
}

// Пробел на текущей раскладке преобразуется в обычный пробельный символ.
TEST(KeyConverterTests, Should_TranslateSpace_WhenCurrentLayoutUsed)
{
    const KeyConverter converter;
    WriterEvent event = makeKeyEvent(VK_SPACE);
    event.scanCode = MapVirtualKeyW(VK_SPACE, MAPVK_VK_TO_VSC);
    event.hkl = reinterpret_cast<std::uintptr_t>(GetKeyboardLayout(0));

    const KeyTranslation translation = converter.translate(event);

    EXPECT_EQ(translation.action, KeyAction::Text);
    EXPECT_EQ(translation.text, L" ");
}
}
}
