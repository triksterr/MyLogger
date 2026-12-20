# Реестр задач

## Правила:
- Единица работы — одна задача. У каждой два файла в `tasks/`: постановка (`T-NNN-имя.md`) и лог (`T-NNN-имя-log.md`).
- В работе одновременно одна задача (WIP = 1).
- «Готово» (`[x]`) ставится только человеком после прохождения тестов и контроля.
- Статус и приоритет хранятся только в этом реестре.
- Дата и время — в файлах задачи и лога, не в реестре.
- Задачи добавляются по мере возникновения; зависимости — в поле «зависит».
- Возврат принятой задачи в работу — через статус `[!] требует доработки`.
- Готовые задачи, вышедшие из активного контекста, переносятся в `## Архив`, их файлы — в `tasks/old/`.
- Создание задач: человек свободно; LLM — только с разрешения человека.
- В разделе `## Реестр` под каждой задачей указываются пары ссылок на её файлы (`T-NNN-slug.md` и `T-NNN-slug-log.md`): `file://<абсолютный_путь>` для Notepad++ и `//link:<абсолютный_путь>` для Comment Links в Visual Studio 2022. В разделах `## Долгосрочные идеи (P3)` и `## Архив` ссылки не указываются.
- При переносе файлов задачи в `tasks/old/` пути ссылок обновляются на `tasks\old\...`, если задача остаётся в `## Реестр`; при переносе в `## Архив` ссылки удаляются.
- Коммиты: атомарные, после зелёной сборки и тестов; сообщение краткое и понятное; hash коммита указывается в логе задачи.
- Завершение задач и перенос в архив — только с разрешения человека.
- Правки реестра вносятся только с подтверждения человека.

## Статусы:
| Маркер | Статус | Смысл |
|---|---|---|
| `[ ]` | очередь | сформулирована, не начата |
| `[>]` | в работе | выполняется: пишется код или дизайн |
| `[~]` | тестирование | реализация готова, прогон/доводка тестов |
| `[?]` | ожидает ревью | работа и тесты завершены, ждёт контроля |
| `[x]` | готово | контроль пройден, задача принята (только человеком) |
| `[!]` | требует доработки | возвращена с ревью или после «готово» |
| `[-]` | отложено | сознательно отложена |
| `[b]` | блокировка | нельзя продолжать по внешней причине |
| `[c]` | отменена | исключена из списка за ненадобностью |

Приоритеты:
`P0` — критический (блокирует дальнейшую работу)
`P1` — высокий
`P2` — средний
`P3` — низкий

---

Активная задача: T-002-log-formatter

