@echo off
REM Generate BriefMaker briefs for MyLogger into doc/code.
pushd "%~dp0..\.."
call "%~dp0all-briefs.bat" %*
popd
