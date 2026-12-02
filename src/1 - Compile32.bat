@echo off
set path=..\..\mingw\gcc-6.3.0\bin;
rem set path=..\..\..\mingw\gcc-11.2.0\bin;
mingw32-make.exe -f Makefile
pause