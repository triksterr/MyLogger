# T-025-manual-test-fixes — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (117/117, Debug и Release)
[x] Критерии готовности выполнены (код/тесты/ручная проверка)
[x] Коммит: `e7519ef`
[x] `doc/file_structure.md` обновлён
Проверил: -

## Примечания
- `KeyConverter::classifyKey`: `Shift+Enter` теперь `Enter`; `Shift+Tab`, `Ctrl+Alt+Enter`, `Shift+Ctrl/Alt+Enter`, `Win+Enter` и прочие служебные комбинации — `Ignore`; добавлены тесты.
- `WriterCore`:
  - Enter и разделитель используют общий `appendLineBreak()`: не открывают блок и игнорируются при неактивном или пустом блоке; если последний символ блока уже `\n`, повторный перевод строки не добавляется (схлопывание подряд идущих Enter/разделителей); первый учтённый перевод строки обновляет таймер.
  - `flushActiveBlock()` обрезает ведущие и концевые `\n`; блок из одних переводов строк не пишется.
  - Удалён флаг `m_lastEventWasSeparator` (заменён проверкой последнего символа буфера).
  - Обновлены/добавлены тесты `WriterCoreTests`: схлопывание, Enter без текста, обрезка краёв, блок только из `\n` не пишется.
- «Залипание» Shift/CapsLock: анализ кода показал, что `KeyboardHook` брал модификаторы/тоглы только из `KeyboardStateTracker`; при потерянном/перехваченном другим хуком keyup состояние Shift/Ctrl/Alt/Win оставалось нажатым. Исправление: добавлена `getSystemModifiers()` на основе `GetAsyncKeyState` (бит 0x8000 — текущее нажатие); `KeyboardHook::handleKeyEvent` и `MouseHook::handleMouseEvent` берут модификаторы из ОС на каждом событии. Тоглы (`CapsLock`/`NumLock`/`ScrollLock`) остаются на `KeyboardStateTracker` (переключается по физическим нажатиям, начальное состояние — `GetKeyState`), т.к. младший бит `GetAsyncKeyState` — «нажата с прошлого вызова», а не состояние переключателя (ошибочный вариант был отловлен ручным тестом с CapsLock ON: `TERP` → `Terp`). `MouseHook::start` сохраняет прежнюю сигнатуру.
- `doc/Requirements.md` §4 обновлён: `Shift+Enter` = `Enter`; правило переводов строк (без пустых блоков, схлопывание, обрезка ведущих/концевых `\n`).
- Проверка всех служебных комбинаций: расширены unit-тесты (`KeyConverterTests.Should_TreatShiftEnterAsEnter_WhenShiftHeld`, дополнен `Should_IgnoreShortcutCombinations_WhenModifiersUsed`); ручная проверка раздела 4 — в общем чек-листе.
- AltGr: раскладки с AltGr в системе нет — ручной пункт 1.7 не применим.
- Контроль внешнего изменения/удаления файла лога вынесен в `T-026-log-file-control` (P3, очередь).

