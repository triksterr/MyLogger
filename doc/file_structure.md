# Текущая файловая структура проекта

Изменения вносятся постоянно в процессе работы.
Метка `[RO]` в комментариях означает readonly: правки только с явного разрешения Alex.
Также метка для папки распространяется на все содержащиеся в ней файлы, подпапки и файлы в них.
Заголовок файла «ТОЛЬКО ДЛЯ ЧТЕНИЯ» или «READONLY» означает то же самое на уровне файла.
Метки выставляет и снимает Alex или LLM по явному запросу с подтверждением Alex.

C:/Users/Alex/Documents/prog/mylogger
|   .briefmaker.json							# [RO]
|   .gitignore
|   AGENTS.md									# [RO]
|   CMakeLists.txt
|   CMakePresets.json
|   LICENSE
|   prj_path.bat
|   README.en.md
|   README.md									# Стандартное описание проекта
|   _del_log.cmd
|   _MyLogger_Release.exe.lnk
|   _Read_keylog.txt.lnk
|   
+---.github
|   +---workflows
|           ci.yml
|           release.yml
|           
+---doc											# ** Текущая проектная документация
|       !fs.bat									# [RO]
|       analysis_1.md							# [RO]
|       analysis_2.md							# [RO]
|       antivirus.md
|       Coding_rules.md							# [RO]
|       Current_summary.md
|       file_structure.md						# [RO]
|       file_structure.txt						# [RO]
|       my.md									# [RO]
|       prj_path.txt							# [RO]
|       Requirements.md
|       TS.md									# [RO]
|       
+---resources									# ** Файлы ресурсов приложения
|       app.ico
|       app.manifest
|       app.rc
|       app_.ico
|       ico.cdr
|       ico.png
|       ico32.png
|       PNG to ICO Converter - Free Online ICO & Icon Converter.url
|       RCa00732
|       resource.h
|       Резервная_копия_ico.cdr
|       
+---scripts										# ** Скрипты для автоматизации [RO]
|       build.bat
|       configure.bat
|       test.bat
|       
+---src											# ** Файлы исходного кода
|       App.cpp
|       App.h
|       BlockBuffer.cpp
|       BlockBuffer.h
|       ClipboardMonitor.cpp
|       ClipboardMonitor.h
|       EventQueue.h
|       KeyboardHook.cpp
|       KeyboardHook.h
|       KeyConverter.cpp
|       KeyConverter.h
|       LogFile.cpp
|       LogFile.h
|       LogFormatter.cpp
|       LogFormatter.h
|       LogOpener.cpp
|       LogOpener.h
|       LogPath.cpp
|       LogPath.h
|       LogWriter.cpp
|       LogWriter.h
|       MouseHook.cpp
|       MouseHook.h
|       mylogger.cpp
|       PasswordGuard.cpp
|       PasswordGuard.h
|       SingleInstance.cpp
|       SingleInstance.h
|       StartupDialog.cpp
|       StartupDialog.h
|       TrayIcon.cpp
|       TrayIcon.h
|       Utf8.cpp
|       Utf8.h
|       WriterCore.cpp
|       WriterCore.h
|       
+---tasks										# ** Система управления задачами
|   |   !TODO.md
|   |   README.md								# [RO]
|   |   T-020-win7-verify-log.md
|   |   T-020-win7-verify.md
|   |   T-021-installer-autostart-log.md
|   |   T-021-installer-autostart.md
|   |   T-022-log-backup-pair-log.md
|   |   T-022-log-backup-pair.md
|   |   T-026-log-file-control-log.md
|   |   T-026-log-file-control.md
|   |   _log-template.md							# [RO]
|   |   _task-template.md							# [RO]
|   |   _todo-template.md							# [RO]
|   |   
|   +---old
|           T-001-block-buffer-log.md
|           T-001-block-buffer.md
|           T-002-log-formatter-log.md
|           T-002-log-formatter.md
|           T-003-log-path-log.md
|           T-003-log-path.md
|           T-004-log-file-log.md
|           T-004-log-file.md
|           T-005-event-queue-log.md
|           T-005-event-queue.md
|           T-006-writer-core-log.md
|           T-006-writer-core.md
|           T-007-writer-thread-log.md
|           T-007-writer-thread.md
|           T-008-key-converter-log.md
|           T-008-key-converter.md
|           T-009-keyboard-hook-log.md
|           T-009-keyboard-hook.md
|           T-010-clipboard-monitor-log.md
|           T-010-clipboard-monitor.md
|           T-011-resources-log.md
|           T-011-resources.md
|           T-012-app-lifecycle-log.md
|           T-012-app-lifecycle.md
|           T-013-tray-icon-log.md
|           T-013-tray-icon.md
|           T-014-integrate-pipeline-log.md
|           T-014-integrate-pipeline.md
|           T-015-password-protection-log.md
|           T-015-password-protection.md
|           T-016-open-log-file-log.md
|           T-016-open-log-file.md
|           T-017-ci-build-tests-log.md
|           T-017-ci-build-tests.md
|           T-018-readme-log.md
|           T-018-readme.md
|           T-019-release-workflow-log.md
|           T-019-release-workflow.md
|           T-023-pvs-fixes-log.md
|           T-023-pvs-fixes.md
|           T-024-caramba-switcher-log.md
|           T-024-caramba-switcher.md
|           T-025-manual-test-fixes-log.md
|           T-025-manual-test-fixes.md
|           T-027-github-hygiene-log.md
|           T-027-github-hygiene.md
|           T-028-readme-github-log.md
|           T-028-readme-github.md
|           
+---tests											# ** Тесты
|       BlockBuffer_test.cpp
|       ClipboardMonitor_test.cpp
|       EventQueue_test.cpp
|       KeyboardHook_test.cpp
|       KeyConverter_test.cpp
|       LogFile_test.cpp
|       LogFormatter_test.cpp
|       LogOpener_test.cpp
|       LogPath_test.cpp
|       LogWriter_test.cpp
|       manual_tests.md
|       MouseHook_test.cpp
|       PasswordGuard_test.cpp
|       SingleInstance_test.cpp
|       smoke_test.cpp
|       Utf8_test.cpp
|       WriterCore_test.cpp
|       
+---utils											# ** Утилиты для автоматизации  [RO]
    +---briefmaker
    |       !briefs.bat
    |       all-briefs.bat
    |       all-briefs.ps1
    |       BriefMaker.bat
    |       BriefMaker.exe
    |       del-briefs.bat
    |       new-config.bat
    |       README.md
    |       
    +---common
    |       gen_file_structure.cmd
    |       gen_file_structure.md
    |       gen_file_structure.py
    |       make_file_structure.bat
    |       
    +---mass
    |       mass-op.ps1
    |       mass.bat
    |       README.md
    |       
    +---txtEdit
        |   addfile.bat
        |   addline.bat
        |   addtxt.bat
        |   cf.bat
        |   delline.bat
        |   find-line.bat
        |   find-ln.bat
        |   find-pos.bat
        |   getline.bat
        |   insline.bat
        |   inslines.bat
        |   instxt.bat
        |   README.md
        |   replace-m.bat
        |   replace.bat
        |   
        +---awk
        |   |   awk.exe
        |   |   msys-2.0.dll
        |   |   msys-gcc_s-seh-1.dll
        |   |   msys-gmp-10.dll
        |   |   msys-iconv-2.dll
        |   |   msys-intl-8.dll
        |   |   msys-mpfr-6.dll
        |   |   msys-ncursesw6.dll
        |   |   msys-readline8.dll
        |   |   
        |   +---etc
        |   |       nsswitch.conf
        |   |       
        |   +---lib
        |   |       grcat.exe
        |   |       pwcat.exe
        |   |       
        |   +---usr
        |       +---share
        |           +---awk
        |                   assert.awk
        |                   bits2str.awk
        |                   cliff_rand.awk
        |                   ctime.awk
        |                   ftrans.awk
        |                   getopt.awk
        |                   gettime.awk
        |                   group.awk
        |                   have_mpfr.awk
        |                   inplace.awk
        |                   intdiv0.awk
        |                   isnumeric.awk
        |                   join.awk
        |                   libintl.awk
        |                   noassign.awk
        |                   ns_passwd.awk
        |                   ord.awk
        |                   passwd.awk
        |                   processarray.awk
        |                   quicksort.awk
        |                   readable.awk
        |                   readfile.awk
        |                   rewind.awk
        |                   round.awk
        |                   shellquote.awk
        |                   strtonum.awk
        |                   tocsv.awk
        |                   walkarray.awk
        |                   zerofile.awk
        |                   
        +---scrs
                addfile.awk
                addline.awk
                addtxt.awk
                awk-f.bat
                awk.bat
                delline.awk
                find-line.awk
                find-ln.awk
                find-pos.awk
                getline.awk
                insline.awk
                inslines.awk
                instxt.awk
                replace-m.awk
                replace.awk
                
