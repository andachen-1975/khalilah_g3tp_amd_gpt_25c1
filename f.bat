@echo off
set CD=%~dp0
REM call ..\Tools\Chksum.exe ..\ROM\AMD.bin
call ..\Tools\Chksum.exe ..\ROM\%EC_VER%.bin

date > %EC_VER%_Checksum.txt
time >> %EC_VER%_Checksum.txt
call ..\Tools\Chksum.exe ..\ROM\%EC_VER%.bin >> %EC_VER%_Checksum.txt

copy %EC_VER%_Checksum.txt ..\ROM\
del %EC_VER%_Checksum.txt

pause
@echo on