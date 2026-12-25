# T-011-resources — Ресурсы приложения: манифест comctl32 v6, версия 1.0.0, иконка-заглушка

Создана: 2026-12-20 13:47
Изменена: 2026-12-25 12:19
Фаза/этап: Рефакторинг, P1

## Цель
Добавить ресурсы приложения: манифест (comctl32 v6, supportedOS, DPI), VERSIONINFO MyLogger 1.0.0, иконку-заглушку и подключить их к цели `MyLogger`.

## Область (scope)
Создавать/изменять: `resources/app.rc`, `resources/app.manifest`, `resources/app.ico`, `resources/resource.h`, `CMakeLists.txt`.
**Не трогать!**: файлы с `READONLY!`/«ТОЛЬКО ДЛЯ ЧТЕНИЯ!» в заголовке или `[RO]` в `doc/file_structure.md`, а также `scripts/`, `utils/`, `tasks/!TODO.md`, шаблоны `tasks/_*-template.md`, файлы других задач.

## Контекст и ссылки
Спецификация: `doc/Requirements.md` §1, §2, §7.

Выдержки из спецификации (дословно):
§2: При запуске показывается TaskDialog без звука (EN + RU): заголовок окна: `MyLogger 1.0.0`...
§7: Иконка в трее (иконка приложения; допустима системная заглушка до появления пользовательской `.ico`), всплывающая подсказка с названием.
§1: Итоговое приложение: Windows GUI subsystem (без консоли).

Зависит от: -
Блокирует: T-012, T-013

## Рабочий цикл
Перед написанием кода прочитать `doc/Requirements.md` §1, §2, §7.
После добавления файлов обновить `doc/file_structure.md`.

## Тесты
- Сборка Debug/Release с подключённым `.rc`.
- Проверка встроенного манифеста (comctl32 v6, supportedOS) и VERSIONINFO `MyLogger` / `1.0.0` в свойствах exe.
- Проверка наличия иконки-заглушки; при появлении пользовательской `.ico` — простая замена файла.

## Результат
`resources/app.rc`, `resources/app.manifest`, `resources/app.ico`, `resources/resource.h`, подключение в `CMakeLists.txt`.

## Критерии готовности (Definition of Done)
[x] Манифест и VERSIONINFO встроены в exe, проверено в свойствах файла.
[x] `scripts/build.bat Debug` → `EXIT=0`.
[x] `scripts/build.bat Release` → `EXIT=0`.
[x] `doc/file_structure.md` обновлён.
[x] Коммит создан, hash указан в логе.
