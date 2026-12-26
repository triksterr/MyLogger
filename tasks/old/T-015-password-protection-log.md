# T-015-password-protection — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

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

2026-12-26 09:40, сессия 2
Сделано: Alex выполнил ручную проверку T-015 с временными helper-скриптами (`C:\Temp\opencode\password_test.ps1` — окно с нативным `ES_PASSWORD`, `C:\Temp\opencode\clipboard_exclude_test.ps1` — форматы исключения буфера): всё отработало штатно. Проверено: ввод в поле пароля не логируется, активный блок закрывается при входе в поле, клик в поле пароля не добавляет разделитель, после выхода из поля новый текст идёт отдельным блоком; буфер с `ExcludeClipboardContentFromMonitorProcessing` или `CanIncludeInClipboardHistory = 0` не логируется, с `CanIncludeInClipboardHistory = 1` и обычный текст логируются; ключ `-no-secret` отключает всю защиту секретов на запуск; версия 1.2.0.
Файлы:
изменены: `tasks/T-015-password-protection.md`, `tasks/T-015-password-protection-log.md`
Решения: ручная проверка пройдена; нужна приёмка T-015.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: принять T-015 и перейти к T-028-readme-github.

2026-12-26 09:45, сессия 3
Сделано: задача принята `[x]` и перенесена в архив (`tasks/old/`); активной назначена `T-028-readme-github`.
Файлы: изменены `tasks/!TODO.md`; перемещены `tasks/T-015-password-protection.md` → `tasks/old/`, `tasks/T-015-password-protection-log.md` → `tasks/old/`.
Решения: архив без ссылок; активная задача — `T-028-readme-github`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить T-028-readme-github.
