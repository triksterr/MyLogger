# T-003-log-path — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (36/36, Debug и Release)
[x] Критерии готовности выполнены
[x] Коммит: `bbcc320` (основной коммит задачи; лог — `6eb6b3c`)
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-20)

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

2026-12-20 16:40, сессия 2
Сделано: ревью Alex пройдено; задача принята `[x]` и перенесена в архив (`tasks/old/`).
Файлы:
изменены: `tasks/!TODO.md`
перемещены: `tasks/T-003-log-path.md` → `tasks/old/T-003-log-path.md`, `tasks/T-003-log-path-log.md` → `tasks/old/T-003-log-path-log.md`
Решения: архив без ссылок; активная задача — `T-004-log-file`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-004-log-file`.
