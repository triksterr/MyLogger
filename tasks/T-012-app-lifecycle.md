# T-012-app-lifecycle — WinMain, скрытое окно, single instance, TaskDialog, жизненный цикл

Создана: 2026-12-20 13:47
Изменена: 2026-12-20 13:47
Фаза/этап: Рефакторинг, P1

## Цель
Перевести приложение на Windows GUI subsystem: `WinMain`, скрытое top-level окно, цикл сообщений, защита от второго экземпляра, стартовый TaskDialog OK/Exit, MessageBox для критических ошибок и корректный каркас завершения.

## Область (scope)
Создавать/изменять: `src/mylogger.cpp`, `src/App.h`, `src/App.cpp`, `src/SingleInstance.h`, `src/SingleInstance.cpp`, `src/StartupDialog.h`, `src/StartupDialog.cpp`, `tests/SingleInstance_test.cpp` (при необходимости), `CMakeLists.txt`.
**Не трогать!**: файлы с `READONLY!`/«ТОЛЬКО ДЛЯ ЧТЕНИЯ!» в заголовке или `[RO]` в `doc/file_structure.md`, а также `scripts/`, `utils/`, `tasks/!TODO.md`, шаблоны `tasks/_*-template.md`, файлы других задач.

## Контекст и ссылки
Спецификация: `doc/Requirements.md` §1, §2, §8.

Выдержки из спецификации (дословно):
§2: Один экземпляр: локальный именованный мьютекс (`Local\...`); вторая копия тихо завершается с кодом 0, без MessageBox.
§2: При запуске показывается TaskDialog без звука (EN + RU): заголовок окна: `MyLogger 1.0.0`; текст: что перехватывается (вводимый текст и текст буфера обмена) и куда пишется файл лога; кнопки: `OK` и `Exit`; закрытие/Esc трактуется как `Exit`; `Exit` — завершение без установки хука и без записи лога; `OK` — дальнейший запуск.
§2: Критические ошибки (путь/файл лога, хук, окно, ресурсы) показываются пользователю через MessageBox с понятным текстом на английском языке.
§2: Обрабатываются `WM_CLOSE`, `WM_ENDSESSION`/`WM_QUERYENDSESSION`, ошибка `GetMessage == -1`; цикл сообщений не трактует `-1` как успех.
§2: Kill-switch `Ctrl+Shift+Alt+Q` не используется.
§8: UI-поток: `WinMain`, скрытое top-level окно, цикл сообщений, LL-хук (колбэк выполняется в потоке установившего хук), буфер обмена, трей, TaskDialog, MessageBox.

Зависит от: T-011
Блокирует: T-013, T-014

## Рабочий цикл
Перед написанием кода прочитать `doc/Requirements.md` §1, §2, §8 и `resources/resource.h`.
Удалить временный консольный код (`HideConsole`, `std::cout`/`std::cerr`, глобальный `std::ofstream`, detach-поток, старый хук/опрос — их заменит T-014).
После добавления файлов обновить `doc/file_structure.md` и брифы.

## Тесты
- Ручная проверка: запуск показывает TaskDialog без звука на EN+RU с заголовком `MyLogger 1.0.0` и кнопками OK/Exit; Exit завершает процесс с кодом 0; OK оставляет приложение работать в скрытом окне до завершения через `WM_CLOSE`.
- Запуск второй копии — тихий выход с кодом 0, без MessageBox и без второго окна.
- Проверка отсутствия консольного окна (Windows subsystem).
- Проверка обработки ошибок создания окна/мьютекса/`GetMessage == -1` (MessageBox на английском).
- `CMakeLists.txt`: цель `MyLogger` собирается как `WIN32` executable.

## Результат
Каркас GUI-приложения и TaskDialog, подключение ресурсов и `WIN32` цели.

## Критерии готовности (Definition of Done)
[ ] Приложение собирается как Windows GUI executable (`WIN32`).
[ ] TaskDialog, single instance, MessageBox ошибок и каркас завершения работают согласно §2.
[ ] Ручные сценарии проверены и описаны в логе.
[ ] `scripts/build.bat Debug` → `EXIT=0`.
[ ] `scripts/test.bat Debug` → `EXIT=0`.
[ ] `doc/file_structure.md` обновлён.
[ ] Коммит создан, hash указан в логе.
