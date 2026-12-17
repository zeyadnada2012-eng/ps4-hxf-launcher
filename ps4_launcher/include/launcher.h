#pragma once

#include <string>
#include <vector>
#include <memory>

namespace ps4launcher {

struct GameInfo {
    std::string name;
    std::string path;
    std::string executable;
    std::string icon_path;
    std::string description;
    bool is_haxeflixel;
    size_t size_bytes;
};

class Launcher {
public:
    Launcher();
    ~Launcher();

    bool initialize();
    void shutdown();
    void run();

private:
    void scanForGames();
    void renderUI();
    void handleInput();
    void launchGame(const GameInfo& game);
    bool copyGameToLauncherFolder(const GameInfo& game);
    void refreshGameList();

    std::vector<GameInfo> games_;
    size_t selected_index_;
    bool running_;
    bool needs_refresh_;

    // Paths
    std::string launcher_base_path_;
    std::string games_source_path_;
    std::string games_dest_path_;
};

} // namespace ps4launcher