# T-017-ci-build-tests — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив (прогон на GitHub — после пуша Alex)

## Контроль
[x] Тесты пройдены локально (117/117, Debug и Release)
[x] Критерии готовности выполнены (кроме прогона на GitHub — после пуша Alex)
[x] Коммит: `7bbc9b7`
[x] `doc/file_structure.md` обновлён
Проверил: -

## Примечания
- Создан `.github/workflows/ci.yml`: триггеры `push`, `pull_request`, `workflow_dispatch`; job `build-and-test` на `windows-latest`, матрица `Debug`/`Release`; шаги: checkout, кэш `build/_deps` (GoogleTest FetchContent), `scripts\configure.bat`, `scripts\build.bat`, `scripts\test.bat`.
- Локальный YAML-парсер (PyYAML/`ConvertFrom-Yaml`/`js-yaml`) в окружении недоступен — синтаксис проверен структурно/визуально; полноценная проверка — при первом запуске на GitHub после пуша.
- Локальные сборка и тесты после изменений не требуются (изменён только workflow), ранее зелёные: 117/117 Debug/Release.

## Журнал
2026-12-26 07:35, сессия 1
Сделано: создан `.github/workflows/ci.yml`; обновлена структура проекта.
Команды:
Проверка YAML: PyYAML/`ConvertFrom-Yaml`/`js-yaml` недоступны (синтаксис проверен вручную)
`doc/!fs.bat` → структура обновлена
Файлы:
созданы: `.github/workflows/ci.yml`
изменены: `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/T-017-ci-build-tests-log.md`
Решения: использовать существующие `scripts/*.bat`; кэшировать `build/_deps`.
Отступления от ТЗ: нет.
Открытые вопросы: прогон workflow на GitHub после пуша (Alex).
Предложение следующего шага: T-018 (README по текущему состоянию).

2026-12-26 07:40, сессия 2
Сделано: задача принята `[x]` и перенесена в архив (`tasks/old/`); активная задача — `-`.
Файлы: изменены `tasks/!TODO.md`; перемещены `tasks/T-017-ci-build-tests.md` → `tasks/old/`, `tasks/T-017-ci-build-tests-log.md` → `tasks/old/`.
Решения: архив без ссылок.
Отступления от ТЗ: нет.
Открытые вопросы: прогон workflow на GitHub после пуша Alex.
Предложение следующего шага: возврат к T-015 (версия 1.1.0).

2026-12-26, сессия 3 (после пуша на GitHub)
Сделано: CI workflow проверен на GitHub после пуша: первый запуск упал на `scripts\configure.bat` — `windows-latest` указывает на `windows-2025-vs2026` (VS 2026), а скрипт использует генератор `Visual Studio 17 2022`. Исправлено (`b5eac46`): `ci.yml` и `release.yml` переведены на `runs-on: windows-2022` (там VS 2022 Enterprise 17.14), README обновлён. После пуша исправления CI (`Build and Test`) зелёный для Debug и Release.
Файлы: изменены `.github/workflows/ci.yml`, `.github/workflows/release.yml`, `README.md`, `tasks/old/T-017-ci-build-tests-log.md`
Решения: использовать `windows-2022` для генератора `Visual Studio 17 2022`.
Отступления от ТЗ: нет.
Открытые вопросы: проверить release workflow тегом `v*` (T-019).
Предложение следующего шага: проверить release workflow тегом; затем T-016.

2026-12-26, сессия 4
Сделано: после обновления actions на Node 24 осталось предупреждение по `actions/cache@v4`; обновлено до `actions/cache@v6` (проверено по `action.yml` — `node24`) — `da379d7`.
Файлы: изменены `.github/workflows/ci.yml`, `tasks/old/T-017-ci-build-tests-log.md`.
Решения: использовать `actions/cache@v6`.
Отступления от ТЗ: нет.
Открытые вопросы: предупреждения должны исчезнуть при следующем запуске CI после пуша.
Предложение следующего шага: T-016-open-log-file.
