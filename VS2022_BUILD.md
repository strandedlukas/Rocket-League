# Building in Visual Studio 2022

## Method 1: Open Solution File (Easiest)

1. **Double-click** `RocketLeagueCheat.sln` 
   - OR right-click → "Open with Visual Studio 2022"

2. **Select Configuration:**
   - Click the dropdown next to "Debug" (top toolbar)
   - Select **"Release"** or **"Debug"** → **"x64"**

3. **Build the Project:**
   - Press `Ctrl+Shift+B` 
   - OR right-click solution → "Build Solution"
   - OR Build menu → "Build Solution"

4. **Output:**
   - The executable will be in: `x64\Release\RocketLeagueCheat.exe` or `x64\Debug\RocketLeagueCheat.exe`

## Method 2: Create New Project (Alternative)

If the solution file doesn't work:

1. Open Visual Studio 2022
2. File → New → Project
3. Select "Empty Project" (C++)
4. Name it "RocketLeagueCheat"
5. Right-click project → Add → Existing Items
6. Add all `.cpp` and `.hpp` files
7. Project Properties → C/C++ → Language → C++ Language Standard → ISO C++17
8. Project Properties → Linker → Input → Additional Dependencies:
   - Add: `user32.lib;gdi32.lib;kernel32.lib`
9. Project Properties → Linker → System → SubSystem → Windows
10. Build!

## Troubleshooting

### "Cannot open include file"
- Make sure all `.hpp` files are in the same folder
- Check that files are added to the project

### Linker errors
- Right-click project → Properties → Linker → Input
- Make sure these are in "Additional Dependencies":
  - `user32.lib`
  - `gdi32.lib`  
  - `kernel32.lib`

### Platform mismatch
- Make sure you're building for **x64** (not x86)
- Top toolbar: Configuration → Release/Debug, Platform → x64

### C++17 not recognized
- Project Properties → C/C++ → Language
- Set "C++ Language Standard" to "ISO C++17" or "/std:c++17"

## Quick Build Command

In Visual Studio Developer Command Prompt:
```cmd
msbuild RocketLeagueCheat.sln /p:Configuration=Release /p:Platform=x64
```

## Running

1. Build in **Release** mode (faster, optimized)
2. Run `x64\Release\RocketLeagueCheat.exe` **as Administrator**
3. Launch Rocket League
4. Use the UI checkboxes to toggle features
