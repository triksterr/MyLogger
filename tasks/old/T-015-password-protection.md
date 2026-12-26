# T-015-password-protection — Best-effort защита паролей (ES_PASSWORD, форматы исключения буфера)

Создана: 2026-12-20 13:47
Изменена: 2026-12-26 09:45
Фаза/этап: Рефакторинг, P2

## Цель
Реализовать best-effort защиту от логирования паролей: пауза ввода при фокусе в стандартном поле пароля и уважение форматов исключения буфера обмена.

## Область (scope)
Создавать/изменять: `src/PasswordGuard.h`, `src/PasswordGuard.cpp`, `tests/PasswordGuard_test.cpp`, `src/App.h`, `src/App.cpp`, `src/ClipboardMonitor.h`, `src/ClipboardMonitor.cpp`, `src/KeyboardHook.h`, `src/KeyboardHook.cpp`, `src/MouseHook.h`, `src/MouseHook.cpp`, `src/mylogger.cpp`, `tests/ClipboardMonitor_test.cpp`, `tests/KeyboardHook_test.cpp`, `tests/MouseHook_test.cpp`, `doc/Requirements.md`, `README.md`, `CMakeLists.txt`.
**Не трогать!**: файлы с `READONLY!`/«ТОЛЬКО ДЛЯ ЧТЕНИЯ!» в заголовке или `[RO]` в `doc/file_structure.md`, а также `scripts/`, `utils/`, `tasks/!TODO.md`, шаблоны `tasks/_*-template.md`, файлы других задач.

## Контекст и ссылки
Спецификация: `doc/Requirements.md` §6.

Выдержки из спецификации (дословно):
§6: Реализуется best-effort защита (гарантии для всех приложений нет):
  - ввод не логируется, пока фокус находится в стандартном поле пароля (`ES_PASSWORD`); активный текстовый блок закрывается при входе в такое поле и новый блок начинается после выхода из него;
  - для буфера обмена уважаются форматы исключения `ExcludeClipboardContentFromMonitorProcessing` и `CanIncludeInClipboardHistory` (значение 0) через `RegisterClipboardFormatW`.
§6: Ограничения честно указываются в README: браузеры, Electron, UWP, защищённые/elevated-окна и secure desktop не гарантируются.

Дополнение (решение Alex от 2026-12-26):
- защита секретов (и пауза ввода в `ES_PASSWORD`-полях, и игнорирование буфера с форматами исключения) должна отключаться ключом командной строки `-no-secret` на текущий запуск (без сохранения настроек);
- версия при старте T-015 — `1.2.0` (новая возможность, MINOR).

Зависит от: T-010, T-014
Блокирует: T-018

## Рабочий цикл
Перед написанием кода прочитать `doc/Requirements.md` §6 и `ClipboardMonitor.h`, `App.h`.
После добавления файлов обновить `doc/file_structure.md`.

## Тесты
- Чистая проверка срабатывания стиля `ES_PASSWORD` (при возможности покрыть unit-тестом helper).
- Ручная проверка: стандартное поле пароля (например, диалог/тестовое Win32-приложение) — символы не пишутся, активный блок закрывается, после выхода начинается новый блок.
- Ручная проверка буфера: при наличии `ExcludeClipboardContentFromMonitorProcessing` или `CanIncludeInClipboardHistory == 0` содержимое не логируется (можно подготовить тестовое приложение/скрипт).
- Проверить, что ограничения описаны в README (или отмечено, что README будет обновлён в T-018).

## Результат
`src/PasswordGuard.h/.cpp`, интеграция в `App` и `ClipboardMonitor`, тесты, подключение в `CMakeLists.txt`.

## Критерии готовности (Definition of Done)
[x] Фильтр `ES_PASSWORD` и фильтры буфера реализованы.
[x] Ручные сценарии проверены и описаны в логе.
[x] `scripts/build.bat Debug` → `EXIT=0`.
[x] `scripts/test.bat Debug` → `EXIT=0`.
[x] `doc/file_structure.md` обновлён.
[x] Коммит создан, hash указан в логе.
