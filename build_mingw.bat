@echo off
echo Building Sushitopia.exe...
g++ */*.cpp *.cpp -lgdi32 -mwindows -o GrowtopiaStarter.exe
if %errorlevel% neq 0 (
    echo Build failed. Make sure MinGW-w64 g++ is installed and added to PATH.
    pause
    exit /b %errorlevel%
)
echo Done! Run Sushitopia.exe
pause
