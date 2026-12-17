#!/bin/bash
# PS4 HaxeFlixel Launcher Build Script
# Run this on Linux with PS4 SDK installed

set -e

# Configuration
PS4_SDK_PATH="${PS4_SDK_PATH:-/opt/ps4sdk}"
BUILD_DIR="build"
PACKAGE_DIR="package"
TARGET_NAME="hxf_launcher"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${GREEN}=====================================${NC}"
echo -e "${GREEN}  PS4 HaxeFlixel Launcher Builder   ${NC}"
echo -e "${GREEN}=====================================${NC}"
echo ""

# Check for PS4 SDK
if [ ! -d "$PS4_SDK_PATH" ]; then
    echo -e "${RED}Error: PS4 SDK not found at $PS4_SDK_PATH${NC}"
    echo "Set PS4_SDK_PATH environment variable or install SDK to /opt/ps4sdk"
    exit 1
fi

echo -e "${YELLOW}Using PS4 SDK: $PS4_SDK_PATH${NC}"

# Create build directory
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure with CMake
echo -e "${YELLOW}Configuring with CMake...${NC}"
cmake .. \
    -DCMAKE_TOOLCHAIN_FILE="$PS4_SDK_PATH/toolchain.cmake" \
    -DPS4_SDK_PATH="$PS4_SDK_PATH" \
    -DCMAKE_BUILD_TYPE=Release \
    -G "Unix Makefiles"

if [ $? -ne 0 ]; then
    echo -e "${RED}CMake configuration failed${NC}"
    exit 1
fi

# Build
echo -e "${YELLOW}Building...${NC}"
make -j$(nproc)

if [ $? -ne 0 ]; then
    echo -e "${RED}Build failed${NC}"
    exit 1
fi

echo -e "${GREEN}Build successful!${NC}"

# Create package structure
echo -e "${YELLOW}Creating package structure...${NC}"
cd ..
mkdir -p "$PACKAGE_DIR/eboot"
mkdir -p "$PACKAGE_DIR/assets"

# Copy executable
cp "$BUILD_DIR/bin/$TARGET_NAME" "$PACKAGE_DIR/eboot/eboot.bin"

# Copy assets (create default if not exist)
if [ ! -f "assets/icon0.png" ]; then
    echo -e "${YELLOW}Creating default icon...${NC}"
    # Create a simple placeholder icon using ImageMagick if available
    if command -v convert &> /dev/null; then
        convert -size 512x512 xc:#1a1a2e \
            -fill "#5078c8" -draw "circle 256,256 256,100" \
            -fill "#ffffff" -font DejaVu-Sans-Bold -pointsize 120 \
            -gravity center -annotate +0+20 "HxF" \
            "assets/icon0.png"
    else
        # Create minimal PNG with dd
        echo "Creating minimal icon..."
        # This is a placeholder - in practice you'd want a real icon
    fi
fi

if [ -f "assets/icon0.png" ]; then
    cp "assets/icon0.png" "$PACKAGE_DIR/icon0.png"
fi

# Create param.sfo
cat > "$PACKAGE_DIR/param.sfo" << 'EOF'
<?xml version="1.0" encoding="utf-8"?>
<paramsfo>
  <param key="TITLE_ID" value="HXFLAUNCHER" />
  <param key="TITLE" value="HaxeFlixel Launcher" />
  <param key="VERSION" value="01.00" />
  <param key="CATEGORY" value="HG" />
  <param key="PARENTAL_LEVEL" value="1" />
  <param key="RESOLUTION" value="1920x1080" />
</paramsfo>
EOF

echo -e "${GREEN}Package structure created at $PACKAGE_DIR${NC}"
echo ""
echo -e "${YELLOW}To create a PKG file, use orbis-pub-gen or fake_pkg_generator${NC}"
echo -e "${YELLOW}Example: orbis-pub-gen -f $PACKAGE_DIR -o hxf_launcher.pkg${NC}"
echo ""
echo -e "${GREEN}Done!${NC}"