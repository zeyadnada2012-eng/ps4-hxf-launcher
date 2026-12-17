cmake_minimum_required(VERSION 3.16)
project(PS4HaxeFlixelLauncher VERSION 1.0.0 LANGUAGES C CXX)

# PS4 SDK configuration
set(CMAKE_SYSTEM_NAME "PS4")
set(CMAKE_SYSTEM_VERSION "1.0")

# Toolchain will be set via environment or toolchain file
# Expected: PS4_SDK_PATH environment variable pointing to PS4 SDK

if(NOT DEFINED ENV{PS4_SDK_PATH})
    message(WARNING "PS4_SDK_PATH not set. Set it to your PS4 SDK path (e.g., /opt/ps4sdk or C:/ps4sdk)")
    # Default fallback paths
    if(WIN32)
        set(PS4_SDK_PATH "C:/ps4sdk" CACHE PATH "PS4 SDK Path")
    else()
        set(PS4_SDK_PATH "/opt/ps4sdk" CACHE PATH "PS4 SDK Path")
    endif()
else()
    set(PS4_SDK_PATH "$ENV{PS4_SDK_PATH}" CACHE PATH "PS4 SDK Path")
endif()

# Compiler flags for PS4 homebrew
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC -O2 -pipe -fno-strict-aliasing")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -O2 -pipe -fno-strict-aliasing -std=c++17")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--gc-sections")

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${PS4_SDK_PATH}/include
)

# Source files
set(SOURCES
    src/main.cpp
    src/launcher.cpp
    src/game_scanner.cpp
    src/file_operations.cpp
    src/ui_renderer.cpp
    src/input_handler.cpp
)

# Create executable
add_executable(hxf_launcher ${SOURCES})

# Link libraries (PS4 homebrew libraries)
target_link_libraries(hxf_launcher
    orbis2d
    orbisAudio
    orbisKeyboard
    orbisPad
    orbisFile
    orbisGl
    orbisNfs
    png
    jpeg
    freetype
    m
    c
    SceSystemService_stub
    SceUserService_stub
    ScePad_stub
    SceKeyboard_stub
    SceAudio_stub
    SceVideoOut_stub
    SceIme_stub
    SceSysmodule_stub
)

# Output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bin)

# Custom target to create PS4 package structure
add_custom_target(package
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/package/eboot
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/bin/hxf_launcher ${CMAKE_CURRENT_BINARY_DIR}/package/eboot/eboot.bin
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/assets/icon0.png ${CMAKE_CURRENT_BINARY_DIR}/package/icon0.png
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/assets/param.sfo ${CMAKE_CURRENT_BINARY_DIR}/package/param.sfo
    COMMENT "Creating PS4 package structure"
)

# Install target
install(TARGETS hxf_launcher RUNTIME DESTINATION bin)