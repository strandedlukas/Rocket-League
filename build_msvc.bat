@echo off
echo Building Rocket League External Cheat with MSVC...
echo.

REM Check if solution file exists - use MSBuild
if exist "RocketLeagueCheat.sln" (
    echo Found Visual Studio solution file. Using MSBuild...
    
    REM Try to find MSBuild
    set "MSBUILD_PATH="
    if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" (
        set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
    ) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe" (
        set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
    ) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe" (
        set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
    )
    
    if not "%MSBUILD_PATH%"=="" (
        echo Building Release x64...
        "%MSBUILD_PATH%" RocketLeagueCheat.sln /p:Configuration=Release /p:Platform=x64 /m
        if %ERRORLEVEL% EQU 0 (
            echo.
            echo ========================================
            echo Build successful!
            echo Executable: x64\Release\RocketLeagueCheat.exe
            echo ========================================
            pause
            exit /b 0
        )
    )
    
    REM Try MSBuild from PATH
    where msbuild >nul 2>&1
    if %ERRORLEVEL% EQU 0 (
        echo Building with MSBuild from PATH...
        msbuild RocketLeagueCheat.sln /p:Configuration=Release /p:Platform=x64 /m
        if %ERRORLEVEL% EQU 0 (
            echo.
            echo ========================================
            echo Build successful!
            echo Executable: x64\Release\RocketLeagueCheat.exe
            echo ========================================
            pause
            exit /b 0
        )
    )
    
    echo.
    echo Could not find MSBuild. Please open RocketLeagueCheat.sln in Visual Studio instead.
    echo OR run from "Developer Command Prompt for VS 2022"
    pause
    exit /b 1
)

REM Fallback: Try direct compilation
REM Try to find Visual Studio Developer Command Prompt
set "VS_PATH="
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat" (
    set "VS_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat"
)

if "%VS_PATH%"=="" (
    echo ERROR: Could not find Visual Studio automatically.
    echo.
    echo BEST OPTION: Double-click RocketLeagueCheat.sln to open in Visual Studio 2022
    echo Then press Ctrl+Shift+B to build.
    pause
    exit /b 1
)

echo Setting up Visual Studio environment...
call "%VS_PATH%"

:compile
echo Compiling directly...
cl /EHsc /std:c++17 /O2 /D_WIN32_WINNT=0x0601 /Fe:RocketLeagueCheat.exe ^
    main.cpp ^
    memory.cpp ^
    game_reader.cpp ^
    esp_renderer.cpp ^
    prediction.cpp ^
    air_dribble.cpp ^
    ui_window.cpp ^
    pattern_scanner.cpp ^
    /link user32.lib gdi32.lib kernel32.lib /SUBSYSTEM:WINDOWS

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Build successful!
    echo Executable: RocketLeagueCheat.exe
    echo ========================================
    del *.obj 2>nul
) else (
    echo.
    echo Build failed!
    echo.
    echo RECOMMENDED: Open RocketLeagueCheat.sln in Visual Studio 2022
    echo Then press Ctrl+Shift+B to build.
)

pause
