# T-014-integrate-pipeline — Лог выполнения

## Состояние
реализация завершена, сборка и тесты зелёные, автоматическая интеграционная проверка пройдена; ручной чек-лист (клавиатура, переключатели каналов, ошибки) ожидает проверки Alex

## Контроль
[x] Тесты пройдены (108/108, Debug и Release)
[ ] Критерии готовности выполнены (ручной чек-лист ожидает Alex)
[x] Коммит: `daad72c`
[x] `doc/file_structure.md` обновлён (не требовался: новые файлы не добавлялись)
Проверил: -

## Примечания
- `Application` теперь владеет `KeyConverter`, `LogWriter` (транслятор — `m_keyConverter.translate`), `ClipboardMonitor`, `KeyboardHook`, `MouseHook`; порядок запуска после TaskDialog OK: скрытое окно → `LogWriter::start` (открытие файла/шапка/поток) → `KeyboardHook::start` → `MouseHook::start` → `ClipboardMonitor::start` → иконка трея.
- Фатальные ошибки запуска: `LogWriterStatus` (`LogOpenFailed`/`LogWriteFailed`/`ThreadStartFailed`), ошибка установки хуков клавиатуры/мыши, ошибка `Shell_NotifyIcon` — MessageBox на английском (`MB_OK | MB_ICONERROR`), очистка (`cleanup`), код выхода 1.
- Некритичная ошибка `AddClipboardFormatListener`: предупреждение (`MB_OK | MB_ICONWARNING`), `m_clipboardEnabled = false`, пункт `Clipboard` в трее снимается (`TrayIcon::setClipboardEnabled(false)`), клавиатура продолжает работать.
- Ошибки потока-писателя: `LogWriter` вызывает колбэк из потока-писателя → `Application::reportWriterError` делает `PostMessageW(window, kMsgAppFatalError, status, 0)` → MessageBox показывается в UI-потоке, трей удаляется, приложение завершается с кодом 1.
- `LogWriter::flushActiveBlock()`: новое событие `WriterEventType::FlushActiveBlock` в очереди → `WriterCore::flushActiveBlock()` → запись завершённого блока; используется при снятии `Keyboard`.
- `Keyboard` off: `MouseHook::stop()`, `KeyboardHook::stop()` (события клавиатуры/мыши/навигации не принимаются), `LogWriter::flushActiveBlock()` (активный блок сразу сбрасывается на диск); on: повторная установка хуков; при ошибке — предупреждение, `m_keyboardEnabled=false`, галочка снимается через `TrayIcon::setKeyboardEnabled(false)`.
- `Clipboard` off: `m_clipboardEnabled=false`, `WM_CLIPBOARDUPDATE` игнорируются в `Application::handleMessage`, активный текстовый блок не затрагивается; on: монитор уже слушает (или перезапускается при необходимости), следующее изменение буфера передаётся писателю.
- `WM_CLIPBOARDUPDATE` обрабатывается в скрытом окне и при включённом канале вызывает `ClipboardMonitor::handleClipboardUpdate()`.
- Остановка (`cleanup`): снять `m_notifyWindow`, удалить трей (`NIM_DELETE`), остановить буфер, снять хуки мыши/клавиатуры, `LogWriter::stop()` (join, финальный flush активного блока, закрытие файла), destroy окна, unregister класса, release мьютекса; без `detach`.
- Старый консольный код ранее удалён в T-012 (`src/mylogger.cpp` содержит только `wWinMain`); глобального `ofstream`, detach-потока, опроса `CF_TEXT`, `cout`, `HideConsole` нет.
- Автоматическая интеграционная проверка Release-exe (PowerShell + user32, реальный файл лога и буфер сохранялись и восстанавливались): после OK скрытое окно создано, процесс жив; файл `Документы\<user>_keylog.txt` создан с BOM/шапкой `MyLogger 1.0.0` / `File created:`; `Set-Clipboard` с уникальным текстом → блок появился в логе; повторная установка того же текста → вхождение одно (дедупликация); второй уникальный текст → отдельный блок с меткой времени и пустой строкой между блоками; `WM_CLOSE` → процесс завершился с кодом 0, оба блока в файле, файл заканчивается `CRLF CRLF`.
- Требуется ручная проверка Alex (синтетический ввод хуками игнорируется): ввод в Блокноте/браузере RU/EN, Shift/Caps/AltGr, Enter/Tab, Backspace/Del; блоки через 5 с, метка времени первого символа; разделители (стрелки, Home/End/PgUp/PgDn, клики мыши) только при активном блоке, схлопывание, сброс таймера; служебные комбинации (Ctrl+C/V/X/Z, Alt+Tab, Win+D, Ctrl+Enter/Tab, Ctrl/Shift/Alt + навигация, клики с модификаторами) игнорируются; AltGr-символы пишутся; копирование текста/кириллицы/файлов (`[file]`), пустые/изображения; повторы из последних 10 и после вытеснения; порядок клавиатура/буфер; чекбоксы трея Keyboard/Clipboard (закрытие блока, пауза/возобновление); append без перезаписи; ошибки (фатальные и `AddClipboardFormatListener`); выход из трея/`WM_CLOSE` с дописыванием активного блока.
- Все новые сущности/поля/методы с Doxygen-комментариями.

## Журнал
2026-12-25 13:10, сессия 1
Сделано: интегрирован пайплайн `хуки → очередь → писатель → лог` и `буфер → очередь` в `App`; добавлен `LogWriter::flushActiveBlock()`; добавлены сеттеры чекбоксов `TrayIcon`; добавлен тест `LogWriterTests.Should_FlushActiveBlockImmediately_When_FlushRequested`; перегенерированы брифы.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (108/108 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (108/108 тестов)
`utils/briefmaker/!briefs.bat` → обработано 32, ошибок 0
Интеграционная проверка Release-exe → см. Примечания
Файлы:
изменены: `src/App.cpp`, `src/LogWriter.h`, `src/LogWriter.cpp`, `src/TrayIcon.h`, `src/TrayIcon.cpp`, `tests/LogWriter_test.cpp`, `tasks/T-014-integrate-pipeline.md`, `tasks/T-014-integrate-pipeline-log.md`
Решения: `flushActiveBlock` реализован событием очереди; при снятии `Keyboard` останавливаются оба хука и сбрасывается активный блок; при снятии `Clipboard` игнорируются `WM_CLIPBOARDUPDATE`; ошибки писателя — через `PostMessage(kMsgAppFatalError)`; `Open file` остаётся заглушкой до T-016.
Отступления от ТЗ: нет.
Открытые вопросы: ручной чек-лист для Alex (см. Примечания).
Предложение следующего шага: после ручной проверки Alex принять T-014; при найденных дефектах вернуть в `[!]`.
