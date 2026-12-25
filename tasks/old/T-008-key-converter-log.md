# T-008-key-converter — Лог выполнения

## Состояние
готова; принята Alex; перенесена в архив

## Контроль
[x] Тесты пройдены (80/80, Debug и Release)
[x] Критерии готовности выполнены
[x] Коммит: `5e2ea73` (основной коммит задачи; лог — `f8dab25`)
[x] `doc/file_structure.md` обновлён
Проверил: Alex (2026-12-25)

## Примечания
- `classifyKey()` — чистая классификация без WinAPI: `Enter`, `Tab`, навигационные клавиши (стрелки/Home/End/PgUp/PgDn) → `Separator`; Backspace/Del/Insert/F-клавиши/Escape/Caps/Num/Scroll/Apps/модификаторы → `Ignore`.
- Служебные комбинации полностью игнорируются: любые сочетания с Ctrl/Alt/Win (кроме пары Ctrl+Alt как кандидата AltGr), Shift+Enter/Tab/навигация; клики мыши с зажатыми Ctrl/Alt/Shift/Win → `Ignore`.
- `KeyConverter::translate()` для `Printable` вызывает `ToUnicodeEx` с переданными `HKL` и сконструированным состоянием (Shift/Ctrl/Alt/Caps/Num/Scroll); управляющие символы (`< 0x20`, `0x7F`) отбрасываются; при `count <= 0` (включая dead key `-1`) возвращается `Ignore`.
- `HKL == 0` использует раскладку текущего потока как fallback.
- `KeyTranslator`-совместимость: `KeyConverter::translate` подключается к `LogWriter` через лямбду/`std::function` в T-014.
- Прототип ToUnicodeEx (Python ctypes, внешний временный скрипт, не в репозитории):
  - установленные раскладки: `0x409` (en-US), `0x419` (ru-RU);
  - EN: `VK_A` → `a` (0x61), Shift+A → `A` (0x41), Caps+A → `A`;
  - RU: `VK_A` → `ф` (0x444), Shift+A → `Ф` (0x424);
  - US Ctrl+C → управляющий символ 0x03 (у нас отсекается классификатором/фильтром);
  - US Ctrl+Alt+E → 0 (нет символа → Ignore);
  - DE (00000407) Ctrl+Alt+Q → `@` (0x40) — AltGr-символы работают;
  - US-International (00020409): VK_OEM_6 (0xDE) → `-1` (dead key), затем `E` → `é` (0xE9); VK_OEM_5? (0xC0) → `-1`, затем `E` → `è` (0xE8) — dead-key композиция в одном потоке работает.
- Ручные сценарии в реальном приложении (RU/EN, Shift/Caps/NumLock, AltGr, dead keys, Ctrl+C/V, Alt+Tab, Shift+стрелки, Ctrl+Home/End, Ctrl+Enter/Tab) — проверить при интеграции T-014 и отметить в её логе.

## Журнал
2026-12-25 10:00, сессия 1
Сделано: реализованы `KeyConverter.h/.cpp`, добавлены 11 GoogleTest-кейсов (классификация, служебные комбинации, мышь, ToUnicodeEx на текущей раскладке, пробел), подключено в CMake; обновлены `doc/file_structure.md` и брифы; выполнен прототип ToUnicodeEx для раскладок EN/RU/DE/US-International.
Команды:
`scripts/build.bat Debug` → `EXIT=0` (предупреждений /W4 нет)
`scripts/test.bat Debug` → `EXIT=0` (80/80 тестов)
`scripts/build.bat Release` → `EXIT=0`
`scripts/test.bat Release` → `EXIT=0` (80/80 тестов)
Файлы:
созданы: `src/KeyConverter.h`, `src/KeyConverter.cpp`, `tests/KeyConverter_test.cpp`
изменены: `CMakeLists.txt`, `doc/file_structure.md`, `doc/file_structure.txt`, `tasks/!TODO.md`, `tasks/T-008-key-converter-log.md`
Решения: битовые маски модификаторов/тоглов (`KeyModifier`, `KeyToggle`); служебные комбинации отсекаются до ToUnicodeEx; Ctrl+Alt допускается как AltGr-кандидат и уточняется по результату ToUnicodeEx; коды < 0x20/0x7F отбрасываются.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: после проверки Alex перейти к `T-009-keyboard-hook`.

2026-12-25 10:04, сессия 2
Сделано: ревью Alex пройдено; задача принята `[x]` и перенесена в архив (`tasks/old/`).
Файлы:
изменены: `tasks/!TODO.md`
перемещены: `tasks/T-008-key-converter.md` → `tasks/old/T-008-key-converter.md`, `tasks/T-008-key-converter-log.md` → `tasks/old/T-008-key-converter-log.md`
Решения: архив без ссылок; активная задача — `T-009-keyboard-hook`.
Отступления от ТЗ: нет.
Открытые вопросы: нет.
Предложение следующего шага: выполнить `T-009-keyboard-hook`.
