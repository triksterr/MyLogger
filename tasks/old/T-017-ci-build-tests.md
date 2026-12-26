# T-017-ci-build-tests — GitHub Actions: сборка и тесты (windows-latest)

Создана: 2026-12-20 13:47
Изменена: 2026-12-26 07:40
Фаза/этап: Рефакторинг, P2

## Цель
Настроить CI в GitHub Actions: сборка и запуск тестов на Windows (Debug и Release) при push и pull request.

## Область (scope)
Создавать/изменять: `.github/workflows/ci.yml`.
**Не трогать!**: файлы с `READONLY!`/«ТОЛЬКО ДЛЯ ЧТЕНИЯ!» в заголовке или `[RO]` в `doc/file_structure.md`, а также `scripts/`, `utils/`, `tasks/!TODO.md`, шаблоны `tasks/_*-template.md`, файлы других задач.

## Контекст и ссылки
Спецификация: `doc/Requirements.md` §9, §10.

Выдержки из спецификации (дословно):
§9: Сборка и тесты — через `scripts/configure.bat`, `scripts/build.bat`, `scripts/test.bat` (Debug/Release).
§10: CI: GitHub Actions — сборка и тесты на Windows; автоматическая генерация релизов по тегам `v*` по образцу `BriefMaker` (`softprops/action-gh-release`, генерация release notes).

Зависит от: T-014
Блокирует: T-019

## Рабочий цикл
Перед написанием кода прочитать `doc/Requirements.md` §9, §10 и `scripts/*.bat`.
После добавления файлов обновить `doc/file_structure.md`.

## Тесты
- Проверка синтаксиса YAML.
- После появления remote/пуша: workflow зелёный на `windows-latest` для Debug и Release, тесты запускаются через CTest.
- Наличие кэширования/скачивания GoogleTest через `FetchContent` не ломает сборку.

## Результат
`.github/workflows/ci.yml`.

## Критерии готовности (Definition of Done)
[x] Workflow запускается на push/pull_request и собирает Debug/Release с тестами.
[x] Синтаксис проверен; при наличии remote — зелёный прогон зафиксирован в логе. (remote отсутствует — прогон после пуша Alex)
[x] `doc/file_structure.md` обновлён.
[x] Коммит создан, hash указан в логе.
