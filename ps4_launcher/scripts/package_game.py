#!/usr/bin/env python3
"""
HaxeFlixel Game Packager for PS4 Launcher

This script helps package a compiled HaxeFlixel game for use with the PS4 launcher.
It creates the proper directory structure and generates required files.
"""

import os
import sys
import shutil
import argparse
import subprocess
from pathlib import Path

def create_param_sfo(output_path, title_id, title, version="01.00", category="HG"):
    """Create a param.sfo file for PS4."""
    content = f'''<?xml version="1.0" encoding="utf-8"?>
<paramsfo>
  <param key="TITLE_ID" value="{title_id}" />
  <param key="TITLE" value="{title}" />
  <param key="VERSION" value="{version}" />
  <param key="CATEGORY" value="{category}" />
  <param key="PARENTAL_LEVEL" value="1" />
  <param key="RESOLUTION" value="1920x1080" />
</paramsfo>'''
    with open(output_path, 'w') as f:
        f.write(content)
    print(f"Created param.sfo: {output_path}")

def create_default_icon(output_path, size=512):
    """Create a default icon using ImageMagick or PIL if available."""
    try:
        from PIL import Image, ImageDraw, ImageFont
        img = Image.new('RGBA', (size, size), (26, 26, 46, 255))
        draw = ImageDraw.Draw(img)
        # Draw circle
        draw.ellipse([50, 50, size-50, size-50], fill=(80, 120, 200, 255))
        # Draw text
        try:
            font = ImageFont.truetype("arial.ttf", size//4)
        except:
            font = ImageFont.load_default()
        text = "HxF"
        bbox = draw.textbbox((0, 0), text, font=font)
        text_width = bbox[2] - bbox[0]
        text_height = bbox[3] - bbox[1]
        draw.text(((size - text_width) // 2, (size - text_height) // 2), text, fill=(255, 255, 255, 255), font=font)
        img.save(output_path)
        print(f"Created default icon: {output_path}")
        return True
    except ImportError:
        pass

    try:
        # Try ImageMagick
        subprocess.run([
            'convert', '-size', f'{size}x{size}', 'xc:#1a1a2e',
            '-fill', '#5078c8', '-draw', f'circle {size//2},{size//2} {size//2},{size//4}',
            '-fill', '#ffffff', '-font', 'DejaVu-Sans-Bold', '-pointsize', str(size//4),
            '-gravity', 'center', '-annotate', '+0+20', 'HxF',
            output_path
        ], check=True, capture_output=True)
        print(f"Created default icon with ImageMagick: {output_path}")
        return True
    except (subprocess.CalledProcessError, FileNotFoundError):
        pass

    print(f"Warning: Could not create icon. Please add icon0.png manually to {output_path}")
    return False

def find_executable(game_path):
    """Find the game executable in the build output."""
    # Common locations and names
    search_paths = [
        game_path,
        os.path.join(game_path, 'bin'),
        os.path.join(game_path, 'build', 'ps4'),
        os.path.join(game_path, 'export', 'ps4'),
        os.path.join(game_path, 'Export', 'ps4'),
    ]

    exec_names = ['eboot.bin', 'game.elf', 'main.elf', 'app.elf', 'hxf_game.elf']

    for search_path in search_paths:
        if not os.path.exists(search_path):
            continue
        for name in exec_names:
            full_path = os.path.join(search_path, name)
            if os.path.exists(full_path):
                return full_path

    # Search recursively for any ELF/bin file
    for root, dirs, files in os.walk(game_path):
        for file in files:
            ext = os.path.splitext(file)[1].lower()
            if ext in ['.elf', '.bin', '.prx', '.self']:
                return os.path.join(root, file)

    return None

def package_game(source_path, output_path, title_id, title, icon_path=None):
    """Package a HaxeFlixel game for PS4 launcher."""
    source = Path(source_path).resolve()
    output = Path(output_path).resolve()

    if not source.exists():
        print(f"Error: Source path does not exist: {source}")
        return False

    print(f"Packaging game from: {source}")
    print(f"Output to: {output}")

    # Create output directory
    output.mkdir(parents=True, exist_ok=True)

    # Find executable
    exec_path = find_executable(str(source))
    if not exec_path:
        print("Error: Could not find game executable. Make sure the game is compiled for PS4.")
        return False

    print(f"Found executable: {exec_path}")

    # Copy executable as eboot.bin
    shutil.copy2(exec_path, output / 'eboot.bin')
    print(f"Copied executable to: {output / 'eboot.bin'}")

    # Copy assets
    assets_src = source / 'assets'
    if assets_src.exists():
        assets_dst = output / 'assets'
        if assets_dst.exists():
            shutil.rmtree(assets_dst)
        shutil.copytree(assets_src, assets_dst)
        print(f"Copied assets to: {assets_dst}")
    else:
        print("Warning: No assets folder found. Game may not run correctly.")

    # Copy libs if they exist
    libs_src = source / 'lib'
    if libs_src.exists():
        libs_dst = output / 'lib'
        if libs_dst.exists():
            shutil.rmtree(libs_dst)
        shutil.copytree(libs_src, libs_dst)
        print(f"Copied libraries to: {libs_dst}")

    # Create param.sfo
    create_param_sfo(output / 'param.sfo', title_id, title)

    # Handle icon
    if icon_path and os.path.exists(icon_path):
        shutil.copy2(icon_path, output / 'icon0.png')
        print(f"Copied icon from: {icon_path}")
    else:
        # Look for icon in source
        for icon_name in ['icon0.png', 'icon.png', 'icon.jpg', 'assets/icon.png']:
            icon_src = source / icon_name
            if icon_src.exists():
                shutil.copy2(icon_src, output / 'icon0.png')
                print(f"Copied icon from: {icon_src}")
                break
        else:
            # Create default
            create_default_icon(output / 'icon0.png')

    # Create readme
    readme_content = f'''# {title} - PS4 Launcher Package

This game is packaged for the HaxeFlixel PS4 Launcher.

## Installation

1. Copy this entire folder to:
   - USB: /mnt/usb0/games/{output.name}/
   - Internal: /data/hxf_launcher/games/{output.name}/

2. Launch the HaxeFlixel Launcher on PS4

3. Navigate to this game and press X to launch

## Details

- Title ID: {title_id}
- Title: {title}
- Version: 01.00

## Required Files

- eboot.bin - Main executable
- param.sfo - PS4 metadata
- icon0.png - 512x512 icon
- assets/ - Game assets
- lib/ - Shared libraries (if needed)

Generated by HaxeFlixel PS4 Launcher Packager
'''
    with open(output / 'README.txt', 'w') as f:
        f.write(readme_content)

    print(f"\nGame packaged successfully at: {output}")
    print(f"Folder name: {output.name}")
    return True

def main():
    parser = argparse.ArgumentParser(description='Package HaxeFlixel game for PS4 Launcher')
    parser.add_argument('source', help='Path to compiled game (lime build output)')
    parser.add_argument('-o', '--output', help='Output directory', default='./packaged_game')
    parser.add_argument('--title-id', required=True, help='PS4 Title ID (e.g., HXFGAME001)')
    parser.add_argument('--title', required=True, help='Game title')
    parser.add_argument('--icon', help='Path to icon0.png (512x512)')
    parser.add_argument('--version', default='01.00', help='Game version')

    args = parser.parse_args()

    success = package_game(
        args.source,
        args.output,
        args.title_id,
        args.title,
        args.icon
    )

    sys.exit(0 if success else 1)

if __name__ == '__main__':
    main()