## Журнал
2026-12-25 14:55, сессия 1
Сделано: исправлены Shift+Enter, обработка переводов строк/пустых блоков, синхронизация модификаторов и тоглов с ОС; обновлён `doc/Requirements.md` §4; добавлены/обновлены unit-тесты; созданы задачи T-025/T-026.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (116/116 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (116/116 тестов)
`utils/briefmaker/!briefs.bat` → обработано 32, ошибок 0
Файлы:
изменены: `src/KeyConverter.cpp`, `src/KeyboardHook.h`, `src/KeyboardHook.cpp`, `src/MouseHook.h`, `src/MouseHook.cpp`, `src/WriterCore.h`, `src/WriterCore.cpp`, `tests/KeyConverter_test.cpp`, `tests/WriterCore_test.cpp`, `doc/Requirements.md`, `tasks/!TODO.md`, `tasks/T-025-manual-test-fixes.md`, `tasks/T-025-manual-test-fixes-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`
созданы: `tasks/T-025-manual-test-fixes.md`, `tasks/T-025-manual-test-fixes-log.md`, `tasks/T-026-log-file-control.md`, `tasks/T-026-log-file-control-log.md`
Решения: переводы строк схлопываются и обрезаются по краям; Shift+Enter = Enter; модификаторы/тоглы читаются из ОС через `GetAsyncKeyState`; внешний контроль файла лога — отдельная задача T-026.
Отступления от ТЗ: нет (ТЗ §4 обновлено по согласованию с Alex).
Открытые вопросы: ручная перепроверка Alex (раздел 1, служебные комбинации, CapsLock/Shift в разных приложениях).
Предложение следующего шага: перепроверить ручные тесты раздела 1 и продолжить чек-лист.

2026-12-25 15:10, сессия 2
Сделано: по замечанию ручного теста (CapsLock ON, ввод `TERP` в npp → в логе `Terp`, далее lowercase) исправлено чтение тоглов: убран ошибочный `getSystemToggles()` на `GetAsyncKeyState & 0x0001`; тоглы снова ведутся `KeyboardStateTracker` (начальное состояние — `GetKeyState`, переключение по физическим CapsLock/NumLock/ScrollLock), модификаторы — через `getSystemModifiers()` (`GetAsyncKeyState & 0x8000`). `MouseHook` снова использует `m_state` для тоглов и ОС для модификаторов.
Команды:
`scripts/build.bat Debug` → `EXIT=0`
`scripts/test.bat Debug` → `EXIT=0` (116/116 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (116/116 тестов)
Файлы:
изменены: `src/KeyboardHook.h`, `src/KeyboardHook.cpp`, `src/MouseHook.h`, `src/MouseHook.cpp`, `tasks/T-025-manual-test-fixes-log.md`
Решения: модификаторы синхронизируются с ОС через `GetAsyncKeyState` (high bit), тоглы — через трекер/`GetKeyState`.
Отступления от ТЗ: нет.
Открытые вопросы: ручная перепроверка CapsLock (ON при старте и переключение во время работы) и Shift в разных приложениях.
Предложение следующего шага: перепроверить раздел 1.

2026-12-25 15:25, сессия 3
Сделано: Alex подтвердил, что Shift, CapsLock и Enter работают нормально. По новому замечанию (пустой файл с BOM не получал шапку) исправлен `LogFile::open`: файл, содержащий только UTF-8 BOM, считается пустым — шапка дописывается после BOM без дублирования BOM; обновлены `doc/Requirements.md` §3 и добавлен тест `LogFileTests.Should_WriteHeaderAfterBom_When_ExistingFileContainsOnlyBom`.
Команды:
`scripts/build.bat Debug` → `EXIT=0`
`scripts/test.bat Debug` → `EXIT=0` (117/117 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (117/117 тестов)
Файлы:
изменены: `src/LogFile.cpp`, `tests/LogFile_test.cpp`, `doc/Requirements.md`, `tasks/T-025-manual-test-fixes.md`, `tasks/T-025-manual-test-fixes-log.md`
Решения: файл только с BOM трактуется как пустой (нужна шапка, BOM не дублируется).
Отступления от ТЗ: нет (ТЗ §3 уточнено по согласованию с Alex).
Открытые вопросы: ручная проверка файла только с BOM.
Предложение следующего шага: перепроверить BOM-файл и продолжить ручной чек-лист (разделы 2+).

2026-12-26 04:20, сессия 4
Сделано: по предупреждению MSVC C6262 (`runApplication`: ~297 КБ стека) `Application` переведён на размещение в куче (`std::make_unique<Application>(instance)`, добавлен `#include <memory>`): `Application` содержит `LogWriter` с `SpscQueue<WriterEvent, 4096>` (~295 КБ). В коммит включено разрешённое Alex косметическое изменение `src/App.cpp` (убраны фигурные скобки у `if (errorCode != 0)`). Версия остаётся `1.0.0` (правило версионирования применяется со следующего изменения после T-025).
Команды:
`scripts/build.bat Debug` → `EXIT=0`
`scripts/test.bat Debug` → `EXIT=0` (117/117 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (117/117 тестов)
Файлы:
изменены: `src/App.cpp`, `tasks/T-025-manual-test-fixes-log.md`
Решения: `Application` создаётся в куче, стек `runApplication` освобождён от ~295 КБ.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: перепроверить BOM-файл и продолжить ручной чек-лист (разделы 2+).

2026-12-26 07:23, сессия 5
Сделано: Alex выполнил ручной чек-лист (разделы 1–11) после исправлений T-025:
- раздел 1 (базовый ввод): сначала выявлены замечания (Shift+Enter, пустые блоки/переводы строк, Shift/CapsLock, шапка в BOM-файле), после исправлений повторно проверен и подтверждён;
- раздел 2 (таймер/метка времени) — пройден;
- раздел 3 (разделители) — пройден (после уточнения тайминга теста 3.6);
- раздел 4 (служебные комбинации) — пройден;
- раздел 5 (буфер обмена, 5.1–5.12) — пройден;
- раздел 6 (чекбокс Keyboard, 6.1–6.5) — пройден;
- раздел 7 (формат файла/append, 7.1–7.6) — пройден;
- раздел 8 (завершение/трей): 8.1–8.4, 8.6 пройдены; 8.5 (завершение сеанса Windows) не проверялся вручную;
- раздел 9: 9.1 (фатальная ошибка открытия лога read-only) пройден; 9.2–9.4 не воспроизводятся без инъекции сбоя — проверены по коду;
- раздел 10 (Caramba Switcher, 10.1–10.5) — пройден;
- раздел 11: 11.2 (визуальная проверка трея/меню) пройден; 11.1 (перезапуск explorer.exe / TaskbarCreated) отложен по решению Alex;
- AltGr (1.7) — раскладки с AltGr в системе нет, пункт не применим.
Файлы:
изменены: `tasks/T-025-manual-test-fixes.md`, `tasks/T-025-manual-test-fixes-log.md`
Решения: ручной чек-лист закрыт с учётом отложенных/неприменимых пунктов; нужна приёмка T-025.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: принять T-025 и перейти к `T-015-password-protection` (с инкрементом версии по новому правилу).

2026-12-26 07:30, сессия 6
Сделано: задача принята `[x]` и перенесена в архив (`tasks/old/`). T-015-password-protection пока не начинается (остаётся в очереди `[ ]`; для новых возможностей версия будет 1.1.0). По решению Alex следующий этап — подготовка проекта к выкладке на GitHub (выкладывает Alex сам).
Файлы:
изменены: `tasks/!TODO.md`, `tasks/T-025-manual-test-fixes.md`, `tasks/T-025-manual-test-fixes-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`
перемещены: `tasks/T-025-manual-test-fixes.md` → `tasks/old/T-025-manual-test-fixes.md`, `tasks/T-025-manual-test-fixes-log.md` → `tasks/old/T-025-manual-test-fixes-log.md`
Решения: T-025 закрыта; активная задача — `-`; T-015 в очереди; готовим GitHub.
Отступления от ТЗ: нет.
Открытые вопросы: объём и состав подготовки к GitHub (уточняется).
Предложение следующего шага: согласовать план подготовки к GitHub.
