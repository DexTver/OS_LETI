@echo off
for /l %%i in (1,1,12) do start "Reader %%i" reader.exe
for /l %%i in (1,1,12)  do start "Writer %%i" writer.exe