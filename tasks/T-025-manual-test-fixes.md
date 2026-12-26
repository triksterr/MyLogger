# T-025-manual-test-fixes — Исправления по ручным тестам: Shift+Enter, переводы строк, синхронизация Shift/CapsLock, служебные комбинации

Создана: 2026-12-25 14:50
Изменена: 2026-12-26 07:23
Фаза/этап: Рефакторинг, P1

## Цель
Исправить замечания ручного прогона: считать `Shift+Enter` как `Enter`; не писать блоки только из переводов строк и схлопывать/обрезать переводы строк; устранить «залипание» Shift/CapsLock за счёт синхронизации состояния с ОС; проверить и покрыть тестами игнорирование всех служебных комбинаций.

## Область (scope)
Создавать/изменять: `src/KeyConverter.h`, `src/KeyConverter.cpp`, `src/WriterCore.h`, `src/WriterCore.cpp`, `src/KeyboardHook.h`, `src/KeyboardHook.cpp`, `src/MouseHook.h`, `src/MouseHook.cpp`, `src/LogFile.h`, `src/LogFile.cpp`, `src/App.cpp` (при необходимости), `tests/KeyConverter_test.cpp`, `tests/WriterCore_test.cpp`, `tests/KeyboardHook_test.cpp`, `tests/MouseHook_test.cpp`, `tests/LogFile_test.cpp`, `doc/Requirements.md`, при необходимости вспомогательные файлы `src/*.h/.cpp`, `CMakeLists.txt`.
**Не трогать!**: файлы с текстом `READONLY!`/«ТОЛЬКО ДЛЯ ЧТЕНИЯ!» в заголовке или с пометкой `[RO]` в файле `doc/file_structure.md`, а также `scripts/`, `tasks/!TODO.md`, шаблоны `tasks/_*-template.md`, файлы других задач.

## Контекст и ссылки
Спецификация: `doc/Requirements.md` §4, §9.
Решения Alex от 2026-12-25:
- `Shift+Enter` = `Enter`; `Shift+Tab` остаётся игнорируемым; `Ctrl/Alt/Win+Enter` игнорируются.
- Переводы строк: Enter/разделитель не открывают блок и игнорируются при неактивном/пустом блоке; подряд идущие `\n` схлопываются в один; ведущие и концевые `\n` блока обрезаются при записи; блоки только из `\n` не пишутся.
- Shift/CapsLock: проанализировать код, попытаться воспроизвести; состояние модификаторов и тоглов должно синхронизироваться с ОС (`GetAsyncKeyState`), чтобы потерянный/перехваченный keyup или нестандартные коды не «залипали».
- Проверить все служебные комбинации (Ctrl/Alt/Win/Shift+...), что они игнорируются; AltGr-раскладки в системе нет — ручной пункт 1.7 отметить как не применимый.

Текущие проблемы:
- `KeyConverter::classifyKey`: `VK_RETURN` разрешён только при `modifiers == 0`.
- `WriterCore::onEnter` открывает блок без активного текста и добавляет `\n` подряд; `flushActiveBlock` не обрезает ведущие/концевые `\n` → блоки `\n`, `\n\n\n`, пропуски строк.
- `KeyboardHook` берёт модификаторы/тоглы только из `KeyboardStateTracker`; начальное состояние через `GetKeyState` в потоке без клавиатурных сообщений может быть устаревшим; при потерянном keyup (другой хук/Caramba) состояние «залипает» (в логе `WORLD` при экране `World`).

Вне задачи: контроль внешнего изменения/удаления файла лога — `T-026-log-file-control`.

Зависит от: T-014, T-024
Блокирует: T-015 (ручной чек-лист)

## Рабочий цикл (специфика задачи)
Перед написанием кода прочитать `src/KeyConverter.h/.cpp`, `src/WriterCore.h/.cpp`, `src/KeyboardHook.h/.cpp`, `src/MouseHook.h/.cpp`, `doc/Requirements.md` §4.
Обновить `doc/Requirements.md` §4: `Shift+Enter` как Enter; правило переводов строк (без пустых блоков, схлопывание, обрезка краёв).
После изменений прогнать сборки/тесты Debug и Release, обновить брифы.

## Тесты
- Unit-тесты `KeyConverter`: `Shift+Enter` → Enter; `Shift+Tab`, `Ctrl/Alt/Win+Enter/Tab`, `Shift+навигация`, `Ctrl+Shift/Alt+...` → Ignore; клики с модификаторами → Ignore; AltGr (`Ctrl+Alt+буква`) → Printable.
- Unit-тесты `WriterCore`: Enter/разделитель без блока игнорируются; подряд идущие Enter/разделители схлопываются в один `\n`; блоки только из `\n` не пишутся; ведущие/концевые `\n` обрезаются; обычный текст с внутренними переводами строк сохраняется.
- Unit-тесты `KeyboardStateTracker`: без изменений/дополнить при необходимости.
- Ручная проверка: повторить раздел 1 (Shift+Enter, Enter подряд, пустые блоки, CapsLock/Shift), проверить служебные комбинации.

## Результат
Исправленные модули, тесты, обновлённый `doc/Requirements.md` §4.

## Критерии готовности (Definition of Done)
[x] `Shift+Enter` обрабатывается как Enter, `Shift+Tab` и прочие служебные комбинации игнорируются; покрыто тестами.
[x] Блоки только из переводов строк не пишутся; серия `\n` схлопывается; края обрезаются; покрыто тестами.
[x] Модификаторы синхронизируются с ОС (`GetAsyncKeyState`), тоглы — трекером/`GetKeyState`; «залипание» Shift и учёт CapsLock исправлены (ручная перепроверка — в чек-листе).
[x] `doc/Requirements.md` §4 обновлён.
[x] `scripts/build.bat Debug` → `EXIT=0`, `scripts/test.bat Debug` → `EXIT=0`.
[x] `scripts/build.bat Release` → `EXIT=0`, `scripts/test.bat Release` → `EXIT=0`.
[x] `doc/file_structure.md` обновлён.
[x] Коммит создан, hash указан в логе.
