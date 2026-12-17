#pragma once

#include "launcher.h"
#include <string>
#include <vector>

namespace ps4launcher {

class GameScanner {
public:
    GameScanner();
    ~GameScanner();

    std::vector<GameInfo> scanDirectory(const std::string& path);
    bool isHaxeFlixelGame(const std::string& path);
    GameInfo extractGameInfo(const std::string& path);
    std::string findExecutable(const std::string& game_path);
    std::string findIcon(const std::string& game_path);
    std::string readDescription(const std::string& game_path);

private:
    bool hasHaxeFlixelSignature(const std::string& path);
    bool checkForLimeNDLL(const std::string& path);
    bool checkForHXCPP(const std::string& path);
    size_t getDirectorySize(const std::string& path);
};

} // namespace ps4launcher