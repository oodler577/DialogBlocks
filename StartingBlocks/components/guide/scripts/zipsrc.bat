@echo off
rem Zip up a source distribution of GuIDE
set src=c:\projects\StartingBlocks\components\guide
set dest=%src\deliver
if "%src" == "" goto usage
if "%dest" == "" goto usage
echo About to archive GuIDE
echo   From   %src
echo   To     %dest
echo CTRL-C if this is not correct.
pause

erase %dest\guide-src.zip

cd %src
echo Zipping...

zip32 -@ %dest\guide-src.zip < %src\scripts\src.rsp

cd %dest

echo GuIDE source archived.
goto end

:usage
echo GuIDE source distribution.

:end
