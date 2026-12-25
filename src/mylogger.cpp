// @file mylogger.cpp
// Точка входа GUI-приложения MyLogger.

#include <windows.h>

#include "App.h"

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int showCommand)
{
    return mylogger::runApplication(instance, showCommand);
}
