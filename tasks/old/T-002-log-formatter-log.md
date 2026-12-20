# T-002-log-formatter — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (26/26, Debug и Release; подтверждено в Visual Studio)
[x] Критерии готовности выполнены
[x] Коммит: `a65e32a` (основной коммит задачи; лог — `a21a0c0`)
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-20)

## Примечания
- `LocalTime` — структура локальных даты/времени; `getCurrentLocalTime()` изолирует системные часы, чистые функции форматирования принимают `LocalTime` (подмена времени в тестах).
- `formatTimestamp()` форматирует время как `DD.MM.YYYY HH:MM:SS`.
- `formatHeader(version, createdAt)` возвращает шапку `MyLogger <version>` + `File created: <timestamp>` с CRLF и пустой строкой в конце.
- `formatBlock(timestamp, textUtf8)` возвращает метку времени строкой, текст (переводы строк нормализуются в CRLF) и пустую строку-разделитель; для пустого текста возвращает пустую строку.
- `normalizeLineEndingsToCrlf()` заменяет LF/CRLF/CR на CRLF; `kUtf8Bom` (`EF BB BF`) и `kCrlf` (`\r\n`) — константы.
- `toUtf8(std::wstring_view)` реализован через `WideCharToMultiByte(CP_UTF8)`.
- Каждый тестовый кейс прокомментирован (правило `doc/Coding_rules.md` §8).

## Журнал
2026-12-20 16:03, сессия 1
Сделано: реализованы `LogFormatter` и `Utf8`, добавлены 17 GoogleTest-кейсов (11 LogFormatterTests + 6 Utf8Tests; всего 26 тестов), подключены в CMake; обновлены `doc/file_structure.md` и брифы.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (26/26 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (26/26 тестов)
Файлы:
созданы: `src/LogFormatter.h`, `src/LogFormatter.cpp`, `src/Utf8.h`, `src/Utf8.cpp`, `tests/LogFormatter_test.cpp`, `tests/Utf8_test.cpp`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/!TODO.md`, `tasks/T-002-log-formatter-log.md`
Решения: формат даты `DD.MM.YYYY HH:MM:SS`; шапка и блок завершаются пустой строкой (CRLF CRLF); пустой текст блока не форматируется; BOM — отдельная константа для файлового писателя.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-003-log-path`.

2026-12-20 16:30, сессия 2
Сделано: ревью Alex пройдено (все 26 тестов зелёные в Visual Studio); учтены правки Alex в `src/LogFormatter.cpp`, `src/Utf8.cpp` (убраны пустые строки между группами include); задача принята `[x]` и перенесена в архив (`tasks/old/`).
Файлы:
изменены: `tasks/!TODO.md`, `src/LogFormatter.cpp`, `src/Utf8.cpp`
перемещены: `tasks/T-002-log-formatter.md` → `tasks/old/T-002-log-formatter.md`, `tasks/T-002-log-formatter-log.md` → `tasks/old/T-002-log-formatter-log.md`
Решения: архив без ссылок; активная задача — `T-003-log-path`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-003-log-path`.
