// @file StartupDialog.cpp
// Реализация стартового TaskDialog с fallback на MessageBox.

#include "StartupDialog.h"

#include <string>

#include <windows.h>
#include <commctrl.h>

namespace mylogger
{
namespace
{
/// @brief Показывает fallback MessageBox, если TaskDialog недоступен.
/// @param owner Окно-владелец (может быть nullptr).
/// @param logPath Путь к файлу лога.
/// @param version Версия приложения для заголовка.
/// @return Proceed при OK, Exit при отмене/закрытии, Failed при ошибке MessageBox.
StartupDialogResult showFallbackDialog(HWND owner, const std::wstring& logPath, const std::wstring& version)
{
    const std::wstring title = L"MyLogger " + version;
    const std::wstring message =
        L"Keyboard and clipboard logging will start.\n"
        L"All typed text and clipboard text will be saved to the log file:\n"
        L"Начнётся запись вводимого текста и текста буфера обмена в файл лога:\n\n"
        + logPath
        + L"\n\nOK - continue logging.\nCancel - exit without logging.\n"
        L"OK - продолжить запись.\nCancel - выйти без записи.";

    const int result = MessageBoxW(
        owner,
        message.c_str(),
        title.c_str(),
        MB_OKCANCEL | MB_ICONINFORMATION | MB_SETFOREGROUND);
    if (result == IDOK)
    {
        return StartupDialogResult::Proceed;
    }
    if (result == IDCANCEL)
    {
        return StartupDialogResult::Exit;
    }
    return StartupDialogResult::Failed;
}
}

StartupDialogResult showStartupDialog(
    HINSTANCE instance,
    HWND owner,
    const std::wstring& logPath,
    const std::wstring& version)
{
    const std::wstring title = L"MyLogger " + version;
    const std::wstring mainInstruction =
        L"Keyboard and clipboard logging will start.\n"
        L"Начнётся запись вводимого текста и текста буфера обмена.";
    const std::wstring content =
        L"All typed text and clipboard content will be saved to the log file:\n"
        L"Весь вводимый текст и содержимое буфера обмена будут сохранены в файл лога:\n"
        + logPath
        + L"\n\nPress OK to continue or Exit to quit without logging.\n"
        L"Нажмите OK для продолжения или Exit для выхода без записи.";

    const TASKDIALOG_BUTTON buttons[] = {
        { IDOK, L"OK" },
        { IDCANCEL, L"Exit" }
    };

    TASKDIALOGCONFIG config{};
    config.cbSize = sizeof(config);
    config.hInstance = instance;
    config.hwndParent = owner;
    config.dwFlags = TDF_ALLOW_DIALOG_CANCELLATION | TDF_POSITION_RELATIVE_TO_WINDOW;
    config.pszWindowTitle = title.c_str();
    config.pszMainIcon = TD_INFORMATION_ICON;
    config.pszMainInstruction = mainInstruction.c_str();
    config.pszContent = content.c_str();
    config.cButtons = static_cast<UINT>(sizeof(buttons) / sizeof(buttons[0]));
    config.pButtons = buttons;
    config.nDefaultButton = IDOK;

    int pressedButton = 0;
    const HRESULT hr = TaskDialogIndirect(&config, &pressedButton, nullptr, nullptr);
    if (FAILED(hr))
    {
        // TaskDialog недоступен (например, comctl32 не v6) — fallback на MessageBox.
        return showFallbackDialog(owner, logPath, version);
    }

    if (pressedButton == IDOK)
    {
        return StartupDialogResult::Proceed;
    }

    // IDCANCEL, IDCLOSE и закрытие окна/Esc трактуются как Exit.
    return StartupDialogResult::Exit;
}
}
