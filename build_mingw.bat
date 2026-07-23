@echo off
echo Building GrowtopiaStarter.exe...
g++ main.cpp -o GrowtopiaStarter.exe -mwindows -lgdi32 -luser32
if %errorlevel% neq 0 (
    echo Build failed. Make sure MinGW-w64 g++ is installed and added to PATH.
    pause
    exit /b %errorlevel%
)
echo Done! Run GrowtopiaStarter.exe
pause
