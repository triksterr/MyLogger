# T-015-password-protection — Лог выполнения

## Состояние
реализация завершена, сборка и тесты зелёные; ручная проверка защиты секретов и ключа `-no-secret` ожидает Alex

## Контроль
[x] Тесты пройдены (124/124, Debug и Release)
[x] Критерии готовности выполнены (код/тесты; ручные сценарии — за Alex)
[x] Коммит: `565c3b1`
[x] `doc/file_structure.md` обновлён
Проверил: -

## Примечания
- `PasswordGuard` (`src/PasswordGuard.h/.cpp`):
  - `isPasswordStyle(style)` — проверка бита `ES_PASSWORD` (чистая функция, покрыта тестом);
  - `isPasswordFieldFocused()` — `GetForegroundWindow` → поток → `GetGUIThreadInfo(hwndFocus)` → `GetWindowLongPtrW(GWL_STYLE)` → `ES_PASSWORD`;
  - `isSecretProtectionDisabled(argc, argv)` — поиск ключа `-no-secret` (без учёта регистра), чистая функция, покрыта тестом;
  - `PasswordGuard` — флаг включённой защиты на запуск, `shouldBlockInput()` = включена && фокус в поле пароля.
- `KeyboardHook`: принимает `const PasswordGuard*`; при `shouldBlockInput()` не формирует событие и вызывает `LogWriter::flushActiveBlock()` (активный текстовый блок закрывается, ввод в пароль не логируется; относится и к инъектированным исправлениям свитчера).
- `MouseHook`: принимает `const PasswordGuard*`; клик кнопкой мыши при фокусе в поле пароля не добавляет разделитель и закрывает активный блок (`flushActiveBlock()`).
- `ClipboardMonitor`: конструктор принимает `secretProtectionEnabled` (по умолчанию true); при открытом буфере проверяет `ExcludeClipboardContentFromMonitorProcessing` (наличие → исключить) и `CanIncludeInClipboardHistory` (DWORD, значение 0 → исключить; чистая функция `isClipboardExcludedByHistoryFlag`). При отключённой защите проверки пропускаются.
- `mylogger.cpp`: `CommandLineToArgvW(GetCommandLineW())` → `isSecretProtectionDisabled` → `runApplication(instance, showCommand, secretProtectionEnabled)`; `App.h`/`App.cpp`: `Application` владеет `PasswordGuard`, передаёт его в хуки и флаг в `ClipboardMonitor`.
- Версия **1.2.0**: `CMakeLists.txt`, `resources/app.rc`, `resources/app.manifest`, README, `doc/Requirements.md`; `VersionInfo` exe → `ProductVersion=1.2.0`, `FileVersion=1.2.0`.
- `README.md` обновлён: защита секретов, ключ `-no-secret`, ограничения best-effort, приватность; `doc/Requirements.md` §6 дополнен правилом `-no-secret`, версии/примеры — 1.2.0.
- Тесты: добавлены `tests/PasswordGuard_test.cpp` (3 теста: стиль ES_PASSWORD, разбор `-no-secret`, отключённая защита) и `ClipboardMonitorTests.Should_ExcludeClipboard_When_HistoryFlagValueZero`; итого 124/124 Debug/Release.

## Журнал
2026-12-26 09:22, сессия 1
Сделано: реализованы `PasswordGuard`, проверка ES_PASSWORD в хуках клавиатуры/мыши, фильтры форматов исключения буфера, ключ `-no-secret`, обновлены README/Requirements, версия поднята до 1.2.0; добавлены тесты; обновлены структура и брифы.
Команды:
`scripts/configure.bat Debug` → `EXIT=0`
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (124/124 тестов)
`scripts/configure.bat Release` → `EXIT=0`
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (124/124 тестов)
`utils/briefmaker/!briefs.bat` → обработано 36, ошибок 0
Файлы:
созданы: `src/PasswordGuard.h`, `src/PasswordGuard.cpp`, `tests/PasswordGuard_test.cpp`
изменены: `src/App.h`, `src/App.cpp`, `src/mylogger.cpp`, `src/KeyboardHook.h`, `src/KeyboardHook.cpp`, `src/MouseHook.h`, `src/MouseHook.cpp`, `src/ClipboardMonitor.h`, `src/ClipboardMonitor.cpp`, `tests/ClipboardMonitor_test.cpp`, `CMakeLists.txt`, `resources/app.rc`, `resources/app.manifest`, `README.md`, `doc/Requirements.md`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/T-015-password-protection.md`, `tasks/T-015-password-protection-log.md`
Решения: ключ `-no-secret` (без учёта регистра) отключает всю защиту секретов на текущий запуск; проверка парольного поля в хуках до постановки в очередь; форматы буфера проверяются при открытом буфере.
Отступления от ТЗ: нет (ТЗ §6 дополнено по решению Alex).
Открытые вопросы: ручная проверка Alex (поле пароля, форматы буфера, `-no-secret`).
Предложение следующего шага: ручная проверка/приёмка T-015; затем T-028 (README GitHub + English).
