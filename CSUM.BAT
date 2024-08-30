del CSUM.TXT >> nul
@IF NOT EXIST Check_sum.txt copy nul > Check_sum.txt
CSUM.EXE ..\rom\Trekker.bin > Check_sum.txt
CSUM.EXE ..\rom\Trekker.bin > ..\rom\Check_sum.txt