# T-011-resources — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Манифест и VERSIONINFO встроены в exe, проверено в свойствах файла.
[x] `scripts/build.bat Debug` → `EXIT=0`.
[x] `scripts/build.bat Release` → `EXIT=0`.
[x] Тесты пройдены (103/103, Debug и Release)
[x] Коммит: `dcbe3ba`
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-25)

## Примечания
- `resources/app.manifest`: comctl32 v6 (`Microsoft.Windows.Common-Controls` 6.0.0.0), `supportedOS` для Windows 7/8/8.1/10-11, DPI (`dpiAware=true`, `dpiAwareness=PerMonitorV2, PerMonitor`).
- `resources/app.rc`: иконка `IDI_APP_ICON`, манифест `RT_MANIFEST` (`CREATEPROCESS_MANIFEST_RESOURCE_ID`), `VERSIONINFO` `MyLogger` / `1.0.0` (040904b0, Translation 0x0409/1200); включён `#pragma code_page(65001)`.
- `resources/resource.h`: `IDI_APP_ICON 101`.
- `resources/app.ico`: иконка-заглушка 32×32, 32bpp BGRA DIB (синяя скруглённая плашка с белой «M», прозрачный фон); заменяется простой подменой файла.
- `CMakeLists.txt`: в `project()` добавлен язык `RC`; `resources/app.rc` добавлен в цель `MyLogger`; `resources` добавлен в include-каталоги; для MSVC отключена автогенерация манифеста линкером (`/MANIFEST:NO`), иначе `CVTRES: fatal error CVT1100` (дублирование ресурса `MANIFEST`/1).
- Проверка ресурсов Release-exe: `(Get-Item MyLogger.exe).VersionInfo` → `ProductName=MyLogger`, `ProductVersion=1.0.0`, `FileVersion=1.0.0`, `FileDescription=MyLogger - keyboard and clipboard logger`, `OriginalFilename=MyLogger.exe`; извлечённый `mt.exe` манифест содержит comctl32 v6, 4 `supportedOS` и DPI-настройки; `Icon.ExtractAssociatedIcon` → 32×32.
- Все новые сущности/поля/методы с Doxygen-комментариями (где применимо).

## Журнал
2026-12-25 12:13, сессия 1
Сделано: добавлены ресурсы приложения (`resources/app.rc`, `resources/app.manifest`, `resources/app.ico`, `resources/resource.h`), подключены в CMake; обновлён `doc/file_structure.md`.
Команды:
`scripts/configure.bat Debug` → `EXIT=0`
`scripts/build.bat Debug` → `EXIT=0` (первая попытка: `CVTRES CVT1100`/`LNK1123` из-за дублирования манифеста; исправлено `/MANIFEST:NO`)
`scripts/test.bat Debug` → `EXIT=0` (103/103 тестов)
`scripts/configure.bat Release` → `EXIT=0`
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (103/103 тестов)
Файлы:
созданы: `resources/app.rc`, `resources/app.manifest`, `resources/app.ico`, `resources/resource.h`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/T-011-resources.md`, `tasks/T-011-resources-log.md`
Решения: манифест встраивается через `.rc`, автогенерация манифеста линкером отключена; иконка-заглушка 32×32 в формате ICO (DIB); `VERSIONINFO` на английском (0409/1200).
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-012-app-lifecycle`.

2026-12-25 12:19, сессия 2
Сделано: ревью Alex пройдено; задача принята `[x]` и перенесена в архив (`tasks/old/`).
Файлы:
изменены: `tasks/!TODO.md`, `tasks/T-011-resources.md`, `tasks/T-011-resources-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`
перемещены: `tasks/T-011-resources.md` → `tasks/old/T-011-resources.md`, `tasks/T-011-resources-log.md` → `tasks/old/T-011-resources-log.md`
Решения: архив без ссылок; активная задача — `T-012-app-lifecycle`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-012-app-lifecycle`.
