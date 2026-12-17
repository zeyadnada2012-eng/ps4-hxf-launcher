#!/bin/bash
# Build HaxeFlixel Game for PS4
# Usage: ./build_game_ps4.sh [debug|release]

set -e

BUILD_TYPE="${1:-release}"
PROJECT_XML="project.xml"

echo "====================================="
echo "  Building HaxeFlixel Game for PS4  "
echo "  Build Type: $BUILD_TYPE"
echo "====================================="
echo ""

# Check for project.xml
if [ ! -f "$PROJECT_XML" ]; then
    echo "Error: $PROJECT_XML not found in current directory"
    echo "Run this script from your HaxeFlixel project root"
    exit 1
fi

# Check for PS4 SDK
if [ -z "$PS4_SDK_PATH" ]; then
    export PS4_SDK_PATH="/opt/ps4sdk"
fi

if [ ! -d "$PS4_SDK_PATH" ]; then
    echo "Error: PS4 SDK not found at $PS4_SDK_PATH"
    exit 1
fi

echo "Using PS4 SDK: $PS4_SDK_PATH"

# Set up environment for PS4 compilation
export HXCPP_TOOLCHAIN=ps4
export PS4_SDK_PATH="$PS4_SDK_PATH"

# Add PS4 SDK to PATH for clang
export PATH="$PS4_SDK_PATH/bin:$PATH"

# Clean previous PS4 build
echo "Cleaning previous PS4 build..."
lime clean ps4 2>/dev/null || true

# Build for PS4
echo "Building for PS4 ($BUILD_TYPE)..."
if [ "$BUILD_TYPE" = "debug" ]; then
    lime build ps4 -debug -v
else
    lime build ps4 -release -v
fi

if [ $? -ne 0 ]; then
    echo "Build failed!"
    exit 1
fi

echo ""
echo "Build successful!"
echo ""

# Find the output
OUTPUT_DIR="export/ps4"
if [ -d "export/ps4/cpp" ]; then
    OUTPUT_DIR="export/ps4/cpp"
elif [ -d "bin/ps4" ]; then
    OUTPUT_DIR="bin/ps4"
fi

if [ -d "$OUTPUT_DIR" ]; then
    echo "Output directory: $OUTPUT_DIR"
    ls -la "$OUTPUT_DIR"
else
    echo "Warning: Could not find output directory"
    echo "Check export/ps4/ or bin/ps4/"
fi

echo ""
echo "Next steps:"
echo "1. Package the game: python /path/to/ps4_launcher/scripts/package_game.py $OUTPUT_DIR --title-id HXFGAME001 --title \"My Game\""
echo "2. Copy to USB: /mnt/usb0/games/My Game/"
echo "3. Or install PKG on PS4"