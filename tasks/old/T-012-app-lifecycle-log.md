# T-012-app-lifecycle — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Приложение собирается как Windows GUI executable (`WIN32`).
[x] TaskDialog, single instance, политика ошибок и каркас завершения работают согласно §2.
[x] Ручные сценарии проверены и описаны в логе.
[x] `scripts/build.bat Debug` → `EXIT=0`.
[x] `scripts/build.bat Release` → `EXIT=0`.
[x] `scripts/test.bat Debug` → `EXIT=0` (107/107).
[x] `scripts/test.bat Release` → `EXIT=0` (107/107).
[x] Коммит: `7b9fa3a`
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-25)

## Примечания
- `SingleInstance`: локальный мьютекс `Local\MyLogger` (`makeMutexName` добавляет префикс `Local\`, явный `Local\`/`Global\` сохраняется); статусы `Acquired`/`AlreadyRunning`/`Failed` с кодом ошибки; вторая копия тихо завершается с кодом 0; ошибка создания мьютекса — фатальная ошибка.
- `StartupDialog`: `TaskDialogIndirect` (comctl32 v6, манифест из T-011) без звука, заголовок `MyLogger 1.0.0`, EN+RU текст с путём к файлу лога, кнопки `OK`/`Exit` (`IDOK`/`IDCANCEL`), `TDF_ALLOW_DIALOG_CANCELLATION` (Esc/закрытие → `Exit`), `nDefaultButton=IDOK`. Точные формулировки в документации не зафиксированы — выбраны понятные двуязычные тексты (зафиксировано как решение). При ошибке `TaskDialogIndirect` — fallback на `MessageBoxW` (`OK` → продолжить, `Cancel`/закрытие → выход); ошибка и MessageBox — `Failed`/фатальный выход.
- `App`: порядок запуска — single instance → получение пути лога (`getLogFilePath`, ошибка «Документы»/имя пользователя фатальна) → стартовый TaskDialog (`Exit` → код 0 без окна/хука/лога) → регистрация класса и создание скрытого top-level окна (`WS_OVERLAPPED`, не message-only — для будущего `TaskbarCreated`) → цикл сообщений.
- Обработка сообщений скрытого окна: `WM_CLOSE` → `DestroyWindow`; `WM_DESTROY` → `PostQuitMessage(0)`; `WM_QUERYENDSESSION` → `TRUE`; `WM_ENDSESSION` → `DestroyWindow`; `kMsgAppFatalError` (`WM_APP + 1`, для ошибок из фонового потока через `PostMessage`) → MessageBox в UI-потоке, код выхода 1; `GetMessage == -1` → фатальная ошибка и код 1; необработанное исключение в `runApplication` → MessageBox и код 1. Фатальные MessageBox: английский текст, `MB_OK | MB_ICONERROR`.
- `mylogger.cpp`: удалён временный консольный код (`HideConsole`, `std::cout`/`std::cerr`, глобальный `std::ofstream`, detach-поток, старый хук/опрос); оставлен `wWinMain` → `mylogger::runApplication`.
- Хуки, писатель, буфер и трей в этом каркасе не запускаются — их подключение в T-013/T-014; обработчик `kMsgAppFatalError` готов для колбэка ошибок писателя в T-014 (реальную передачу через `PostMessage` проверить при интеграции).
- `CMakeLists.txt`: цель `MyLogger` — `WIN32`; `App.cpp`/`StartupDialog.cpp` в `MyLogger`, `SingleInstance.cpp` в `MyLoggerCore`; линковка `comctl32`; `_WIN32_WINNT=0x0601`, `WINVER=0x0601` для `MyLogger`; добавлен `tests/SingleInstance_test.cpp` (4 теста).
- Проверки: `SingleInstanceTests` — захват/освобождение, `AlreadyRunning` для второго экземпляра, повторный захват после освобождения, формирование имени мьютекса. PE-подсистема Debug/Release `MyLogger.exe` — `2` (`WINDOWS_GUI`).
- Автоматическая GUI-проверка Release-exe (PowerShell + user32): TaskDialog с заголовком `MyLogger 1.0.0` найден, кнопки `OK` и `Exit` присутствуют; вторая копия при открытом диалоге завершилась с кодом 0 за <3 с; закрытие диалога (`WM_CLOSE`) → процесс завершился с кодом 0 (сценарий `Exit`); нажатие `OK` → появилось скрытое окно `MyLoggerHiddenWindow`, процесс продолжает работу; вторая копия в режиме скрытого окна завершилась с кодом 0; `WM_CLOSE` скрытому окну → процесс завершился с кодом 0.
- Фатальные сценарии (ошибка мьютекса/окна/`GetMessage == -1`/исключение, fallback TaskDialog) реализованы по коду; искусственно не воспроизводились (нет безопасного способа без инъекции сбоя) — проверить при ручном ревью при необходимости.
- Все новые сущности/поля/методы с Doxygen-комментариями.

## Журнал
2026-12-25 12:21, сессия 1
Сделано: реализованы `SingleInstance`, `StartupDialog`, `App` и `wWinMain`, удалён временный консольный код, цель переведена в `WIN32`; добавлены 4 GoogleTest-теста; обновлены `doc/file_structure.md` и брифы.
Команды:
`scripts/configure.bat Debug` → `EXIT=0`
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (107/107 тестов)
`scripts/configure.bat Release` → `EXIT=0`
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (107/107 тестов)
GUI-проверка Release-exe (PowerShell/user32) → все сценарии пройдены (см. Примечания)
Файлы:
созданы: `src/App.h`, `src/App.cpp`, `src/SingleInstance.h`, `src/SingleInstance.cpp`, `src/StartupDialog.h`, `src/StartupDialog.cpp`, `tests/SingleInstance_test.cpp`
изменены: `src/mylogger.cpp`, `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/T-012-app-lifecycle.md`, `tasks/T-012-app-lifecycle-log.md`
Решения: тексты TaskDialog на EN+RU; `Local\MyLogger`; скрытое окно `WS_OVERLAPPED` (top-level); `kMsgAppFatalError = WM_APP + 1` для ошибок фонового потока; фатальные MessageBox на английском.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-013-tray-icon`.

2026-12-25 12:36, сессия 2
Сделано: ревью Alex пройдено (включая проверку PVS-Studio); задача принята `[x]` и перенесена в архив (`tasks/old/`). По замечаниям PVS-Studio создана отдельная задача `T-023-pvs-fixes`.
Файлы:
изменены: `tasks/!TODO.md`, `tasks/T-012-app-lifecycle.md`, `tasks/T-012-app-lifecycle-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`
перемещены: `tasks/T-012-app-lifecycle.md` → `tasks/old/T-012-app-lifecycle.md`, `tasks/T-012-app-lifecycle-log.md` → `tasks/old/T-012-app-lifecycle-log.md`
созданы: `tasks/T-023-pvs-fixes.md`, `tasks/T-023-pvs-fixes-log.md`
Решения: замечания PVS по стороннему GoogleTest игнорируются; наши обрабатываются в `T-023-pvs-fixes`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-023-pvs-fixes`.
