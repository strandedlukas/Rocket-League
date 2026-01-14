# Rocket League External Cheat

**Educational Purposes Only**

This is an external C++ application for Rocket League that reads game memory and provides:
- **ESP Ball**: Highlights the ball in green on screen
- **Ball Prediction**: Predicts where the ball will land
- **Auto Air Dribble**: Automatic air dribble assistance

## Features

### ESP Ball
- Reads ball position from game memory
- Renders green highlight overlay on the ball
- Shows distance to ball

### Ball Prediction
- Calculates ball trajectory using physics
- Draws predicted path on screen
- Shows landing point marker

### Auto Air Dribble
- Calculates optimal position relative to ball
- Determines required inputs for air dribble
- Note: Input writing requires additional implementation

## Building

### Requirements
- CMake 3.10 or higher
- C++17 compatible compiler (MSVC, MinGW, or Clang)
- Windows SDK

### Build Steps

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Usage

1. Build the project
2. Launch Rocket League
3. Run the executable as administrator (required for memory access)
4. Use the checkboxes to toggle features

## Important Notes

⚠️ **Warning**: 
- This software is for educational purposes only
- Using cheats in online games may result in bans
- The offsets in `offsets.hpp` are placeholder values and need to be updated
- Actual memory offsets must be found via reverse engineering or pattern scanning
- World-to-screen projection requires camera matrix from game memory (currently simplified)
- Auto air dribble input writing is not fully implemented (requires input buffer offsets)

## Technical Details

### External Memory Reading
- Uses `ReadProcessMemory` API
- No DLL injection required
- Process must run with appropriate privileges

### Offset Finding
The offsets in `offsets.hpp` are examples. To find actual offsets:
1. Use a memory scanner (Cheat Engine, ReClass, etc.)
2. Use pattern scanning for dynamic addresses
3. Update offsets based on game version

### Undetection Considerations
- External reading is generally safer than injection
- Avoid detectable patterns (consistent reads, high frequency)
- Consider adding delays/jitter to reads
- Implement proper error handling

## Disclaimer

This software is provided for educational and research purposes only. The authors are not responsible for any misuse or consequences resulting from the use of this software. Use at your own risk.
