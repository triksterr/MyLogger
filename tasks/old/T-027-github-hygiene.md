# T-027-github-hygiene — Гигиена репозитория для GitHub: .gitignore, LICENSE, manual_tests.md

Создана: 2026-12-26 07:31
Изменена: 2026-12-26 07:40
Фаза/этап: Рефакторинг, P1

## Цель
Подготовить репозиторий к публикации на GitHub: обновить `.gitignore` для временных файлов, добавить лицензию MIT, закоммитить `tests/manual_tests.md`; файлы, созданные Alex, не удалять.

## Область (scope)
Создавать/изменять: `.gitignore`, `LICENSE`, `tests/manual_tests.md` (добавить в git без изменения содержимого), `tasks/T-027-github-hygiene.md`, `tasks/T-027-github-hygiene-log.md`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/!TODO.md` (по подтверждению Alex).
**Не трогать!**: файлы с текстом `READONLY!`/«ТОЛЬКО ДЛЯ ЧТЕНИЯ!» в заголовке или с пометкой `[RO]` в файле `doc/file_structure.md`, а также `scripts/`, `utils/`, шаблоны `tasks/_*-template.md`, файлы других задач, созданные Alex файлы (иконки, `.lnk`, `_del_log.cmd`, `doc/my.md` и т.п.) — не удалять и не изменять.

## Контекст и ссылки
Решение Alex от 2026-12-26: готовим проект к выкладке на GitHub; создать T-027-github-hygiene, затем T-017 (CI), T-018 (README по текущему состоянию), T-019 (release workflow).
- Временные файлы `_*.lnk`, `_*.cmd`, `*.url` не удалять, а игнорировать в `.gitignore`.
- `tests/manual_tests.md` закоммитить как есть.
- Лицензия MIT, Copyright (c) 2026 Alex Woolf.
- Внутренние материалы (`tasks/`, `doc/my.md`, `doc/analysis_*.md`, `doc/Current_summary.md`, `AGENTS.md`, `doc/prj_path.txt`, `utils/`) оставить как есть.

Зависит от: -
Блокирует: T-017 (по плану подготовки к GitHub)

## Рабочий цикл (специфика задачи)
Проверить `.gitignore`; добавить шаблоны для ярлыков/временных файлов; создать `LICENSE` (MIT); добавить `tests/manual_tests.md` в git; перегенерировать `doc/file_structure.md`/`.txt` (`doc/!fs.bat`); закоммитить.

## Тесты
- `git check-ignore -v _MyLogger_Release.exe.lnk _del_log.cmd "resources/PNG to ICO Converter - Free Online ICO & Icon Converter.url"` показывает игнорирование.
- `git ls-files tests/manual_tests.md LICENSE` — файлы отслеживаются.
- Файлы Alex на диске присутствуют (не удалены).

## Результат
Обновлённые `.gitignore`, `LICENSE`, `tests/manual_tests.md` в git, структура проекта.

## Критерии готовности (Definition of Done)
[ ] `.gitignore` игнорирует `*.lnk`, `*.url`, `_*.cmd`; временные файлы не удалены.
[ ] `LICENSE` (MIT, Copyright (c) 2026 Alex Woolf) добавлен.
[ ] `tests/manual_tests.md` закоммичен без изменения содержимого.
[ ] `doc/file_structure.md` обновлён.
[ ] Коммит создан, hash указан в логе.
