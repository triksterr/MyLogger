# T-019-release-workflow — GitHub Actions: автоматический релиз по тегам v* (как в BriefMaker)

Создана: 2026-12-20 13:47
Изменена: 2026-12-26 07:40
Фаза/этап: Рефакторинг, P2

## Цель
Настроить автоматическую генерацию релизов GitHub Actions по тегам `v*` по образцу `BriefMaker`: сборка Release, тесты, артефакт `MyLogger-win-x64.exe`, GitHub Release с автоматическими release notes.

## Область (scope)
Создавать/изменять: `.github/workflows/release.yml`.
**Не трогать!**: файлы с `READONLY!`/«ТОЛЬКО ДЛЯ ЧТЕНИЯ!» в заголовке или `[RO]` в `doc/file_structure.md`, а также `scripts/`, `utils/`, `tasks/!TODO.md`, шаблоны `tasks/_*-template.md`, файлы других задач.

## Контекст и ссылки
Спецификация: `doc/Requirements.md` §10.
Образец: `C:\Users\Alex\Documents\prog\BriefMaker\.github\workflows\release.yaml`.

Выдержки из спецификации (дословно):
§10: CI: GitHub Actions — сборка и тесты на Windows; автоматическая генерация релизов по тегам `v*` по образцу `BriefMaker` (`softprops/action-gh-release`, генерация release notes).

Зависит от: T-017, T-018
Блокирует: T-020, T-021, T-022

## Рабочий цикл
Перед написанием прочитать `doc/Requirements.md` §10, `.github/workflows/ci.yml` и `BriefMaker/.github/workflows/release.yaml`.
Учесть, что сборка идёт на `windows-latest`; артефакт — `MyLogger-win-x64.exe`; релиз создаётся по тегу `v*`.

## Тесты
- Проверка синтаксиса YAML и логики workflow.
- После появления remote: пуш тега `v1.0.0` (или тестового тега) создаёт GitHub Release с артефактом и release notes; тесты пройдены до релиза.

## Результат
`.github/workflows/release.yml`.

## Критерии готовности (Definition of Done)
[x] Workflow соответствует образцу BriefMaker и требованиям §10.
[x] Синтаксис проверен; при наличии remote — тестовый релиз/прогон зафиксирован в логе. (remote отсутствует — после пуша Alex)
[x] Коммит создан, hash указан в логе.
