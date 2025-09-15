@echo off

REM ***************************************************************************
REM Setting
REM ***************************************************************************
REM ---------------------------------------------------------------------------
    SET EC_ROM_SIZE=256
    SET SOURCE_BUILD=1

    SET EC_ARCH_TYPE=riscv
    SET TOOLCHAIN_PREFIX_PATH=C:/riscv/gnu-mcu-eclipse/32/riscv-none-gcc
    rem SET TOOLCHAIN_PREFIX_PATH=C:\riscv
    SET TOOLCHAIN_PREFIX=riscv-none-embed
    REM SET TOOLCHAIN_GCC_VERSION=10.1.0
    SET TOOLCHAIN_GCC_VERSION=8.1.0

    path=%TOOLCHAIN_PREFIX_PATH%/bin;.\Tools;.\Tools\NMake;C:\Windows\System32;


REM ***************************************************************************
REM Parameter
REM ***************************************************************************
REM ---------------------------------------------------------------------------
IF  "%1" == ""     	GOTO OPTIONS
IF  "%1" == "?"    	GOTO OPTIONS
IF  "%1" == "/?"   	GOTO OPTIONS

IF  "%1" == "clear"	GOTO clear
IF  "%1" == "CLEAR"	GOTO clear

IF  "%2" == ""	   	GOTO BUILD
IF  "%2" == "+bbk"  GOTO BUILD
IF  "%2" == "+BBK"  GOTO BUILD

IF  "%2" == "all"  	GOTO CleanBuild
IF  "%2" == "ALL"  	GOTO CleanBuild

GOTO OPTIONS

REM ***************************************************************************
REM Clean build
REM ***************************************************************************
:CleanBuild
call style.bat
RMDIR .\misc\Obj /S /Q

REM ***************************************************************************
REM make file
REM ***************************************************************************
:BUILD
del /q .\rom\*.bin
cd code
cd OEM
if not exist %1 goto NotExit
copy .\common\*.c
copy .\common\*.h
copy .\%1\*.c
copy .\%1\*.h

REM ***************************************************************************
REM create build oem folder for debug
REM ***************************************************************************
if not exist oem_temp_all mkdir oem_temp_all
cd oem_temp_all
del /q *.c
del /q *.h
copy ..\*.c
copy ..\*.h
cd ..



cd..
cd..
if not exist .\misc\Map mkdir .\misc\Map
if not exist .\misc\Obj mkdir .\misc\Obj

REM ***************************************************************************
REM Building
REM ***************************************************************************
rem NMAKE ITEEC.mak BUILD_SRC=%SOURCE_BUILD%

rem NMAKE ITEEC.mak BUILD_SRC=%SOURCE_BUILD% TOOLCHAIN_PREFIX=%TOOLCHAIN_PREFIX% TOOLCHAIN_PREFIX_PATH=%TOOLCHAIN_PREFIX_PATH% TOOLCHAIN_GCC_VERSION=%TOOLCHAIN_GCC_VERSION%
make -f ITEEC.mak PRJ=%1 BUILD_SRC=%SOURCE_BUILD% TOOLCHAIN_PREFIX=%TOOLCHAIN_PREFIX% TOOLCHAIN_PREFIX_PATH=%TOOLCHAIN_PREFIX_PATH% TOOLCHAIN_GCC_VERSION=%TOOLCHAIN_GCC_VERSION%


if errorlevel 1 goto errorend
GOTO OK

:: ****************************************************************************
:OK
:: ****************************************************************************
del /q .\code\oem\*.c
del /q .\code\oem\*.h
del /q .\code\oem\common\*.bak
del /q .\code\oem\%1%\*.bak
del /q iteec.adx

FU /SIZE %EC_ROM_SIZE% iteec.bin temp.bin FF

copy .\rom\richtek\RTQ3676AE_ES2_Quanta_AG042_NB_FP8_3_1_1_OPEL_HPT_0909.bin RTQ1.bin
copy .\rom\richtek\RTQ3676AE_ES2_Quanta_AG012_NB_FP8_3_2_1_OPEN_GPT_0909.bin RTQ2.bin
copy .\rom\richtek\RTQ3676AE_ES2_Quanta_AG022_NB_FP8_5_1_1_OPEM_HPT_0909.bin RTQ3.bin

