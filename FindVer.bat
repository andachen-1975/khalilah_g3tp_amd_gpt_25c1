REM @echo off
cd Code
cd Oem
cd %1

findstr "const.*OEM_VERSION_RODATA.*unsigned.*char.*CustomerRev.*=" OEM_Ver.c >CustomerRev.txt
for /f "delims=;" %%a in (CustomerRev.txt) do (
  REM echo %%a
  set var0=%%a
  REM echo %var0%
  )
findstr "const.*OEM_VERSION_RODATA.*unsigned.*char.*QuantaModelName.*=" OEM_Ver.c >ModelName.txt
for /f "delims== tokens=2" %%a in (ModelName.txt) do (
  REM echo %%a
  set var2=%%a
  )
for /f "delims="" tokens=1" %%a in (%var2%) do (
  REM echo %%a
  set var3=%%a
  )

REM set xxx=%%���n���ťզb%�e��
set EC_VER1=_%var0:~-7,6%
set EC_MODEL=%var3:~0,4%

REM echo %EC_VER1%
REM echo %EC_MODEL%

REM set EC_VER=%EC_MODEL%%EC_VER1%
set EC_VER=%EC_MODEL%_EC%EC_VER1%

REM echo %EC_VER%
DEL CustomerRev.txt
DEL ModelName.txt
cd ..
cd ..
cd ..
REM @echo on