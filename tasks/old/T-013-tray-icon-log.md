# T-013-tray-icon — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (107/107, Debug и Release)
[x] Критерии готовности выполнены
[x] Коммит: `0bd479e`
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-25)

## Примечания
- `TrayIcon`: `Shell_NotifyIconW(NIM_ADD, ...)` с `NIF_MESSAGE | NIF_ICON | NIF_TIP`, `uID = 1`, `uCallbackMessage = kMsgTrayCallback` (`WM_APP + 2`); иконка `LoadIconW(instance, MAKEINTRESOURCEW(IDI_APP_ICON))` с fallback `IDI_APPLICATION`; подсказка `MyLogger 1.0.0`; `NIM_DELETE` в `remove()` (идемпотентно) и при удалении окна/выходе.
- Контекстное меню (`TrackPopupMenuEx` с `TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY`): `Open file`, разделитель, `Keyboard` (галочка), `Clipboard` (галочка), разделитель, `Exit`. Оба чекбокса включены при старте, состояние хранится только в памяти сессии (`TrayIcon` + поля `Application`) и не сохраняется между запусками. Переключение вызывает колбэки `onKeyboardToggled`/`onClipboardToggled`; логика паузы/возобновления каналов — в T-014.
- Двойной клик (`WM_LBUTTONDBLCLK`) вызывает `onOpenFile`; `Open file` — тот же колбэк. В `Application::handleOpenFile()` пока заглушка до T-016 (открытие файла лога в редакторе).
- `Exit` вызывает `onExit` → `PostMessageW(hidden, WM_CLOSE, 0, 0)` — штатное завершение, трей удаляется (`NIM_DELETE`), код выхода 0.
- `TaskbarCreated` регистрируется через `RegisterWindowMessageW(L"TaskbarCreated")`; в `Application::handleMessage()` при получении — `m_tray.restore()` (`NIM_ADD`), ошибка восстановления не прерывает логирование.
- Ошибка `NIM_ADD` при старте — фатальная: MessageBox на английском (`Failed to add the tray icon. MyLogger will exit.`), очистка ресурсов (окно/класс/мьютекс), код выхода 1.
- `CMakeLists.txt`: `src/TrayIcon.cpp` добавлен в цель `MyLogger`; для `MyLogger` добавлены `UNICODE`/`_UNICODE` (для корректного раскрытия `IDI_APPLICATION`).
- Автоматическая GUI-проверка Release-exe (PowerShell + user32): после `OK` в TaskDialog скрытое окно создано, процесс жив, фатального диалога нет (иконка добавлена успешно); `kMsgTrayCallback` с `WM_LBUTTONDBLCLK` не роняет процесс; `WM_RBUTTONUP` открывает popup-меню (класс `#32768`), Esc его закрывает; после отправки `TaskbarCreated` процесс жив, фатального диалога нет; `WM_CLOSE` скрытому окну → процесс завершился с кодом 0.
- Не автоматизировано (требует интерактивного трея/foreground): визуальная проверка иконки и подсказки в трее, выбор пунктов меню мышью (`Open file` — заглушка до T-016, `Keyboard`/`Clipboard` — галочки и колбэки, `Exit` через меню), реальное восстановление иконки после перезапуска `explorer.exe` — проверить вручную/Alex; логика реализована по коду.
- Все новые сущности/поля/методы с Doxygen-комментариями.

## Журнал
2026-12-25 12:55, сессия 1
Сделано: реализованы `TrayIcon.h/.cpp` (иконка, подсказка, меню, чекбоксы, двойной клик, `TaskbarCreated`, `NIM_DELETE`), интегрировано в `App` (колбэки, фатальная ошибка трея, удаление при выходе), подключено в CMake; обновлены `doc/file_structure.md` и брифы; в коммит включено разрешённое Alex косметическое изменение `src/App.cpp`.
Команды:
`scripts/configure.bat Debug` → `EXIT=0`
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (107/107 тестов)
`scripts/configure.bat Release` → `EXIT=0`
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (107/107 тестов)
GUI-проверка Release-exe (PowerShell/user32) → см. Примечания
Файлы:
созданы: `src/TrayIcon.h`, `src/TrayIcon.cpp`
изменены: `src/App.cpp`, `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/T-013-tray-icon.md`, `tasks/T-013-tray-icon-log.md`
Решения: `kMsgTrayCallback = WM_APP + 2`; классический режим `Shell_NotifyIconW` (без `NIM_SETVERSION`); `UNICODE`/`_UNICODE` для `MyLogger`; `Open file` — заглушка до T-016; пауза каналов — T-014.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-014-integrate-pipeline`.

2026-12-25 13:08, сессия 2
Сделано: Alex выполнил ручные проверки 1–5 из чек-листа — все прошли успешно: (1) иконка появляется после OK, подсказка содержит MyLogger; (2) меню Open file/Keyboard/Clipboard/Exit, оба чекбокса включены при старте, корректное закрытие меню; (3) переключение Keyboard/Clipboard и состояние только в сессии; (4) двойной клик и Open file не роняют процесс (реальное открытие — T-016); (5) Exit штатно завершает процесс с кодом 0, иконка исчезает без «призраков», вторая копия тихо выходит. Задача принята `[x]` и перенесена в архив (`tasks/old/`).
Файлы:
изменены: `tasks/!TODO.md`, `tasks/T-013-tray-icon.md`, `tasks/T-013-tray-icon-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`
перемещены: `tasks/T-013-tray-icon.md` → `tasks/old/T-013-tray-icon.md`, `tasks/T-013-tray-icon-log.md` → `tasks/old/T-013-tray-icon-log.md`
Решения: архив без ссылок; активная задача — `T-014-integrate-pipeline`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-014-integrate-pipeline`.
