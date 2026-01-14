@echo off
echo Building Rocket League External Cheat with MinGW...
echo.

REM Check if g++ is available
where g++ >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: g++ not found!
    echo.
    echo Please install MinGW-w64 and add it to PATH
    echo Download from: https://www.mingw-w64.org/downloads/
    echo.
    pause
    exit /b 1
)

echo Compiling with MinGW...
g++ -std=c++17 -O2 -Wall -Wextra -o RocketLeagueCheat.exe ^
    main.cpp ^
    memory.cpp ^
    game_reader.cpp ^
    esp_renderer.cpp ^
    prediction.cpp ^
    air_dribble.cpp ^
    ui_window.cpp ^
    pattern_scanner.cpp ^
    -luser32 -lgdi32 -lkernel32 -mwindows -static-libgcc -static-libstdc++

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Build successful!
    echo Executable: RocketLeagueCheat.exe
    echo ========================================
) else (
    echo.
    echo Build failed! Check for compilation errors above.
)

pause
