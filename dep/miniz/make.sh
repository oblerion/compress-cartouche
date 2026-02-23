#! bin/bash

gcc -c *.c
ar rc lib/linux/libminiz.a *.o

i686-w64-mingw32-gcc -c *.c
ar rc lib/win32/libminiz.a *.o
