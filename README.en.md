# MyLogger

[Русский](README.md) | **English**

[![CI](https://github.com/triksterr/MyLogger/actions/workflows/ci.yml/badge.svg)](https://github.com/triksterr/MyLogger/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/triksterr/MyLogger)](https://github.com/triksterr/MyLogger/releases)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**MyLogger 1.2.0** is a Windows GUI application (no console) that logs text typed on the keyboard and clipboard changes to a local file in the user's Documents folder.

## Why this exists

When an application hangs or crashes, when the system reboots, or when power is lost, typed text that has not been saved yet is often lost for good. MyLogger is similar to the diary feature in Punto Switcher: it keeps a local log of typed text and clipboard contents so that you can review and recover what you typed after a failure.

The active text block is flushed to disk when the block is finished (5 seconds of idle time after the last data event), when `Keyboard` is unchecked, when the clipboard changes, when the log is opened (`Open file`), and on normal exit (`Exit`).

## Features

- **Input capture**: global low-level hooks `WH_KEYBOARD_LL` and `WH_MOUSE_LL`; only printable text is logged, respecting the current keyboard layout and state (`Shift`/`CapsLock`, `NumLock`/`ScrollLock`).
- **Text blocks**: the active text block closes 5 seconds after the last data event (character, `Enter`/`Shift+Enter`, `Tab`, separator). The block timestamp is the time of its first character.
- **Control keys**:
  - `Enter` and `Shift+Enter` insert a line break inside the block; `Tab` inserts `\t`;
  - physical `Backspace` and `Delete` are ignored;
  - navigation keys (`← → ↑ ↓`, `Home`, `End`, `PageUp`, `PageDown`) and mouse button clicks (LMB/RMB/MMB/X buttons; movement and wheel are ignored) act as separators and add a line break only when a non-empty block is active;
  - consecutive separators and line breaks collapse into one; leading/trailing line breaks are trimmed; newline-only blocks are not written;
  - shortcut combinations (`Ctrl`/`Alt`/`Win` + key, `Shift+Tab`, `Shift` + navigation, `Shift`/`Ctrl`/`Alt`/`Win` + click, etc.) are ignored. Exceptions: `AltGr` (when the layout produces `Ctrl+Alt` characters) and `Shift+Enter` (treated as `Enter`).
- **Secret protection (best-effort)**:
  - typing in standard password fields (`ES_PASSWORD`) is not logged; entering such a field closes the active text block;
  - clipboard content with `ExcludeClipboardContentFromMonitorProcessing` or `CanIncludeInClipboardHistory == 0` is not logged;
  - secret protection can be completely disabled for the current run with the `-no-secret` command-line switch (not persisted): password fields and excluded clipboard content are then logged as usual.
- **Clipboard**: event-driven monitoring (`AddClipboardFormatListener`):
  - text (`CF_UNICODETEXT`, fallback `CF_TEXT` converted to Unicode/UTF-8);
  - copied files (`CF_HDROP`) — each file on a separate line `[file] <full path>`;
  - empty text and images without textual names are ignored;
  - deduplication: each block is compared with the last 10 clipboard blocks of the current session (in memory, after normalizing line endings to CRLF); a repeat after eviction from the 10-block window is logged again;
  - every clipboard block is separate and has its own timestamp; the active text block is force-closed before it;
  - clipboard and keyboard events go through the same writer queue in chronological order.
- **Caramba Switcher and other layout switchers (best-effort)**: automatic layout-switch corrections are accounted for — injected `Backspace` removes characters from the active block, injected Unicode characters (`VK_PACKET`) are appended, so the log keeps the final corrected text. Other synthetic input is ignored.
- **Tray icon**: tooltip `MyLogger 1.2.0`, context menu:
  - `Open file` — flushes the active text block and the log file to disk (`flush`) and opens the file in the default `.txt` editor (`ShellExecuteExW`: best-effort `openreadonly`, fallback `open`); then best-effort scrolls to the end (`Ctrl+End` is sent only to the editor process window showing the log file);
  - `Keyboard` (checkbox) — unchecking immediately flushes the active text block and stops keyboard/mouse input capture; re-checking starts a new block;
  - `Clipboard` (checkbox) — unchecking ignores clipboard updates without affecting the active text block; re-checking logs the next clipboard change;
  - `Exit` — clean shutdown with the active block flushed.
  - Double-clicking the icon works like `Open file`. Checkbox state is session-only and not persisted.
  - The icon is restored after Explorer restarts (`TaskbarCreated`).
- **Single instance**: local named mutex `Local\MyLogger`; a second instance silently exits with code 0.
- **Startup dialog**: soundless `TaskDialog` (EN + RU) titled `MyLogger 1.2.0` with the log file path and `OK` / `Exit` buttons; `Exit`/Esc/close exits without installing hooks or writing to the log.
- **Error handling**: fatal errors (log open/write, hooks, window, writer thread, tray, `GetMessage == -1`, unhandled exception) show an English `MessageBox` in the UI thread, clean up resources and exit with a non-zero code; a non-critical `AddClipboardFormatListener` failure shows a warning, disables the `Clipboard` channel and keeps keyboard logging running. Writer errors are delivered to the UI thread via `PostMessage`.

## Log format

File: `%USERPROFILE%\Documents\<UserName>_keylog.txt` (the user name is sanitized).

- UTF-8 with BOM, CRLF line endings.
- The file is always opened in append mode.
- BOM and header are written only for a new/empty file (0 bytes or a file containing only the BOM); existing data is never overwritten and the header is not added again.
- Blocks are separated by a blank line; text and clipboard blocks share the same format:

```
MyLogger 1.2.0
File created: 26.12.2026 12:00:00

26.12.2026 12:00:05
Hello, world!

26.12.2026 12:00:10
[file] C:\Temp\example.txt
```

- A text block timestamp is the time of its first character; a clipboard block timestamp is the time of the clipboard change.
- Line breaks (CRLF) and tabs inside a block are preserved.

## Build and run

Requirements:
- Windows 10/11 x64 (Windows 7 SP1+ compatibility is a desired goal, not guaranteed);
- Visual Studio 2022 with the C++ desktop workload (MSVC, x64) and CMake 3.21+;
- internet access on first configure: GoogleTest is fetched via CMake `FetchContent`.

Commands (from the repository root):

```bat
scripts\configure.bat Debug
scripts\build.bat Debug
scripts\test.bat Debug
```

Use `Release` instead of `Debug` for a release build.

- `configure.bat` — CMake configure (Visual Studio 17 2022, x64, `MYLOGGER_BUILD_TESTS=ON`);
- `build.bat` — build (`build\Debug\MyLogger.exe` / `build\Release\MyLogger.exe`);
- `test.bat` — build and run tests (GoogleTest via CTest);
- command logs — in `build\logs\`.

The application is built as a Windows GUI executable (`WIN32`). `CMakePresets.json` (`vs2022-x64`, `debug`, `release`) is also available.

Run:

```bat
MyLogger.exe
MyLogger.exe -no-secret
```

`-no-secret` disables all secret protection for the current run (password fields and excluded clipboard content are logged as usual).

## CI and releases

- `.github/workflows/ci.yml` — Debug/Release build and tests on `windows-2022` (Visual Studio 2022) on `push`, `pull_request` and manual runs.
- `.github/workflows/release.yml` — Release build, tests, SHA-256 and a GitHub Release with the `MyLogger-win-x64.exe` asset and a VirusTotal link on `v*` tags.

## Limitations and known issues (current state 1.2.0)

- **Secret protection** is best-effort: standard `ES_PASSWORD` fields and clipboard exclusion formats (`ExcludeClipboardContentFromMonitorProcessing`, `CanIncludeInClipboardHistory == 0`); browsers, Electron, UWP, protected/elevated windows, secure desktop and password managers that do not set the relevant format are not guaranteed. `-no-secret` fully disables secret protection for the current run (everything is logged as usual).
- **Opening the log (`Open file`)** is best-effort: `openreadonly` is not supported by all editors (e.g., Notepad++ opens the file with the regular `open` verb); scrolling to the end (`Ctrl+End`) depends on the editor's behavior and settings and is sent only when the foreground window belongs to the editor process showing the log file; on uncertainty/timeout the file is simply opened without scrolling.
- **Text reconstruction**: the log reflects the sequence of typed characters, not the final contents of input fields. Physical `Backspace`/`Delete` are ignored; selection/replacement, Undo/Redo, IME and autocomplete may cause differences from the screen.
- **Caramba Switcher and similar tools** are best-effort: injected `Backspace` and Unicode characters (`VK_PACKET`) are handled; corrections performed via clipboard paste or other mechanisms may not be reflected as a replacement.
- **Images** without textual information are not logged; image files copied in Explorer are logged as `[file] <path>`.
- **`AltGr`**: support is implemented, but no AltGr layout was available in the test environment, so manual verification was not performed.
- **External modification/deletion of the log file** while the app is running is not monitored: the file is held open; external deletion/rename is usually blocked by the OS or writes go to the old handle; external truncation/modification may corrupt the log. Tracking is deferred to T-026.
- **Focus in protected/elevated windows, secure desktop, UAC** and applications with custom input handling (browsers, Electron, UWP) may be subject to limitations; no guarantees for all applications.
- **Windows 7 SP1+** compatibility is a desired goal, not guaranteed.

## Privacy and security

- The application writes in plain text everything you type and copy to the clipboard, including passwords and other sensitive data, unless secret protection catches it (best-effort) or `-no-secret` disables protection.
- The log is stored locally at `Documents\<UserName>_keylog.txt`; the application does not send data over the network.
- Protect the log file with OS tools (permissions, disk encryption) and do not run the application on shared/foreign computers without the user's consent.

## Antivirus checks

VirusTotal reports for release files are maintained in [doc/antivirus.md](doc/antivirus.md) (in Russian).

For release `v1.2.0` (`MyLogger-win-x64.exe`):
- SHA-256: `4481ad46615d8ee852e21441ec2dd3ee80b593dec5ca7b781028ce1f43450f99`
- VirusTotal: not checked yet

For release `v1.1.0` (`MyLogger-win-x64.exe`):
- SHA-256: `f5a75e265eeb62338dcfb55fb31fd56201d565822657399f782df515d7deb673`
- VirusTotal: [file report](https://www.virustotal.com/gui/file/f5a75e265eeb62338dcfb55fb31fd56201d565822657399f782df515d7deb673/detection)

At the time of checking, VirusTotal flagged only Kaspersky (a likely heuristic false positive caused by keyboard hooking and clipboard monitoring; the source code is open and the build is reproducible from the repository).

## License

MIT License, Copyright (c) 2026 Alex Woolf. See [LICENSE](LICENSE).
