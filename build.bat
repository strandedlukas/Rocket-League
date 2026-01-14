@echo off
echo Building Rocket League External Cheat with CMake...
echo.

REM Check if CMake is available
where cmake >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo CMake not found in PATH!
    echo.
    echo Options:
    echo   1. Install CMake and add it to PATH
    echo   2. Use build_simple.bat (auto-detects compiler)
    echo   3. Use build_msvc.bat (for Visual Studio)
    echo   4. Use build_mingw.bat (for MinGW)
    echo.
    pause
    exit /b 1
)

if not exist build mkdir build
cd build

echo Running CMake...
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo Visual Studio generator failed. Trying MinGW Makefiles...
    cmake .. -G "MinGW Makefiles"
    if errorlevel 1 (
        echo CMake configuration failed!
        echo Try using build_simple.bat instead
        pause
        exit /b 1
    )
    echo Building with MinGW...
    cmake --build . --config Release
) else (
    echo Building with Visual Studio...
    cmake --build . --config Release
)

if errorlevel 1 (
    echo Build failed!
    pause
    exit /b 1
)

echo.
echo Build successful! Executable is in: build\Release\RocketLeagueCheat.exe
echo.
pause
