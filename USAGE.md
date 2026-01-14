# Quick Start Guide

## Building the Project

### Option 1: Using Visual Studio
```bash
# Run the build script
build.bat

# Or manually:
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

### Option 2: Using MinGW
```bash
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build . --config Release
```

## Finding Offsets

⚠️ **IMPORTANT**: The offsets in `offsets.hpp` are placeholder values. You MUST find real offsets for this to work.

### Steps to Find Offsets:

1. **Use Cheat Engine or ReClass** to find:
   - Ball position (search for float values)
   - Ball velocity
   - Player position
   - Player rotation

2. **Use Pattern Scanning** (recommended for undetection):
   - The `PatternScanner` class can scan for byte patterns
   - Update `game_reader.cpp` to use pattern scanning for dynamic pointers

3. **Example Pattern Scanning Usage**:
```cpp
PatternScanner scanner(&memory);
std::string pattern, mask;
PatternScanner::ParseIDAPattern("48 8B 05 ?? ?? ?? ?? 48 85 C0", pattern, mask);
uintptr_t ballPtr = scanner.ScanModule("RocketLeague.exe", pattern, mask);
```

## Running the Cheat

1. **Launch Rocket League** first
2. **Run the executable as Administrator** (required for memory access)
   - Right-click → Run as Administrator
3. **Toggle features** using the checkboxes:
   - ✅ ESP Ball - Highlights ball in green
   - ✅ Ball Prediction - Shows trajectory and landing point
   - ✅ Auto Air Dribble - Automatic air dribble assistance

## Features Explained

### ESP Ball
- Reads ball position from memory
- Renders green circle overlay
- Shows distance to ball

### Ball Prediction
- Uses physics calculations (gravity = -650 RL units/s²)
- Predicts trajectory over 5 seconds
- Shows landing point with red marker

### Auto Air Dribble
- Calculates optimal position relative to ball
- Determines required car inputs
- **Note**: Input writing is not fully implemented - requires input buffer offsets

## Undetection Tips

1. **Use Pattern Scanning** instead of static offsets
2. **Add read delays** via `Memory::SetReadDelay()`
3. **Avoid consistent read patterns** - add randomness
4. **Run in windowed mode** - easier to overlay
5. **Don't use in ranked matches** - higher detection risk

## Troubleshooting

### "Failed to attach to process"
- Make sure Rocket League is running
- Run as Administrator
- Check process name matches "RocketLeague.exe"

### ESP not showing
- Check if offsets are correct
- Verify game window is visible
- Check if ball data is being read (add debug prints)

### Prediction not accurate
- Update gravity constant if needed
- Camera matrix needed for accurate world-to-screen (currently simplified)

## Security Warning

⚠️ Using external memory reading can still be detected by anti-cheat systems. This code is for **educational purposes only**. Use at your own risk.
