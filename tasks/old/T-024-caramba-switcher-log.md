# T-024-caramba-switcher — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (113/113, Debug и Release)
[x] Критерии готовности выполнены
[x] Коммит: `74d41d1`
[x] `doc/file_structure.md` обновлён (не требовался: новые файлы не добавлялись)
Проверил: Alex (2026-12-25)

## Примечания
- Диагностика реального Caramba Switcher (2026-12-25, временный LL-хук, проект не менялся):
  - EN→RU: физические `G`, `H`, `B` (`HKL=0x04090409`) → инъектированные `Backspace` ×3 (`vk=0x08`, `flags=0x10` = `LLKHF_INJECTED`) → инъектированные `LShift`/`LCtrl` (`flags=0x10`, служебные) → инъектированные `VK_PACKET` (`vk=0xE7`, `flags=0x10`, `scanCode` = UTF-16 код символа: `0x041F`, `0x0440`, `0x0438` = `П`, `р`, `и`) → `HKL` foreground меняется на `0x04190419` → физические `D`, `T`, `N` с новым `HKL` → `д`, `е`, `т`; итог `Привет`.
  - RU→EN: физические `H`, `E`, `L`, `L` (`HKL=0x04190419`) → инъектированные `Backspace` ×4 → инъектированные модификаторы → инъектированные `VK_PACKET` (`0x68`, `0x65`, `0x6C`, `0x6C` = `h`, `e`, `l`, `l`) → `HKL` меняется на `0x04090409` → физическая `O` → `o`; итог `hello`.
- Реализация:
  - `BlockBuffer::removeLastChar()` — удаляет последний UTF-16 символ (суррогатная пара удаляется целиком).
  - `WriterCore::onBackspace(monotonicMs)` — удаляет последний символ активного текстового блока и обновляет таймер; без активного блока/пустого буфера игнорируется.
  - `KeyAction::Backspace`; `LogWriter::processEvent` передаёт `WriterCore::onBackspace`.
  - `KeyConverter`: инъектированные события (`event.flags & LLKHF_INJECTED`): `VK_BACK` → `Backspace`, `VK_PACKET` → `Text` из младших 16 бит `scanCode` (печатаемые символы, включая суррогатные code units), прочие инъектированные события игнорируются. Физические `Backspace`/`Del` и физический `VK_PACKET` по-прежнему игнорируются.
  - `KeyboardHook`: в очередь пропускаются только инъектированные keydown `VK_BACK`/`VK_PACKET`; `KeyboardStateTracker` инъектированные события не изменяют; остальная синтетика отбрасывается как раньше.
  - `doc/Requirements.md` §4: зафиксировано исключение для layout switcher (инъектированные Backspace и Unicode `VK_PACKET` — best-effort), физические Backspace/Del и прочая синтетика игнорируются.
- Добавлены 5 unit-тестов: `BlockBufferTests` (removeLastChar и суррогатная пара), `WriterCoreTests` (onBackspace), `KeyConverterTests` (классификация/трансляция инъектированных Backspace и VK_PACKET), `LogWriterTests` (реконструкция `Привет` после Backspace×3 и нового текста).
- Ограничения: обрабатываются любые инъектированные `Backspace`/`VK_PACKET` (не только Caramba) — best-effort; физические Backspace/Del без изменений; `Open file`/остальное не затрагивалось.
- Требуется ручная проверка Alex: с включённым автопереключением Caramba набрать `Ghbdtn` (EN) → на экране/в логе `Привет`; `руддщ` (RU) → `hello`; выключить Caramba — физический Backspace по-прежнему не меняет лог; повтор из прошлого теста `Hello` без Caramba должен логироваться как раньше.

## Журнал
2026-12-25 13:47, сессия 1
Сделано: проведена диагностика событий Caramba Switcher; реализован учёт инъектированных Backspace и Unicode VK_PACKET; добавлен `WriterCore::onBackspace`, `BlockBuffer::removeLastChar`, `KeyAction::Backspace`; обновлён `doc/Requirements.md` §4; добавлены 5 unit-тестов; перегенерированы брифы.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (113/113 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (113/113 тестов)
`utils/briefmaker/!briefs.bat` → обработано 32, ошибок 0
Файлы:
изменены: `src/BlockBuffer.h`, `src/BlockBuffer.cpp`, `src/WriterCore.h`, `src/WriterCore.cpp`, `src/KeyConverter.h`, `src/KeyConverter.cpp`, `src/KeyboardHook.cpp`, `src/LogWriter.h`, `src/LogWriter.cpp`, `tests/BlockBuffer_test.cpp`, `tests/WriterCore_test.cpp`, `tests/KeyConverter_test.cpp`, `tests/LogWriter_test.cpp`, `doc/Requirements.md`, `tasks/T-024-caramba-switcher.md`, `tasks/T-024-caramba-switcher-log.md`
Решения: учитывать только инъектированные `Backspace` и `VK_PACKET`; физические Backspace/Del и остальная синтетика игнорируются; суррогатные пары удаляются целиком.
Отступления от ТЗ: нет (ТЗ §4 обновлено по согласованию с Alex).
Открытые вопросы: ручная проверка с Caramba Switcher.
Предложение следующего шага: после проверки Alex обновить статус T-024 (ожидает ревью/принята).

2026-12-25 13:53, сессия 2
Сделано: Alex выполнил ручную проверку с включённым Caramba Switcher — ручной сценарий пройден: при вводе `Ghbdtn` в английской раскладке Caramba исправила на `Привет`, при вводе `руддщ` в русской — на `hello`; в файле лога остался итоговый текст (`Привет` и `Hello` с учётом нажатого Enter), исходные неверно набранные символы удалены инъектированными Backspace и заменены инъектированными Unicode-символами. Физический Backspace/Del по-прежнему игнорируется.
Файлы:
изменены: `tasks/T-024-caramba-switcher.md`, `tasks/T-024-caramba-switcher-log.md`
Решения: учёт исправлений Caramba подтверждён на реальном сценарии.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: принять T-024 и перейти к следующей задаче по реестру (`T-015-password-protection`).

2026-12-25 13:55, сессия 3
Сделано: задача принята `[x]` и перенесена в архив (`tasks/old/`); активной назначена `T-015-password-protection` (P2, следующая по реестру).
Файлы:
изменены: `tasks/!TODO.md`, `tasks/T-024-caramba-switcher.md`, `tasks/T-024-caramba-switcher-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`
перемещены: `tasks/T-024-caramba-switcher.md` → `tasks/old/T-024-caramba-switcher.md`, `tasks/T-024-caramba-switcher-log.md` → `tasks/old/T-024-caramba-switcher-log.md`
Решения: архив без ссылок; активная задача — `T-015-password-protection`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-015-password-protection`.
