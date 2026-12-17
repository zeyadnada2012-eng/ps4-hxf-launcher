@echo off
REM PS4 HaxeFlixel Launcher Build Script for Windows
REM Requires PS4 SDK installed and in PATH

setlocal enabledelayedexpansion

REM Configuration
set PS4_SDK_PATH=%PS4_SDK_PATH%
if "%PS4_SDK_PATH%"=="" set PS4_SDK_PATH=C:\ps4sdk
set BUILD_DIR=build
set PACKAGE_DIR=package
set TARGET_NAME=hxf_launcher

echo =====================================
echo   PS4 HaxeFlixel Launcher Builder
echo =====================================
echo.

REM Check for PS4 SDK
if not exist "%PS4_SDK_PATH%" (
    echo Error: PS4 SDK not found at %PS4_SDK_PATH%
    echo Set PS4_SDK_PATH environment variable or install SDK to C:\ps4sdk
    exit /b 1
)

echo Using PS4 SDK: %PS4_SDK_PATH%
echo.

REM Create build directory
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd "%BUILD_DIR%"

REM Configure with CMake
echo Configuring with CMake...
cmake .. ^
    -DCMAKE_TOOLCHAIN_FILE="%PS4_SDK_PATH%\toolchain.cmake" ^
    -DPS4_SDK_PATH="%PS4_SDK_PATH%" ^
    -DCMAKE_BUILD_TYPE=Release ^
    -G "Ninja"

if errorlevel 1 (
    echo CMake configuration failed
    exit /b 1
)

REM Build
echo Building...
ninja

if errorlevel 1 (
    echo Build failed
    exit /b 1
)

echo Build successful!
cd ..

REM Create package structure
echo Creating package structure...
if not exist "%PACKAGE_DIR%\eboot" mkdir "%PACKAGE_DIR%\eboot"
if not exist "%PACKAGE_DIR%\assets" mkdir "%PACKAGE_DIR%\assets"

REM Copy executable
copy "%BUILD_DIR%\bin\%TARGET_NAME%" "%PACKAGE_DIR%\eboot\eboot.bin" >nul

REM Create param.sfo
echo ^<?xml version="1.0" encoding="utf-8"?^> > "%PACKAGE_DIR%\param.sfo"
echo ^<paramsfo^> >> "%PACKAGE_DIR%\param.sfo"
echo   ^<param key="TITLE_ID" value="HXFLAUNCHER" /^> >> "%PACKAGE_DIR%\param.sfo"
echo   ^<param key="TITLE" value="HaxeFlixel Launcher" /^> >> "%PACKAGE_DIR%\param.sfo"
echo   ^<param key="VERSION" value="01.00" /^> >> "%PACKAGE_DIR%\param.sfo"
echo   ^<param key="CATEGORY" value="HG" /^> >> "%PACKAGE_DIR%\param.sfo"
echo   ^<param key="PARENTAL_LEVEL" value="1" /^> >> "%PACKAGE_DIR%\param.sfo"
echo   ^<param key="RESOLUTION" value="1920x1080" /^> >> "%PACKAGE_DIR%\param.sfo"
echo ^</paramsfo^> >> "%PACKAGE_DIR%\param.sfo"

echo Package structure created at %PACKAGE_DIR%
echo.
echo To create a PKG file, use orbis-pub-gen or fake_pkg_generator
echo Example: orbis-pub-gen -f %PACKAGE_DIR% -o hxf_launcher.pkg
echo.
echo Done!