:: add for richtek update.bin , need mapping to ld file
fu /OW temp.bin RTQ1.bin temp.bin 0x39800
fu /OW temp.bin RTQ2.bin temp.bin 0x3B000
fu /OW temp.bin RTQ3.bin temp.bin 0x3C800

:: add for tifu , need mapping to ld file
copy .\rom\ti\20250717_AMD_FP8_66994_Omin3_25C2_MFDPx2_0013_10_08_0000_00.0d.02.e3_HP_GUI_1p41_tfu_bundle_2k.bin TI_2KB.bin
fu /OW temp.bin TI_2KB.bin temp.bin 0x3E000
:: add for tifu

copy temp.bin %1.bin

REM if %EC_ROM_SIZE% == 256			fu /WCS chksum_temp.bin 2000 3F7FD 3F7FE

if %EC_ROM_SIZE% == 512			fu /WCS %1.bin 2000 3EFFD 3EFFE
if %EC_ROM_SIZE% == 256			fu /WCS %1.bin 2000 3EFFD 3EFFE
if %EC_ROM_SIZE% == 128			fu /WCS %1.bin 2000 1F7FD 1F7FE

rem call FindVer.bat %1
rem rename chksum_temp.bin %EC_VER%.bin
EC_CHECKSUM %1.bin

:: ****************************************************************************
:: To merge bbk bin file
:: ****************************************************************************
REM IF  "%2" == "+bbk"  GOTO mergebbk
REM IF  "%2" == "+BBK"  GOTO mergebbk
REM IF  "%3" == "+bbk"  GOTO mergebbk
REM IF  "%3" == "+BBK"  GOTO mergebbk
GOTO :Nomergebbk

:: ****************************************************************************
:: To merge boot code or bbk bin file at 0x800 ~ 0x1FFF 6K bytes
:: and modifying entry point of firmware
:: ****************************************************************************
:mergebbk
REM copy %1.bin bbk_temp.bin
REM fu /ow bbk_temp.bin .\code\bbk\bbk.bin with_bbk.bin 0x800
REM fu /binmodify with_bbk.bin 0x02 0x04
REM del /q bbk_temp.bin

:: ****************************************************************************
:: To caculate word checksum [start ~ end at location ]
:: checksum :           [start] [end] [word checksum location]
:: ****************************************************************************
REM ---------------------------------------------------------------------------
REM fu /wcsarm with_bbk.bin %CheckSum_start% %CheckSum_end% %CheckSum_location%
REM rename with_bbk.bin %1_b.bin

:: ****************************************************************************
:: No merge bbk bin file
:: ****************************************************************************
:Nomergebbk
REM fu /wcsarm %1.bin %CheckSum_start% %CheckSum_end% %CheckSum_location%

del /q iteec.bin
move *.bin .\rom

ECHO    ********************************************************************
ECHO    *    Embedded Controller Firmware Build Process                    *
ECHO    ********************************************************************
ECHO.
ECHO    Making EC bin file successfully !!!
GOTO done

:NotExit
cls
ECHO    ********************************************************************
ECHO    *    Embedded Controller Firmware Build Process                    *
ECHO    ********************************************************************
ECHO.
ECHO    Project folder isn't exit.
cd ..
cd ..
GOTO done


:OPTIONS
cls
ECHO    ********************************************************************
ECHO    *    Embedded Controller Firmware Build Process                    *
ECHO    ********************************************************************
ECHO.
ECHO    USAGE:  build [P1] [P2] [P3]
ECHO                  P1 = The project name of OEM folder. or [clear] [CLEAR]
ECHO                  P2 = [all] [ALL] [+bbk] [+BBK]
ECHO                  P3 = [+bbk] [+BBK]
ECHO.
GOTO done

:clear
call style.bat
del /q .\code\oem\*.c
del /q .\code\oem\*.h
del /q .\code\oem\amd\*.bak
del /q .\code\oem\intel\*.bak
del /q .\code\oem\common\*.bak
del /q iteec.adx
del /q .\code\oem\oem_temp_all\*.*
del /q .\rom\*.*
del /q .\misc\lst\*.*
del /q .\misc\map\*.*
del /q .\misc\obj\*.*
GOTO done

::-----------------------------------------------------------
:: Fail
::-----------------------------------------------------------
:errorend
del /q .\code\oem\*.c
del /q .\code\oem\*.h
del /q .\code\oem_temp_all\*.*

::-----------------------------------------------------------
:: Done
::-----------------------------------------------------------
:done
GOTO :eof

@echo on