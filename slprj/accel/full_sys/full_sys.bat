@echo off
set MATLAB=D:\apps\mathwork
"%MATLAB%\bin\win64\gmake" -f full_sys.mk  OPTS="-DTID01EQ=0"