## Реестр
[x] T-001-block-buffer | P1 | Буфер текстового блока (BlockBuffer) и unit-тесты | зависит: - | тест: +
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-001-block-buffer.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-001-block-buffer.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-001-block-buffer-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-001-block-buffer-log.md
[?] T-002-log-formatter | P1 | Форматирование лога, временные метки и UTF-8/CRLF/BOM | зависит: - | тест: +
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-002-log-formatter.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-002-log-formatter.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-002-log-formatter-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-002-log-formatter-log.md
[ ] T-003-log-path | P1 | Путь к файлу лога и санитизация имени пользователя | зависит: - | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-003-log-path.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-003-log-path.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-003-log-path-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-003-log-path-log.md
[ ] T-004-log-file | P1 | Файловый писатель лога (append, шапка, BOM, flush) | зависит: T-002, T-003 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-004-log-file.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-004-log-file.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-004-log-file-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-004-log-file-log.md
[ ] T-005-event-queue | P1 | Неблокирующая SPSC-очередь событий | зависит: - | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-005-event-queue.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-005-event-queue.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-005-event-queue-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-005-event-queue-log.md
[ ] T-006-writer-core | P1 | Логика блоков писателя (5 с по событиям с данными, Enter/Tab) | зависит: T-001, T-002 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-006-writer-core.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-006-writer-core.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-006-writer-core-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-006-writer-core-log.md
[ ] T-007-writer-thread | P1 | Поток-писатель и его остановка/join | зависит: T-004, T-005, T-006 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-007-writer-thread.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-007-writer-thread.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-007-writer-thread-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-007-writer-thread-log.md
[ ] T-008-key-converter | P1 | Конвертер клавиш в печатаемый текст (раскладка, AltGr, dead keys) | зависит: - | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-008-key-converter.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-008-key-converter.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-008-key-converter-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-008-key-converter-log.md
[ ] T-009-keyboard-hook | P1 | Минимальный LL-хук: POD-события в очередь, состояние клавиатуры | зависит: T-005, T-008 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-009-keyboard-hook.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-009-keyboard-hook.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-009-keyboard-hook-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-009-keyboard-hook-log.md
[ ] T-010-clipboard-monitor | P1 | Событийный монитор буфера обмена (Unicode/CF_TEXT/файлы) | зависит: - | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-010-clipboard-monitor.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-010-clipboard-monitor.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-010-clipboard-monitor-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-010-clipboard-monitor-log.md
[ ] T-011-resources | P1 | Ресурсы приложения: манифест comctl32 v6, версия 1.0.0, иконка-заглушка | зависит: - | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-011-resources.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-011-resources.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-011-resources-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-011-resources-log.md
[ ] T-012-app-lifecycle | P1 | WinMain, скрытое окно, single instance, TaskDialog, жизненный цикл | зависит: T-011 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-012-app-lifecycle.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-012-app-lifecycle.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-012-app-lifecycle-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-012-app-lifecycle-log.md
[ ] T-013-tray-icon | P1 | Иконка в трее, меню Open file/Exit, двойной клик, TaskbarCreated | зависит: T-011, T-012 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-013-tray-icon.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-013-tray-icon.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-013-tray-icon-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-013-tray-icon-log.md
[ ] T-014-integrate-pipeline | P1 | Интеграция пайплайна: хук → очередь → писатель → лог; буфер → очередь | зависит: T-007, T-009, T-010, T-012 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-014-integrate-pipeline.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-014-integrate-pipeline.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-014-integrate-pipeline-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-014-integrate-pipeline-log.md
[ ] T-015-password-protection | P2 | Best-effort защита паролей (ES_PASSWORD, форматы исключения буфера) | зависит: T-010, T-014 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-015-password-protection.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-015-password-protection.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-015-password-protection-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-015-password-protection-log.md
[ ] T-016-open-log-file | P2 | Открытие лога в редакторе по умолчанию + безопасная попытка Ctrl+End | зависит: T-013, T-014 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-016-open-log-file.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-016-open-log-file.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-016-open-log-file-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-016-open-log-file-log.md
[ ] T-017-ci-build-tests | P2 | GitHub Actions: сборка и тесты (windows-latest) | зависит: T-014 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests-log.md
[ ] T-018-readme | P2 | Переписать README (возможности, формат, сборка, ограничения) | зависит: T-015, T-016 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme-log.md
[ ] T-019-release-workflow | P2 | GitHub Actions: автоматический релиз по тегам v* (как в BriefMaker) | зависит: T-017, T-018 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow-log.md

## Долгосрочные идеи (P3)
[ ] T-020-win7-verify | P3 | Проверка работы и сборки на Windows 7 SP1 (ВМ) | зависит: T-019 | тест: - | создана: 2026-12-20
[ ] T-021-installer-autostart | P3 | Установщик и запрос добавления в автозапуск | зависит: T-019 | тест: - | создана: 2026-12-20
[ ] T-022-log-backup-pair | P3 | Опциональная пара основной/бэкап файл лога | зависит: T-019 | тест: - | создана: 2026-12-20

## Архив
<!-- [статус] T-NNN-slug | P# | Название | зависит: [...] | тест: +/- -->
