# T-002-log-formatter — Лог выполнения

## Состояние
реализация завершена, сборка и тесты зелёные; ожидает проверки Alex

## Контроль
[x] Тесты пройдены (26/26, Debug и Release)
[x] Критерии готовности выполнены (кроме проверки Alex)
[x] Коммит: `a65e32a`
[x] `doc/file_structure.md` обновлён
Проверил: -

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
