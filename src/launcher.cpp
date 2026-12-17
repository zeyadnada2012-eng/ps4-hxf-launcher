#include "launcher.h"
#include "game_scanner.h"
#include "file_operations.h"
#include "ui_renderer.h"
#include "input_handler.h"

#include <orbisFile.h>
#include <debugnet.h>

#include <algorithm>
#include <filesystem>
#include <chrono>
#include <thread>

namespace ps4launcher {

Launcher::Launcher()
    : selected_index_(0)
    , running_(true)
    , needs_refresh_(true)
    , launcher_base_path_("/data/hxf_launcher")
    , games_source_path_("/mnt/usb0/games")
    , games_dest_path_("/data/hxf_launcher/games") {
}

Launcher::~Launcher() {
    shutdown();
}

bool Launcher::initialize() {
    debugNetPrintf(INFO, "[Launcher] Initializing...\n");

    // Create base directories
    file_ops_.createDirectory(launcher_base_path_);
    file_ops_.createDirectory(games_dest_path_);
    file_ops_.createDirectory("/data/hxf_launcher/assets");

    // Initialize subsystems
    if (!ui_renderer_.initialize(1920, 1080)) {
        debugNetPrintf(ERROR, "[Launcher] Failed to initialize UI renderer\n");
        return false;
    }

    if (!input_handler_.initialize()) {
        debugNetPrintf(ERROR, "[Launcher] Failed to initialize input handler\n");
        return false;
    }

    // Set up callbacks
    input_handler_.setActionCallback([this](InputAction action) {
        handleInputAction(action);
    });

    file_ops_.setProgressCallback([this](float progress, const std::string& file) {
        ui_renderer_.drawProgressBar(progress, "Copying: " + file);
        ui_renderer_.endFrame();
    });

    // Initial game scan
    scanForGames();

    debugNetPrintf(INFO, "[Launcher] Initialization complete. Found %zu games\n", games_.size());
    return true;
}

void Launcher::shutdown() {
    debugNetPrintf(INFO, "[Launcher] Shutting down...\n");
    running_ = false;
    ui_renderer_.shutdown();
    input_handler_.shutdown();
}

void Launcher::run() {
    debugNetPrintf(INFO, "[Launcher] Starting main loop\n");

    while (running_) {
        input_handler_.update();

        if (needs_refresh_) {
            scanForGames();
            needs_refresh_ = false;
        }

        ui_renderer_.beginFrame();
        renderUI();
        ui_renderer_.endFrame();

        // Small delay to prevent 100% CPU usage
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

void Launcher::scanForGames() {
    debugNetPrintf(INFO, "[Launcher] Scanning for games in %s\n", games_source_path_.c_str());

    games_.clear();
    GameScanner scanner;
    games_ = scanner.scanDirectory(games_source_path_);

    // Also scan destination folder for already copied games
    auto dest_games = scanner.scanDirectory(games_dest_path_);
    games_.insert(games_.end(), dest_games.begin(), dest_games.end());

    // Sort alphabetically
    std::sort(games_.begin(), games_.end(),
        [](const GameInfo& a, const GameInfo& b) {
            return a.name < b.name;
        });

    if (selected_index_ >= games_.size() && !games_.empty()) {
        selected_index_ = games_.size() - 1;
    }

    debugNetPrintf(INFO, "[Launcher] Found %zu games total\n", games_.size());
}

void Launcher::renderUI() {
    ui_renderer_.drawBackground();
    ui_renderer_.drawHeader("HaxeFlixel PS4 Launcher");

    if (games_.empty()) {
        ui_renderer_.drawMessageBox("No Games Found",
            "Connect USB storage with HaxeFlixel games\n"
            "to /mnt/usb0/games or copy games to\n"
            "/data/hxf_launcher/games\n\n"
            "Press OPTIONS to refresh");
    } else {
        ui_renderer_.drawGameList(games_, selected_index_);
        if (selected_index_ < games_.size()) {
            ui_renderer_.drawGameDetails(games_[selected_index_]);
        }
    }

    ui_renderer_.drawFooter("D-Pad: Navigate | X: Launch/Copy | OPTIONS: Refresh | PS: Quit");
}

void Launcher::handleInput() {
    // Handled via callback
}

void Launcher::handleInputAction(InputAction action) {
    switch (action) {
        case InputAction::UP:
            if (selected_index_ > 0) selected_index_--;
            break;
        case InputAction::DOWN:
            if (!games_.empty() && selected_index_ < games_.size() - 1) selected_index_++;
            break;
        case InputAction::SELECT:
        case InputAction::LAUNCH_GAME:
            if (!games_.empty() && selected_index_ < games_.size()) {
                launchGame(games_[selected_index_]);
            }
            break;
        case InputAction::COPY_GAME:
            if (!games_.empty() && selected_index_ < games_.size()) {
                copyGameToLauncherFolder(games_[selected_index_]);
            }
            break;
        case InputAction::REFRESH:
            needs_refresh_ = true;
            break;
        case InputAction::QUIT:
            running_ = false;
            break;
        default:
            break;
    }
}

void Launcher::launchGame(const GameInfo& game) {
    debugNetPrintf(INFO, "[Launcher] Launching game: %s\n", game.name.c_str());

    ui_renderer_.drawLoadingScreen("Launching " + game.name + "...");

    // Determine executable path
    std::string exec_path = game.executable;
    if (exec_path.empty()) {
        exec_path = game.path + "/eboot.bin";
    }

    if (!file_ops_.fileExists(exec_path)) {
        ui_renderer_.drawMessageBox("Error", "Executable not found: " + exec_path);
        return;
    }

    // Launch the game using orbisExec or similar
    // This is a placeholder - actual implementation depends on PS4 SDK
    int result = orbisExec(exec_path.c_str(), nullptr, 0);
    if (result < 0) {
        debugNetPrintf(ERROR, "[Launcher] Failed to launch game: %d\n", result);
        ui_renderer_.drawMessageBox("Launch Failed",
            "Failed to launch " + game.name + "\nError code: " + std::to_string(result));
    }
}

bool Launcher::copyGameToLauncherFolder(const GameInfo& game) {
    debugNetPrintf(INFO, "[Launcher] Copying game: %s\n", game.name.c_str());

    ui_renderer_.drawLoadingScreen("Copying " + game.name + " to launcher folder...");

    std::string dest_path = games_dest_path_ + "/" + game.name;

    if (file_ops_.directoryExists(dest_path)) {
        // Ask user if they want to overwrite (simplified - just overwrite)
        file_ops_.removeDirectory(dest_path);
    }

    bool success = file_ops_.copyDirectory(game.path, dest_path);

    if (success) {
        debugNetPrintf(INFO, "[Launcher] Successfully copied %s\n", game.name.c_str());
        ui_renderer_.drawMessageBox("Success",
            game.name + " copied to launcher folder!\n"
            "It will now appear in the game list.");
        needs_refresh_ = true;
    } else {
        debugNetPrintf(ERROR, "[Launcher] Failed to copy %s\n", game.name.c_str());
        ui_renderer_.drawMessageBox("Error",
            "Failed to copy " + game.name + "\nCheck debug log for details.");
    }

    return success;
}

void Launcher::refreshGameList() {
    needs_refresh_ = true;
}

} // namespace ps4launcher