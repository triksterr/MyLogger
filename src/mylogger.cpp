// @file mylogger.cpp
// Точка входа GUI-приложения MyLogger.

#include <windows.h>
#include <shellapi.h>

#include "App.h"
#include "PasswordGuard.h"

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand)
{
    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    bool secretProtectionEnabled = true;
    if (argv != nullptr)
    {
        secretProtectionEnabled = !mylogger::isSecretProtectionDisabled(argc, argv);
        LocalFree(argv);
    }

    return mylogger::runApplication(instance, showCommand, secretProtectionEnabled);
}
