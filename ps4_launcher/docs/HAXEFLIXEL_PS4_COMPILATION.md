# Compiling HaxeFlixel Games for PS4

This guide explains how to compile HaxeFlixel games for PS4 homebrew.

## Prerequisites

1. **PS4 with Homebrew Enabled** - Firmware 9.00 or lower (recommended: 9.00 with GoldHEN)
2. **PS4 SDK** - Install from [PS4SDK](https://github.com/ps4dev/PS4SDK) or [liborbis](https://github.com/orbisdev/liborbis)
3. **Haxe 4.2+** - Latest stable Haxe
4. **HaxeFlixel 4.9+** - Latest stable
5. **Lime 7.9+** - Latest stable
6. **hxcpp** - With PS4 target support

## Setting Up Haxe for PS4 Compilation

### 1. Install hxcpp with PS4 Support

```bash
# Install hxcpp
haxelib install hxcpp

# The PS4 target requires a custom toolchain
# See: https://github.com/ps4dev/hxcpp-ps4
```

### 2. Create PS4 Toolchain for hxcpp

Create `~/.hxcpp_config.xml` (Linux/macOS) or `%USERPROFILE%\.hxcpp_config.xml` (Windows):

```xml
<?xml version="1.0" encoding="utf-8"?>
<xml>
  <section id="ps4">
    <set name="PS4_SDK_PATH" value="/opt/ps4sdk" />
    <set name="compiler" value="clang" />
    <set name="cflags" value="-target x86_64-scei-ps4 -fPIC -O2 -pipe" />
    <set name="cppflags" value="-target x86_64-scei-ps4 -fPIC -O2 -pipe -std=c++17" />
    <set name="ldflags" value="-target x86_64-scei-ps4 -Wl,--gc-sections" />
    <set name="ar" value="llvm-ar" />
    <set name="ranlib" value="llvm-ranlib" />
  </section>
</xml>
```

### 3. Modify Lime for PS4 Target

Create a custom Lime target for PS4. In your Lime installation or project:

```xml
<!-- project.xml additions for PS4 -->
<define name="ps4" if="ps4" />
<define name="console" if="ps4" />
<define name="no-install" if="ps4" />

<target name="PS4" if="ps4">
    <compilerflag value="-DPS4" />
    <compilerflag value="-DORBIS" />
    <define name="SDL_JOYSTICK_PS4" />
    <define name="SDL_VIDEO_PS4" />
</target>
```

## Compiling Your HaxeFlixel Game for PS4

### Method 1: Using Lime Command Line

```bash
# Build for PS4
lime build ps4 -debug    # Debug build
lime build ps4 -release  # Release build
```

### Method 2: Using HXML Build File

Create `build_ps4.hxml`:

```hxml
# PS4 Build Configuration
-cp src
-main Main
-lib flixel
-lib openfl
-lib lime

# PS4 Target
-D ps4
-D console
-D no-install
-D SDL_JOYSTICK_PS4
-D SDL_VIDEO_PS4

# Compiler flags for PS4
-cpp build/ps4
-D HXCPP_M64
-D HXCPP_VISIT_ALLOCS

# Optimization
-O2
-D release

# Linker flags
-lib orbis2d
-lib orbisAudio
-lib orbisPad
-lib orbisKeyboard
-lib orbisFile
-lib orbisGl
-lib png
-lib jpeg
-lib freetype
-lib m
-lib c
-lib SceSystemService_stub
-lib SceUserService_stub
-lib ScePad_stub
-lib SceKeyboard_stub
-lib SceAudio_stub
-lib SceVideoOut_stub
-lib SceIme_stub
-lib SceSysmodule_stub
```

Then build:

```bash
haxe build_ps4.hxml
```

### Method 3: Using a Custom Lime Backend

For better integration, create a custom Lime backend:

1. Copy `lime/backend/native` to `lime/backend/ps4`
2. Modify `BackendPS4.hx` for PS4 specifics
3. Update `tools/commandline/lime.xml` to include PS4 target

## Game Structure for PS4 Launcher

Your compiled game should have this structure:

```
game_folder/
├── eboot.bin          # Main executable (renamed from your ELF)
├── param.sfo          # PS4 metadata
├── icon0.png          # 512x512 icon
├── assets/            # Game assets
│   ├── images/
│   ├── sounds/
│   ├── music/
│   └── data/
└── lib/               # Required shared libraries (optional)
    ├── liblime.so
    ├── libopenfl.so
    └── libflixel.so
```

## Creating the PS4 Package (PKG)

### Using orbis-pub-gen (Official SDK)

```bash
orbis-pub-gen -f game_folder -o game.pkg
```

### Using fake_pkg_generator (Homebrew)

```bash
# Create GP4 project file
cat > game.gp4 << EOF
Content-ID = XX0999-GAME00001_00-HAXEFLIXELGAME00
Content-Type = Game
Title = My HaxeFlixel Game
Version = 01.00
Category = HG
Parent-Level = 1
Resolution = 1920x1080
EOF

# Generate PKG
fake_pkg_generator game.gp4 game_folder game.pkg
```

## Installing on PS4

1. Copy the `.pkg` file to a USB drive (exFAT or FAT32)
2. On PS4, go to **Settings > Debug Settings > Game > Package Installer**
3. Select your PKG and install
4. The game will appear on the main menu

## Using with the HaxeFlixel Launcher

1. Copy your game folder (with eboot.bin, param.sfo, icon0.png) to:
   - USB: `/mnt/usb0/games/YourGame/`
   - Or internal: `/data/hxf_launcher/games/YourGame/`

2. Launch the HaxeFlixel Launcher
3. Navigate to your game
4. Press **Square ([])** to copy to launcher folder
5. Press **Cross (X)** or **Triangle** to launch

## Troubleshooting

### Common Issues

**Game crashes on startup:**
- Check debug logs via `debugnet` (IP:PS4 port 18194)
- Ensure all required libraries are included
- Verify `param.sfo` has correct TITLE_ID

**Graphics don't render:**
- Ensure `orbis2d` and `orbisGl` are properly initialized
- Check shader compatibility (PS4 uses GNM/GNMX, not OpenGL directly)

**Audio doesn't work:**
- Initialize `orbisAudio` before playing sounds
- Use supported formats (OGG, WAV, AT9)

**Controller not working:**
- Initialize `orbisPad` and call `orbisPadGetData` each frame
- Map PS4 buttons correctly (see input_handler.cpp)

### Debug Logging

Add to your game's main:

```haxe
// Haxe side
#if ps4
import ps4.Debug;
Debug.init("192.168.1.100", 18194);
Debug.log("Game starting...");
#end
```

C++ side (in your main.cpp):

```cpp
#include <debugnet.h>
debugNetInit("192.168.1.100", 18194, 1);
debugNetPrintf(INFO, "[Game] Starting...\n");
```

## Performance Tips

1. **Use texture atlases** - Reduce draw calls
2. **Cache sounds** - Load once, play many
3. **Optimize shaders** - Use GNM/GNMX for best performance
4. **Profile with PS4 tools** - Use `ps4link` and `rpcs3` profiler

## Resources

- [PS4SDK Documentation](https://github.com/ps4dev/PS4SDK)
- [liborbis](https://github.com/orbisdev/liborbis)
- [HaxeFlixel Documentation](https://haxeflixel.com/documentation/)
- [Lime PS4 Backend](https://github.com/openfl/lime-backend-ps4)
- [PS4 Homebrew Discord](https://discord.gg/ps4homebrew)

## License

This launcher is provided as-is for educational purposes. Ensure you comply with PS4 homebrew legal requirements and Sony's terms of service.