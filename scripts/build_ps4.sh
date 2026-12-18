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
    -DCMAKE_TOOLCHAIN_FILE="../toolchain.cmake" \
    -DPS4_SDK_PATH="$PS4_SDK_PATH" \
    -DCMAKE_BUILD_TYPE=Release \
    -G "Unix Makefiles"
    -G "Ninja"

if [ $? -ne 0 ]; then
    echo -e "${RED}CMake configuration failed${NC}"
    exit 1
fi

# Build
echo -e "${YELLOW}Building...${NC}"
make -j$(nproc)
ninja -j$(nproc)

if [ $? -ne 0 ]; then
    echo -e "${RED}Build failed${NC}"
