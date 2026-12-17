#include "game_scanner.h"
#include "file_operations.h"

#include <orbisFile.h>
#include <debugnet.h>

#include <algorithm>
#include <fstream>
#include <sstream>

namespace ps4launcher {

GameScanner::GameScanner() {
}

GameScanner::~GameScanner() {
}

std::vector<GameInfo> GameScanner::scanDirectory(const std::string& path) {
    std::vector<GameInfo> games;

    if (!file_ops_.directoryExists(path)) {
        debugNetPrintf(WARNING, "[GameScanner] Directory does not exist: %s\n", path.c_str());
        return games;
    }

    auto entries = file_ops_.listDirectory(path);
    for (const auto& entry : entries) {
        std::string full_path = path + "/" + entry;

        if (file_ops_.isDirectory(full_path)) {
            if (isHaxeFlixelGame(full_path)) {
                GameInfo info = extractGameInfo(full_path);
                if (!info.name.empty()) {
                    games.push_back(info);
                }
            }
        }
    }

    return games;
}

bool GameScanner::isHaxeFlixelGame(const std::string& path) {
    // Check for HaxeFlixel/Lime signatures
    return hasHaxeFlixelSignature(path) ||
           checkForLimeNDLL(path) ||
           checkForHXCPP(path);
}

bool GameScanner::hasHaxeFlixelSignature(const std::string& path) {
    // Check for typical HaxeFlixel project files
    std::vector<std::string> signatures = {
        "project.xml",
        "Project.xml",
        "lime-project.xml",
        "haxelib.json",
        "flixel.txt",
        "haxe_game.hx",
        "Main.hx",
        "ApplicationMain.hx"
    };

    for (const auto& sig : signatures) {
        if (file_ops_.fileExists(path + "/" + sig)) {
            return true;
           }
    }

    // Check for compiled output signatures
    std::vector<std::string> compiled_signatures = {
        "lime.ndll",
        "liblime.so",
        "libopenfl.so",
        "libflixel.so",
        "hxcpp.h"
    };

    for (const auto& sig : compiled_signatures) {
        if (file_ops_.fileExists(path + "/" + sig)) {
            return true;
        }
    }

    return false;
}

bool GameScanner::checkForLimeNDLL(const std::string& path) {
    // Check for lime.ndll which is a strong indicator of HaxeFlixel/Lime
    return file_ops_.fileExists(path + "/lime.ndll") ||
           file_ops_.fileExists(path + "/liblime.ndll");
}

bool GameScanner::checkForHXCPP(const std::string& path) {
    // Check for hxcpp compilation artifacts
    return file_ops_.fileExists(path + "/hxcpp.h") ||
           file_ops_.fileExists(path + "/include/hxcpp.h") ||
           file_ops_.directoryExists(path + "/obj") ||
           file_ops_.directoryExists(path + "/bin");
}

GameInfo GameScanner::extractGameInfo(const std::string& path) {
    GameInfo info;
    info.path = path;
    info.name = file_ops_.getFileName(path);
    info.executable = findExecutable(path);
    info.icon_path = findIcon(path);
    info.description = readDescription(path);
    info.is_haxeflixel = isHaxeFlixelGame(path);
    info.size_bytes = getDirectorySize(path);
    return info;
}

std::string GameScanner::findExecutable(const std::string& game_path) {
    // Common executable names for HaxeFlixel games on PS4
    std::vector<std::string> exec_names = {
        "eboot.bin",
        "game.elf",
        "main.elf",
        "app.elf",
        "hxf_game.elf",
        "launcher.elf"
    };

    for (const auto& name : exec_names) {
        std::string full_path = game_path + "/" + name;
        if (file_ops_.fileExists(full_path)) {
            return full_path;
        }
    }

    // Check bin/ directory
    std::string bin_path = game_path + "/bin";
    if (file_ops_.directoryExists(bin_path)) {
        auto entries = file_ops_.listDirectory(bin_path);
        for (const auto& entry : entries) {
            std::string ext = file_ops_.getExtension(entry);
            if (ext == "elf" || ext == "bin" || ext == "prx" || ext == "self") {
                return bin_path + "/" + entry;
            }
        }
    }

    // Check for any executable in root
    auto entries = file_ops_.listDirectory(game_path);
    for (const auto& entry : entries) {
        std::string ext = file_ops_.getExtension(entry);
        if (ext == "elf" || ext == "bin" || ext == "prx" || ext == "self") {
            return game_path + "/" + entry;
        }
    }

    return "";
}

std::string GameScanner::findIcon(const std::string& game_path) {
    std::vector<std::string> icon_names = {
        "icon0.png",
        "icon.png",
        "icon.jpg",
        "icon.jpeg",
        "game_icon.png",
        "assets/icon.png",
        "assets/images/icon.png",
        "data/icon.png"
    };

    for (const auto& name : icon_names) {
        std::string full_path = game_path + "/" + name;
        if (file_ops_.fileExists(full_path)) {
            return full_path;
        }
    }

    return "";
}

std::string GameScanner::readDescription(const std::string& game_path) {
    std::vector<std::string> desc_files = {
        "description.txt",
        "readme.txt",
        "README.txt",
        "README.md",
        "game_info.txt",
        "info.txt"
    };

    for (const auto& file : desc_files) {
        std::string full_path = game_path + "/" + file;
        if (file_ops_.fileExists(full_path)) {
            // Read first few lines
            FILE* fp = fopen(full_path.c_str(), "r");
            if (fp) {
                char buffer[512];
                if (fgets(buffer, sizeof(buffer), fp)) {
                    fclose(fp);
                    std::string desc = buffer;
                    // Trim newline
                    desc.erase(std::remove(desc.begin(), desc.end(), '\n'), desc.end());
                    desc.erase(std::remove(desc.begin(), desc.end(), '\r'), desc.end());
                    return desc;
                }
                fclose(fp);
            }
        }
    }

    return "HaxeFlixel Game";
}

size_t GameScanner::getDirectorySize(const std::string& path) {
    size_t total_size = 0;

    auto entries = file_ops_.listDirectory(path);
    for (const auto& entry : entries) {
        std::string full_path = path + "/" + entry;
        if (file_ops_.isDirectory(full_path)) {
            total_size += getDirectorySize(full_path);
        } else {
            total_size += file_ops_.getFileSize(full_path);
        }
    }

    return total_size;
}

} // namespace ps4launcher