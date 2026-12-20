# Текущая файловая структура проекта

Изменения вносятся постоянно в процессе работы.
Метка `[RO]` в комментариях означает readonly: правки только с явного разрешения Alex.
Заголовок файла «ТОЛЬКО ДЛЯ ЧТЕНИЯ» или «READONLY» означает то же самое на уровне файла.
Метки выставляет и снимает Alex или LLM по явному запросу с подтверждением Alex.

C:/Users/Alex/Documents/prog/mylogger
|   .briefmaker.json
|   .gitignore
|   AGENTS.md
|   CMakeLists.txt
|   CMakePresets.json
|   README.md
|   
+---doc
|       !fs.bat
|       analysis_1.md
|       analysis_2.md
|       Coding_rules.md
|       file_structure.md
|       file_structure.txt
|       my.md
|       prj_path.txt
|       TS.md
|       
+---resources
+---scripts
|       build.bat
|       configure.bat
|       test.bat
|       
+---src
|       mylogger.cpp
|       
+---tasks
|   |   !TODO.md
|   |   README.md
|   |   _log-template.md
|   |   _task-template.md
|   |   _todo-template.md
|   |   
|   +---old
+---tests
|       smoke_test.cpp
|       
+---utils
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
                
