@echo off
rem available style
rem Default bracket style
rem style=allman
rem style=java
rem style=kr
rem style=stroustrup
rem style=whitesmith
rem style=banner
rem style=gnu
rem style=linux
rem style=horstmann
rem style=1tbs
rem style=google
rem style=pico
rem style=lisp
@echo off
.\tools\AStyle.exe --style=allman --indent=force-tab --align-reference=name --indent-col1-comments --indent-labels --break-blocks --delete-empty-lines --unpad-paren --pad-header --mode=c --keep-one-line-statements --keep-one-line-blocks --indent-preproc-block --recursive -j --suffix=none .\*.c
.\tools\AStyle.exe --pad-oper .\[^CORE_ASM].c
.\tools\AStyle.exe --style=allman --indent=force-tab --align-reference=name --indent-col1-comments --indent-labels --break-blocks --delete-empty-lines --unpad-paren --pad-oper --pad-header --mode=c --keep-one-line-statements --keep-one-line-blocks --indent-preproc-block --recursive -j --suffix=none .\*.h