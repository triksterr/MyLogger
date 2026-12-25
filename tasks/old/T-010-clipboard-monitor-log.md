# T-010-clipboard-monitor — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (103/103, Debug и Release)
[x] Критерии готовности выполнены
[x] Коммит: `dea91f5` (основной коммит задачи; лог — `5e9aba0`)
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-25)

## Примечания
- `normalizeClipboardLineEndings()` переводит LF/CRLF/CR в CRLF (UTF-16); используется для сравнения и передачи в писатель.
- `formatClipboardFileList()` формирует строки `[file] <полный путь>` через CRLF; `decodeClipboardAnsiText()` конвертирует `CF_TEXT` (CP_ACP) в Unicode.
- `ClipboardDeduplicator`: кольцевая история из последних 10 буферных блоков (в памяти), сравнение точное после нормализации CRLF; повтор из окна 10 пропускается, после вытеснения — снова логируется; сравнения с файлом/прошлыми сессиями нет.
- `ClipboardMonitor`:
  - `start(HWND)`/`stop()` — `AddClipboardFormatListener`/`RemoveClipboardFormatListener` на скрытом top-level окне;
  - `handleClipboardUpdate()` — RAII-открытие `OpenClipboard` с 5 попытками и паузой 1 мс, чтение в порядке `CF_UNICODETEXT` → `CF_HDROP` → `CF_TEXT`, проверка `GlobalLock` и корректный `GlobalUnlock`/`CloseClipboard` на всех путях;
  - пустой текст и «голые» изображения без имени игнорируются;
  - событие отправляется через `LogWriter::postClipboard`; текст запоминается в дедупликаторе только после успешной постановки в очередь; каждый буферный блок отдельный (закрытие текстового блока обеспечивает `WriterCore`).
- Уважение форматов исключения паролей (ExcludeClipboardContentFromMonitorProcessing / CanIncludeInClipboardHistory) — задача T-015.
- Реальные сценарии копирования (текст/кириллица/эмодзи, файлы в Проводнике, изображение, повтор из последних 10 и после 10 других) проверить при интеграции в T-014 (добавлено в её чек-лист).
- Все новые сущности/поля/методы с Doxygen-комментариями.

## Журнал
2026-12-25 10:17, сессия 1
Сделано: реализованы `ClipboardMonitor.h/.cpp`, добавлены 10 GoogleTest-кейсов, подключено в CMake; обновлены `doc/file_structure.md` и брифы.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (103/103 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (103/103 тестов)
Файлы:
созданы: `src/ClipboardMonitor.h`, `src/ClipboardMonitor.cpp`, `tests/ClipboardMonitor_test.cpp`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/!TODO.md`, `tasks/T-010-clipboard-monitor-log.md`
Решения: приоритет форматов Unicode-текст → список файлов → ANSI-текст; нормализация CRLF до сравнения и отправки; запись в дедупликатор только после успешной постановки в очередь писателю.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-011-resources`.

2026-12-25 12:11, сессия 2
Сделано: ревью Alex пройдено; задача принята `[x]` и перенесена в архив (`tasks/old/`). Ручные сценарии копирования проверяются при интеграции в T-014 (по согласованию с Alex).
Файлы:
изменены: `tasks/!TODO.md`, `tasks/T-010-clipboard-monitor.md`, `tasks/T-010-clipboard-monitor-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`
перемещены: `tasks/T-010-clipboard-monitor.md` → `tasks/old/T-010-clipboard-monitor.md`, `tasks/T-010-clipboard-monitor-log.md` → `tasks/old/T-010-clipboard-monitor-log.md`
Решения: архив без ссылок; активная задача — `T-011-resources`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-011-resources`.
