# T-003-log-path — Лог выполнения

## Состояние
реализация завершена, сборка и тесты зелёные; ожидает проверки Alex

## Контроль
[x] Тесты пройдены (36/36, Debug и Release)
[x] Критерии готовности выполнены (кроме проверки Alex)
[x] Коммит: `bbcc320`
[x] `doc/file_structure.md` обновлён
Проверил: -

## Примечания
- `sanitizeUserName()`: запрещённые символы (`\ / : * ? " < > |`) и управляющие символы заменяются на `_`; пробелы и точки по краям удаляются; пустой результат заменяется на `user`.
- `makeLogFileName()` формирует `<санитизированное_имя>_keylog.txt`.
- `buildLogPath(documentsPath, userName)` — чистая функция: пустой путь к «Документам» даёт статус `DocumentsUnavailable`; добавляет разделитель `\` при необходимости.
- `getLogFilePath()`: папка «Документы» через `SHGetKnownFolderPath(FOLDERID_Documents)`, имя пользователя через `GetUserNameW`; при ошибках возвращает `DocumentsUnavailable`/`UserNameUnavailable`.
- В `CMakeLists.txt` для `MyLoggerCore` подключены библиотеки `shell32`, `ole32`, `advapi32`.
- Каждый тестовый кейс прокомментирован (правило `doc/Coding_rules.md` §8).

## Журнал
2026-12-20 16:28, сессия 1
Сделано: реализованы `LogPath` и unit-тесты (10 кейсов `LogPathTests`), подключены в CMake; обновлены `doc/file_structure.md` и брифы.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (36/36 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (36/36 тестов)
Файлы:
созданы: `src/LogPath.h`, `src/LogPath.cpp`, `tests/LogPath_test.cpp`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/!TODO.md`, `tasks/T-003-log-path-log.md`
Решения: запрещённые/управляющие символы → `_`; fallback имени пользователя — `user`; ошибки возвращаются через `LogPathStatus` (`DocumentsUnavailable`, `UserNameUnavailable`).
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-004-log-file`.
