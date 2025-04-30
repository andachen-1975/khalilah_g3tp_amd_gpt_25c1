copy .\code\oem\SportsDrink_GRG\build.bat
copy .\code\oem\SportsDrink_GRG\ITEEC.mak
copy .\code\oem\SportsDrink_GRG\it51300.lds .\lds\
del .\rom\ti\AMD.bin
copy .\rom\ti\20241105_2Kbyte_AMD_66993_Omen_0013.09.02.2031.00.2d.03.E3_GUI_1p01_tfu_bundle.bin .\rom\ti\AMD.bin
build SportsDrink_GRG all
