# Build Instructions

## Quick Start

**No CMake? No problem!** Try these options in order:

### Option 1: Simple Auto-Detect Build (Recommended)
```bash
build_simple.bat
```
This script automatically detects your compiler (MSVC or MinGW) and builds the project.

### Option 2: Visual Studio Build
If you have Visual Studio installed:
```bash
build_msvc.bat
```

### Option 3: MinGW Build
If you have MinGW-w64 installed:
```bash
build_mingw.bat
```

### Option 4: CMake Build (if CMake is installed)
```bash
build.bat
```

## Prerequisites

You need ONE of the following:

### Visual Studio (Recommended)
1. Download Visual Studio Community (free)
2. Install "Desktop development with C++" workload
3. Run `build_msvc.bat` or open Developer Command Prompt and run `build_simple.bat`

### MinGW-w64
1. Download from: https://www.mingw-w64.org/downloads/
2. Add `bin` folder to system PATH
3. Run `build_mingw.bat` or `build_simple.bat`

### CMake (Optional)
1. Download from: https://cmake.org/download/
2. Add to PATH during installation
3. Run `build.bat`

## Manual Compilation

### With MSVC (Visual Studio):
```cmd
cl /EHsc /std:c++17 /O2 /Fe:RocketLeagueCheat.exe ^
   main.cpp memory.cpp game_reader.cpp esp_renderer.cpp ^
   prediction.cpp air_dribble.cpp ui_window.cpp pattern_scanner.cpp ^
   /link user32.lib gdi32.lib kernel32.lib
```

### With MinGW:
```cmd
g++ -std=c++17 -O2 -o RocketLeagueCheat.exe ^
    main.cpp memory.cpp game_reader.cpp esp_renderer.cpp ^
    prediction.cpp air_dribble.cpp ui_window.cpp pattern_scanner.cpp ^
    -luser32 -lgdi32 -lkernel32 -mwindows
```

## Troubleshooting

### "cl is not recognized"
- Open "Developer Command Prompt for VS" from Start Menu
- Or run `build_msvc.bat` which tries to set up VS automatically

### "g++ is not recognized"
- Install MinGW-w64 and add to PATH
- Or use Visual Studio instead

### "cmake is not recognized"
- Use `build_simple.bat` instead (doesn't need CMake)
- Or install CMake from cmake.org

### Linker Errors
- Make sure you're linking: `user32.lib gdi32.lib kernel32.lib`
- For MinGW: `-luser32 -lgdi32 -lkernel32`

## Output

After successful build, you'll have:
- `RocketLeagueCheat.exe` - The executable

Run it as Administrator to access game memory!
