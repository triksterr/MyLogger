# T-004-log-file — Лог выполнения

## Состояние
реализация завершена, сборка и тесты зелёные; ожидает проверки Alex

## Контроль
[x] Тесты пройдены (45/45, Debug и Release)
[x] Критерии готовности выполнены (кроме проверки Alex)
[x] Коммит: `a948b72`
[x] `doc/file_structure.md` обновлён
Проверил: -

## Примечания
- `LogFile::open(path, version, createdAt)` открывает файл в режиме `append` (бинарный); для нового или пустого файла пишет UTF-8 BOM и шапку `MyLogger <version>` + `File created: DD.MM.YYYY HH:MM:SS`.
- Для существующего непустого файла BOM и шапка не пишутся; перед первым новым блоком при необходимости добавляется разделитель (CRLF/два CRLF), чтобы блоки разделялись пустой строкой.
- `LogFile::openDefault(version, createdAt)` использует `getLogFilePath()` (T-003); при недоступности пути возвращает `PathUnavailable`.
- `LogFile::writeBlock()` игнорирует пустой текст, пишет блок через `formatBlock()` и сбрасывает данные на диск (`flush`); при ошибках возвращает `WriteFailed`.
- Статусы: `Success`, `AlreadyOpen`, `NotOpen`, `PathUnavailable`, `OpenFailed`, `WriteFailed`; `close()` идемпотентен, деструктор закрывает файл.
- Тесты используют временные файлы и проверяют байты файла; каждый кейс прокомментирован.

## Журнал
2026-12-20 16:41, сессия 1
Сделано: реализован `LogFile`, добавлены 9 GoogleTest-кейсов `LogFileTests`, подключено в CMake; обновлены `doc/file_structure.md` и брифы.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (45/45 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (45/45 тестов)
Файлы:
созданы: `src/LogFile.h`, `src/LogFile.cpp`, `tests/LogFile_test.cpp`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/!TODO.md`, `tasks/T-004-log-file-log.md`
Решения: BOM/шапка только для нового/пустого файла; разделитель перед первым блоком существующего файла при необходимости; `writeBlock` сбрасывает блок на диск; пустой блок не пишется.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-005-event-queue`.
