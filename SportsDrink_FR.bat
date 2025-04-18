copy .\code\oem\SportsDrink_FR\build.bat
copy .\code\oem\SportsDrink_FR\ITEEC.mak
copy .\code\oem\SportsDrink_FR\it51300.lds .\lds\
del .\rom\ti\AMD.bin
copy .\rom\ti\20241227_2kbyte_AMD_DR_66993_Omen_E013_09_05_0026.00.3d.04.E3_GUI_1p01_tfu_bundle.bin .\rom\ti\AMD.bin
build SportsDrink_FR all
