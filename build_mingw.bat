@echo off
title Sushitopia Compiler


echo Compiling Sushitopia

g++ -mwindows -lgdi32 -o Sushitopia.exe main.cpp world\*.cpp player\*.cpp drops\*.cpp inventory\*.cpp graphics\*.cpp save\*.cpp

if errorlevel 1 (
    echo.
    echo Compilation failed.
    pause
    exit /b 1
)

echo.
echo Compilation successful.
echo Sushitopia.exe created.


pause
