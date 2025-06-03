copy .\code\oem\Khalilah\build.bat
copy .\code\oem\Khalilah\ITEEC.mak
copy .\code\oem\Khalilah\it51300.lds .\lds\
copy .\code\oem\Khalilah\c_cpp_properties.json .\.vscode\
del .\rom\ti\AMD.bin
copy .\rom\ti\20241105_2Kbyte_AMD_66993_Omen_0013.09.02.2031.00.2d.03.E3_GUI_1p01_tfu_bundle.bin .\rom\ti\AMD.bin
build Khalilah all
