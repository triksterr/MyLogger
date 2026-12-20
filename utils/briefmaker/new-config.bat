@echo off
REM Run BriefMaker configuration wizard from the project root.
pushd "%~dp0..\.."
call "%~dp0all-briefs.bat" -Interactive %*
popd
