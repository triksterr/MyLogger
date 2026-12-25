# T-009-keyboard-hook — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (93/93, Debug и Release)
[x] Критерии готовности выполнены
[x] Коммит: `c547ad6` (основной коммит задачи; лог — `0d82a70`)
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-25)

## Примечания
- `KeyboardStateTracker` — чистый трекер: независимо отслеживает L/R Shift, Ctrl, Alt, Win (плюс обобщённые VK_SHIFT/VK_CONTROL/VK_MENU), переключатели CapsLock/NumLock/ScrollLock с защитой от повтора при удержании; отдаёт маски `KeyModifier`/`KeyToggle`.
- `KeyboardHook` (`WH_KEYBOARD_LL`): колбэк без аллокаций/строк/файлов/блокировок; обновляет состояние по keydown/keyup, игнорирует `LLKHF_INJECTED`/`LLKHF_LOWER_IL_INJECTED`; для keydown формирует POD `WriterEvent` (время локальное+монотонное, vkCode/scanCode/flags, HKL активного окна, маски модификаторов/тоглов) и вызывает `LogWriter::postEvent` (неблокирующая очередь + `SetEvent`); всегда вызывает `CallNextHookEx`; `stop()` снимает хук, `start()` проверяет занятость.
- `MouseHook` (`WH_MOUSE_LL`): только `WM_LBUTTONDOWN`/`WM_RBUTTONDOWN`/`WM_MBUTTONDOWN`/`WM_XBUTTONDOWN`; движение/колесо/отпускание игнорируются; `LLMHF_INJECTED`/`LLMHF_LOWER_IL_INJECTED` игнорируются; для клика формируется `WriterEvent` типа `MouseButton` с текущими масками модификаторов/тоглов из `KeyboardStateTracker`; классификация клика с модификатором как служебной комбинации выполняется в `KeyConverter`.
- Чистые помощники `isSupportedMouseButtonDown()`/`buildMouseButtonEvent()` вынесены в `MouseHook.h` и покрыты тестами.
- Живая установка/снятие обоих хуков проверена автотестами `Should_InstallAndUninstall_When_Started` (прошли успешно в текущей сессии); реальный перехват физических клавиш/кликов, отсутствие задержек ввода, `CallNextHookEx` при `nCode < 0` и игнорирование синтетического ввода в работающем приложении проверить при интеграции в T-014 (добавлено в чек-лист T-014).
- Все новые сущности/поля/методы прокомментированы Doxygen-комментариями согласно обновлённому `doc/Coding_rules.md`.

## Журнал
2026-12-25 10:09, сессия 1
Сделано: реализованы `KeyboardHook`/`MouseHook` и `KeyboardStateTracker`, добавлены 13 GoogleTest-кейсов (7 `KeyboardHookTests` + 6 `MouseHookTests`), подключено в CMake; обновлены `doc/file_structure.md` и брифы.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (93/93 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (93/93 тестов)
Файлы:
созданы: `src/KeyboardHook.h`, `src/KeyboardHook.cpp`, `src/MouseHook.h`, `src/MouseHook.cpp`, `tests/KeyboardHook_test.cpp`, `tests/MouseHook_test.cpp`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/!TODO.md`, `tasks/T-009-keyboard-hook-log.md`
Решения: хуки принимают `LogWriter&` (и `KeyboardStateTracker&` для мыши); статические колбэки через активный экземпляр; события клавиатуры отправляются только на keydown (keyup обновляет состояние); для хука мыши `vkCode` хранит сообщение кнопки, `flags` — флаги MSLLHOOKSTRUCT.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-010-clipboard-monitor`.

2026-12-25 10:15, сессия 2
Сделано: ревью Alex пройдено; задача принята `[x]` и перенесена в архив (`tasks/old/`).
Файлы:
изменены: `tasks/!TODO.md`
перемещены: `tasks/T-009-keyboard-hook.md` → `tasks/old/T-009-keyboard-hook.md`, `tasks/T-009-keyboard-hook-log.md` → `tasks/old/T-009-keyboard-hook-log.md`
Решения: архив без ссылок; активная задача — `T-010-clipboard-monitor`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-010-clipboard-monitor`.
