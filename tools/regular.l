s/^\s//g
/^#/!d
s:/.*::
s/true/1/I
s/false/0/I
s/\)//g
s/#define\s(\w*)\s(\w*)/\1=\2/I
s/#else/else/I
s/#endif/endif/I
s/#define\s(\w*)/\1=/I
s/#ifndef/ifndef@/I
s/#ifdef/ifdef@(/I
s/#if/if@/I
s/\s//g
s/ifndef@(\w*)/ifndef \1/I
s/ifdef@\((\w*)/ifdef \1/I
s/if@\((\w*)&==(\w*)/ifeq ($(\1),$(\2))/I
s/if@\((\w*)==(\w*)/ifeq ($(\1),$(\2))/I
s/if@!(\w*)/ifneq $(\1)/I
s/if@\((\w*)/ifeq ($(\1),1)/I
s/if@(\w*)/ifeq ($(\1),1)/I
s/\&(\w*)/\&\1/I
s/\=([aA-zZ]\w*)/=$(\1)/I