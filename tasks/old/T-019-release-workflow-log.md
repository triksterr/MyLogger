# T-019-release-workflow — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив (тестовый релиз на GitHub — после пуша/тега Alex)

## Контроль
[x] Тесты/проверки выполнены локально (117/117 Debug/Release ранее)
[x] Критерии готовности выполнены (кроме тестового прогона на GitHub — после пуша Alex)
[x] Коммит: `393d9db`
[x] `doc/file_structure.md` обновлён
Проверил: -

## Примечания
- Создан `.github/workflows/release.yml` по образцу `BriefMaker/.github/workflows/release.yaml`: триггер `push` тегов `v*`; job `build-windows` на `windows-latest`: checkout, `scripts\configure.bat Release`, `scripts\build.bat Release`, `scripts\test.bat Release`, копирование `build/Release/MyLogger.exe` → `release-assets/MyLogger-win-x64.exe`, `actions/upload-artifact@v4`; job `release` на `ubuntu-latest` с `permissions: contents: write`: `actions/download-artifact@v4`, `softprops/action-gh-release@v2` (`files: artifacts/*`, `generate_release_notes: true`).
- YAML-парсер в окружении недоступен — синтаксис проверен структурно/визуально по образцу; проверка — после пуша и тега `v*` (Alex).
- Remote не настроен; пуш/теги не выполнялись (запрещено без разрешения Alex).

## Журнал
2026-12-26 07:32, сессия 1
Сделано: создан `.github/workflows/release.yml`; обновлена структура проекта.
Файлы:
созданы: `.github/workflows/release.yml`
изменены: `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/T-019-release-workflow.md`, `tasks/T-019-release-workflow-log.md`, `tasks/!TODO.md`
Решения: использовать существующие `scripts/*.bat`, артефакт `MyLogger-win-x64.exe`, release notes автоматически.
Отступления от ТЗ: нет.
Открытые вопросы: тестовый прогон на GitHub после пуша/тега (Alex).
Предложение следующего шага: ревью/приёмка T-027, T-017, T-018, T-019; затем возврат к T-015 (версия 1.1.0).

2026-12-26 07:40, сессия 2
Сделано: задача принята `[x]` и перенесена в архив (`tasks/old/`); активная задача — `-`.
Файлы: изменены `tasks/!TODO.md`; перемещены `tasks/T-019-release-workflow.md` → `tasks/old/`, `tasks/T-019-release-workflow-log.md` → `tasks/old/`.
Решения: архив без ссылок.
Отступления от ТЗ: нет.
Открытые вопросы: тестовый прогон на GitHub после пуша/тега Alex.
Предложение следующего шага: возврат к T-015 (версия 1.1.0).
