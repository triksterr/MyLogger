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

Активная задача: T-019-release-workflow

## Реестр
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
[?] T-017-ci-build-tests | P2 | GitHub Actions: сборка и тесты (windows-latest) | зависит: T-014 | тест: +
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-017-ci-build-tests-log.md
[?] T-018-readme | P2 | Переписать README (возможности, формат, сборка, ограничения) | зависит: T-015, T-016 | тест: +
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-018-readme-log.md
[>] T-019-release-workflow | P2 | GitHub Actions: автоматический релиз по тегам v* (как в BriefMaker) | зависит: T-017, T-018 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-019-release-workflow-log.md
[ ] T-026-log-file-control | P3 | Контроль внешнего изменения/удаления файла лога (обнаружение и переоткрытие, best-effort) | зависит: T-014 | тест: -
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-026-log-file-control.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-026-log-file-control.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-026-log-file-control-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-026-log-file-control-log.md
[?] T-027-github-hygiene | P1 | Гигиена репозитория для GitHub: .gitignore, LICENSE (MIT), tests/manual_tests.md | зависит: - | тест: +
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-027-github-hygiene.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-027-github-hygiene.md
file://C:\Users\Alex\Documents\prog\mylogger\tasks\T-027-github-hygiene-log.md
//link:C:\Users\Alex\Documents\prog\mylogger\tasks\T-027-github-hygiene-log.md

## Долгосрочные идеи (P3)
[ ] T-020-win7-verify | P3 | Проверка работы и сборки на Windows 7 SP1 (ВМ) | зависит: T-019 | тест: - | создана: 2026-12-20
[ ] T-021-installer-autostart | P3 | Установщик и запрос добавления в автозапуск | зависит: T-019 | тест: - | создана: 2026-12-20
[ ] T-022-log-backup-pair | P3 | Опциональная пара основной/бэкап файл лога | зависит: T-019 | тест: - | создана: 2026-12-20

## Архив
T-001-block-buffer | P1 | Буфер текстового блока (BlockBuffer) и unit-тесты | выполнена: 2026-12-20
T-002-log-formatter | P1 | Форматирование лога, временные метки и UTF-8/CRLF/BOM | выполнена: 2026-12-20
T-003-log-path | P1 | Путь к файлу лога и санитизация имени пользователя | выполнена: 2026-12-20
T-004-log-file | P1 | Файловый писатель лога (append, шапка, BOM, flush) | выполнена: 2026-12-20
T-005-event-queue | P1 | Неблокирующая SPSC-очередь событий | выполнена: 2026-12-20
T-006-writer-core | P1 | Логика блоков писателя (5 с, Enter/Tab, разделители новых строк) | выполнена: 2026-12-25
T-007-writer-thread | P1 | Поток-писатель и его остановка/join | выполнена: 2026-12-25
T-008-key-converter | P1 | Конвертер клавиш в печатаемый текст и разделители (раскладка, AltGr, dead keys, служебные комбинации) | выполнена: 2026-12-25
T-009-keyboard-hook | P1 | Минимальные LL-хуки клавиатуры и мыши: POD-события в очередь, состояние клавиатуры | выполнена: 2026-12-25
T-010-clipboard-monitor | P1 | Событийный монитор буфера обмена и дедупликация последних 10 блоков (Unicode/CF_TEXT/файлы) | выполнена: 2026-12-25
T-011-resources | P1 | Ресурсы приложения: манифест comctl32 v6, версия 1.0.0, иконка-заглушка | выполнена: 2026-12-25
T-012-app-lifecycle | P1 | WinMain, скрытое окно, single instance, TaskDialog, жизненный цикл | выполнена: 2026-12-25
T-013-tray-icon | P1 | Иконка в трее, чекбоксы Keyboard/Clipboard, Open file/Exit, двойной клик, TaskbarCreated | выполнена: 2026-12-25
T-014-integrate-pipeline | P1 | Интеграция пайплайна: хук → очередь → писатель → лог; буфер → очередь | выполнена: 2026-12-25
T-024-caramba-switcher | P1 | Учёт Caramba Switcher: правки раскладки (Backspace/Delete и синтетический повторный ввод) в LL-хуке | выполнена: 2026-12-25
T-025-manual-test-fixes | P1 | Исправления по ручным тестам: Shift+Enter, переводы строк, синхронизация Shift/CapsLock, служебные комбинации | выполнена: 2026-12-26
T-023-pvs-fixes | P2 | Исправление замечаний PVS-Studio по собственному коду (V565, V809, V802, V1048) | выполнена: 2026-12-25

