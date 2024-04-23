del CSUM.TXT >> nul
@IF NOT EXIST Check_sum.txt copy nul > Check_sum.txt
CSUM.EXE ..\ROM\AMD.bin > Check_sum.txt
CSUM.EXE ..\ROM\AMD.bin > ..\ROM\Check_sum.txt