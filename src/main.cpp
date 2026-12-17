#include <ps4link.h>
#include <ps4sdk.h>
#include <debugnet.h>
#include <orbis2d.h>
#include <orbisAudio.h>
#include <orbisPad.h>
#include <orbisKeyboard.h>
#include <orbisFile.h>
#include <orbisGl.h>
#include <orbisNfs.h>

#include "launcher.h"
#include "game_scanner.h"
#include "file_operations.h"
#include "ui_renderer.h"
#include "input_handler.h"

#include <iostream>
#include <string>
#include <vector>

using namespace ps4launcher;

int main(int argc, char* argv[]) {
    // Initialize debug logging
    debugNetInit("192.168.1.100", 18194, 1);
    debugNetPrintf(DEBUG, "[HxF Launcher] Starting HaxeFlixel PS4 Launcher v1.0.0\n");

    // Initialize PS4 systems
    if (orbisFileInit() < 0) {
        debugNetPrintf(ERROR, "[HxF Launcher] Failed to initialize orbisFile\n");
        return -1;
    }

    if (orbisPadInit() < 0) {
        debugNetPrintf(ERROR, "[HxF Launcher] Failed to initialize orbisPad\n");
        return -1;
    }

    if (orbisKeyboardInit() < 0) {
        debugNetPrintf(ERROR, "[HxF Launcher] Failed to initialize orbisKeyboard\n");
    }

    if (orbisAudioInit() < 0) {
        debugNetPrintf(ERROR, "[HxF Launcher] Failed to initialize orbisAudio\n");
    }

    if (orbisGlInit(1920, 1080) < 0) {
        debugNetPrintf(ERROR, "[HxF Launcher] Failed to initialize orbisGl\n");
        return -1;
    }

    if (orbis2dInit() < 0) {
        debugNetPrintf(ERROR, "[HxF Launcher] Failed to initialize orbis2d\n");
        return -1;
    }

    // Initialize NFS for network file access (optional)
    orbisNfsInit(0);

    debugNetPrintf(INFO, "[HxF Launcher] All systems initialized successfully\n");

    // Create and run launcher
    Launcher launcher;
    if (launcher.initialize()) {
        launcher.run();
    } else {
        debugNetPrintf(ERROR, "[HxF Launcher] Failed to initialize launcher\n");
    }

    // Cleanup
    launcher.shutdown();

    orbis2dFinish();
    orbisGlFinish();
    orbisAudioFinish();
    orbisKeyboardFinish();
    orbisPadFinish();
    orbisFileFinish();
    orbisNfsFinish();

    debugNetPrintf(DEBUG, "[HxF Launcher] Shutdown complete\n");
    debugNetFinish();

    return 0;
}