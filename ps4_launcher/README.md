# HaxeFlixel PS4 Launcher

A homebrew launcher for PS4 that can launch any HaxeFlixel game by copying game files to the launcher folder.

## Features

- 🎮 **Game Detection** - Automatically scans for HaxeFlixel games on USB and internal storage
- 📁 **Game Copying** - Copy games from USB to internal launcher folder for faster loading
- 🎨 **Modern UI** - Clean, controller-friendly interface
- ⚡ **Fast Launch** - Direct execution of game eboot.bin
- 🔍 **Smart Detection** - Identifies HaxeFlixel games by signatures (lime.ndll, project.xml, etc.)

## Requirements

- **PS4** with homebrew enabled (FW 9.00 or lower recommended)
- **GoldHEN** or similar homebrew enabler
- **PS4 SDK** (liborbis/PS4SDK) for building
- **HaxeFlixel games** compiled for PS4

## Building the Launcher

### Prerequisites

1. Install PS4 SDK:
   ```bash
   # Linux/macOS
   git clone https://github.com/orbisdev/liborbis
   cd liborbis && make && sudo make install
   
   # Or use PS4SDK
   git clone https://github.com/ps4dev/PS4SDK
   ```

2. Set environment variable:
   ```bash
   export PS4_SDK_PATH=/opt/ps4sdk  # or your SDK path
   ```

### Build on Linux/macOS

```bash
chmod +x scripts/build_ps4.sh
./scripts/build_ps4.sh
```

### Build on Windows

```cmd
scripts\build_ps4.bat
```

### Manual Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../toolchain.cmake -DPS4_SDK_PATH=/opt/ps4sdk
make -j$(nproc)
```

## Installation

1. Build the launcher (creates `package/` folder)
2. Create PKG using orbis-pub-gen or fake_pkg_generator:
   ```bash
   orbis-pub-gen -f package -o hxf_launcher.pkg
   ```
3. Copy `hxf_launcher.pkg` to USB drive (exFAT/FAT32)
4. On PS4: Settings → Debug Settings → Game → Package Installer
5. Install the PKG
6. Launch "HaxeFlixel Launcher" from main menu

## Adding Games

### Method 1: USB Drive (Recommended)

1. Compile your HaxeFlixel game for PS4 (see [Compilation Guide](docs/HAXEFLIXEL_PS4_COMPILATION.md))
2. Package it using the packager script:
   ```bash
   python scripts/package_game.py /path/to/compiled/game \
       --title-id HXFGAME001 \
       --title "My Game" \
       --output ./my_game_package
   ```
3. Copy the packaged game folder to USB:
   ```
   /mnt/usb0/games/My Game/
   ├── eboot.bin
   ├── param.sfo
   ├── icon0.png
   ├── assets/
   └── lib/
   ```
4. Insert USB into PS4
5. Launch HaxeFlixel Launcher → Game will appear automatically

### Method 2: Internal Storage

1. Package game as above
2. Copy to: `/data/hxf_launcher/games/My Game/`
3. Use FTP or file manager on PS4
4. Launch HaxeFlixel Launcher → Press OPTIONS to refresh

### Method 3: Copy from USB to Internal

1. Launch HaxeFlixel Launcher
2. Navigate to game on USB
3. Press **Square ([])** to copy to launcher folder
4. Game now available without USB

## Controls

| Button | Action |
|--------|--------|
| D-Pad / Left Stick | Navigate game list |
| Cross (X) | Launch selected game |
| Square ([]) | Copy game to launcher folder |
| Triangle | Launch game (alternative) |
| Circle (O) | Back / Close dialog |
| Options | Refresh game list |
| PS Button | Quit launcher |

## Game Detection

The launcher identifies HaxeFlixel games by checking for:
- `project.xml` / `lime-project.xml`
- `lime.ndll` / `liblime.so`
- `hxcpp.h` / compilation artifacts
- `flixel.txt` / `haxelib.json`

## Project Structure

```
ps4_launcher/
├── CMakeLists.txt          # Build configuration
├── toolchain.cmake         # PS4 toolchain
├── README.md               # This file
├── include/                # Header files
│   ├── launcher.h
│   ├── game_scanner.h
│   ├── file_operations.h
│   ├── ui_renderer.h
│   └── input_handler.h
├── src/                    # Source files
│   ├── main.cpp
│   ├── launcher.cpp
│   ├── game_scanner.cpp
│   ├── file_operations.cpp
│   ├── ui_renderer.cpp
│   └── input_handler.cpp
├── scripts/                # Build and utility scripts
│   ├── build_ps4.sh        # Linux/macOS build
│   ├── build_ps4.bat       # Windows build
│   └── package_game.py     # Game packager
├── docs/                   # Documentation
│   └── HAXEFLIXEL_PS4_COMPILATION.md
└── assets/                 # Launcher assets (icon0.png, background.png)
```

## Compiling HaxeFlixel Games for PS4

See [HAXEFLIXEL_PS4_COMPILATION.md](docs/HAXEFLIXEL_PS4_COMPILATION.md) for detailed instructions.

Quick summary:
1. Set up hxcpp with PS4 toolchain
2. Modify Lime project.xml for PS4 target
3. Build with: `lime build ps4 -release`
4. Package with: `python scripts/package_game.py ...`

## Troubleshooting

### Launcher doesn't show games
- Ensure games are in `/mnt/usb0/games/` or `/data/hxf_launcher/games/`
- Check game has valid HaxeFlixel signatures
- Press OPTIONS to refresh

### Game crashes on launch
- Check debug output via debugnet (port 18194)
- Verify eboot.bin is valid PS4 ELF
- Ensure all required libraries are present

### USB not detected
- Use exFAT or FAT32 formatted USB
- Ensure folder structure is correct
- Try different USB port

## Contributing

1. Fork the repository
2. Create feature branch
3. Make changes
4. Submit pull request

## License

MIT License - See LICENSE file for details.

## Acknowledgments

- [liborbis](https://github.com/orbisdev/liborbis) - PS4 homebrew libraries
- [PS4SDK](https://github.com/ps4dev/PS4SDK) - PS4 development SDK
- [HaxeFlixel](https://haxeflixel.com/) - The game engine
- [Lime](https://github.com/openfl/lime) - Cross-platform backend
- PS4 Homebrew Community

## Support

- [PS4 Homebrew Discord](https://discord.gg/ps4homebrew)
- [HaxeFlixel Discord](https://discord.gg/haxeflixel)
- Issues: GitHub Issues