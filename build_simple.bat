@echo off
echo Building Rocket League External Cheat (Simple Build)...
echo.

REM Check for MSVC compiler first
where cl >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo Found MSVC compiler. Building...
    goto :msvc
)

REM Check for MinGW compiler
where g++ >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo Found MinGW compiler. Building...
    goto :mingw
)

echo ERROR: No compiler found!
echo.
echo Please install one of the following:
echo   1. Visual Studio (with C++ tools)
echo   2. MinGW-w64
echo   3. Or add CMake to PATH and use build.bat
echo.
pause
exit /b 1

:msvc
echo Compiling with MSVC...
cl /EHsc /std:c++17 /O2 /Fe:RocketLeagueCheat.exe ^
    main.cpp memory.cpp game_reader.cpp esp_renderer.cpp ^
    prediction.cpp air_dribble.cpp ui_window.cpp pattern_scanner.cpp ^
    /link user32.lib gdi32.lib kernel32.lib
if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Executable: RocketLeagueCheat.exe
) else (
    echo Build failed!
)
goto :end

:mingw
echo Compiling with MinGW...
g++ -std=c++17 -O2 -o RocketLeagueCheat.exe ^
    main.cpp memory.cpp game_reader.cpp esp_renderer.cpp ^
    prediction.cpp air_dribble.cpp ui_window.cpp pattern_scanner.cpp ^
    -luser32 -lgdi32 -lkernel32 -mwindows
if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Executable: RocketLeagueCheat.exe
) else (
    echo Build failed!
)
goto :end

:end
echo.
pause
