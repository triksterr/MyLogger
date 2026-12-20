# T-001-block-buffer — Лог выполнения

## Состояние
готова; принята Alex

## Контроль
[x] Тесты пройдены (9/9, Debug и Release)
[x] Критерии готовности выполнены
[x] Коммит: `0697d65` (основной коммит задачи; лог — `3235f74`; реестр — `4448820`)
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-20)

## Примечания
- Публичный API `mylogger::BlockBuffer`: `append(wchar_t)`, `append(const std::wstring&)`, `appendNewLine()`, `appendTab()`, `clear()`, `isEmpty()`, `getText()`.
- Backspace/Del в API отсутствуют по требованиям (`doc/Requirements.md` §4): эти клавиши полностью игнорируются.
- В `CMakeLists.txt` добавлена статическая библиотека `MyLoggerCore` (подключается к `MyLogger` и `MyLoggerTests`).
- Каждый тестовый кейс в `tests/BlockBuffer_test.cpp` прокомментирован; правило добавлено в `doc/Coding_rules.md` §8.

## Журнал
2026-12-20 15:10, сессия 1
Сделано: реализован `BlockBuffer`, добавлены 8 GoogleTest-кейсов, цель `MyLoggerCore` подключена в CMake; исправлена кодировка логов задач (ранее русский текст был заменён на `?` из-за консольной кодировки); обновлён `doc/file_structure.md`.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (9/9 тестов, включая 8 BlockBufferTests)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (9/9 тестов)
Файлы:
созданы: `src/BlockBuffer.h`, `src/BlockBuffer.cpp`, `tests/BlockBuffer_test.cpp`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/T-001-block-buffer-log.md`, исправлены `tasks/T-002..T-022-*-log.md`
Решения: хранение текста блока в `std::wstring` (UTF-16), Enter → `\n`, Tab → `\t`; удаления через Backspace/Del нет.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: по команде Alex перейти к `T-002-log-formatter`.

2026-12-20 15:20, сессия 2
Сделано: прокомментированы все 8 тестовых кейсов `BlockBuffer_test.cpp`; в `doc/Coding_rules.md` §8 добавлено правило комментировать каждый тест; задача переведена в `[x]`; выполнен финальный коммит.
Команды:
`scripts/test.bat Debug` → `EXIT=0` (9/9 тестов)
Файлы:
изменены: `tests/BlockBuffer_test.cpp`, `doc/Coding_rules.md`, `tasks/!TODO.md`, `tasks/T-001-block-buffer-log.md`
Решения: комментарий к каждому тесту — что проверяется и какой ожидается результат.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: по команде Alex перейти к `T-002-log-formatter`.
