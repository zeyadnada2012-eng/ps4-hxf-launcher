# PS4 Toolchain for CMake - OpenOrbis SDK
# Works with pre-built OpenOrbis toolchain from GitHub releases

set(CMAKE_SYSTEM_NAME "PS4")
set(CMAKE_SYSTEM_VERSION "1.0")
set(CMAKE_SYSTEM_PROCESSOR "x86_64")

# PS4 SDK Path
if(NOT DEFINED PS4_SDK_PATH)
    set(PS4_SDK_PATH "/opt/ps4sdk" CACHE PATH "PS4 SDK Path")
endif()

message(STATUS "Using PS4 SDK: ${PS4_SDK_PATH}")

# Compiler (pre-built OpenOrbis toolchain)
set(CMAKE_C_COMPILER "${PS4_SDK_PATH}/bin/linux/clang")
set(CMAKE_CXX_COMPILER "${PS4_SDK_PATH}/bin/linux/clang++")
set(CMAKE_ASM_COMPILER "${PS4_SDK_PATH}/bin/linux/clang")
set(CMAKE_AR "${PS4_SDK_PATH}/bin/linux/llvm-ar")
set(CMAKE_RANLIB "${PS4_SDK_PATH}/bin/linux/llvm-ranlib")
set(CMAKE_OBJCOPY "${PS4_SDK_PATH}/bin/linux/llvm-objcopy")
set(CMAKE_STRIP "${PS4_SDK_PATH}/bin/linux/llvm-strip")

# Target triple
set(PS4_TRIPLE "x86_64-scei-ps4")

# Compiler flags
set(CMAKE_C_FLAGS_INIT "-target ${PS4_TRIPLE} -fPIC -O2 -pipe -fno-strict-aliasing")
set(CMAKE_CXX_FLAGS_INIT "-target ${PS4_TRIPLE} -fPIC -O2 -pipe -fno-strict-aliasing -std=c++17")
set(CMAKE_ASM_FLAGS_INIT "-target ${PS4_TRIPLE}")

# Linker flags
set(CMAKE_EXE_LINKER_FLAGS_INIT "-target ${PS4_TRIPLE} -Wl,--gc-sections")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "-target ${PS4_TRIPLE} -shared")
set(CMAKE_MODULE_LINKER_FLAGS_INIT "-target ${PS4_TRIPLE} -shared")

# Include directories
set(CMAKE_SYSROOT "${PS4_SDK_PATH}")
set(CMAKE_FIND_ROOT_PATH "${PS4_SDK_PATH}")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# PS4 specific definitions
add_compile_definitions(
    PS4=1
    ORBIS=1
    _SCE_
    __ORBIS__
    __PS4__
)

# pkg-config
set(PKG_CONFIG_EXECUTABLE "${PS4_SDK_PATH}/bin/linux/pkg-config")
set(ENV{PKG_CONFIG_PATH} "${PS4_SDK_PATH}/lib/pkgconfig")

# Helper function to find PS4 libraries
function(find_ps4_library name)
    find_library(${name} ${name}
        PATHS ${PS4_SDK_PATH}/lib
        NO_DEFAULT_PATH
    )
    if(${name})
        message(STATUS "Found ${name}: ${${name}}")
    else()
        message(WARNING "Could not find ${name}")
    endif()
endfunction()

# Find common PS4 libraries (provided by pre-built OpenOrbis SDK)
find_ps4_library(orbis2d)
find_ps4_library(orbisAudio)
find_ps4_library(orbisPad)
find_ps4_library(orbisKeyboard)
find_ps4_library(orbisFile)
find_ps4_library(orbisGl)
find_ps4_library(orbisNfs)
find_ps4_library(png)
find_ps4_library(jpeg)
find_ps4_library(freetype)
find_ps4_library(m)
find_ps4_library(c)

# System stubs
find_ps4_library(SceSystemService_stub)
find_ps4_library(SceUserService_stub)
find_ps4_library(ScePad_stub)
find_ps4_library(SceKeyboard_stub)
find_ps4_library(SceAudio_stub)
find_ps4_library(SceVideoOut_stub)
find_ps4_library(SceIme_stub)
find_ps4_library(SceSysmodule_stub)