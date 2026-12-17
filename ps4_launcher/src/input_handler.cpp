#include "input_handler.h"

#include <orbisPad.h>
#include <debugnet.h>

namespace ps4launcher {

InputHandler::InputHandler()
    : initialized_(false)
    , action_callback_(nullptr) {
    memset(&pad_data_, 0, sizeof(OrbisPadData));
    memset(&prev_pad_data_, 0, sizeof(OrbisPadData));
}

InputHandler::~InputHandler() {
    shutdown();
}

bool InputHandler::initialize() {
    int ret = orbisPadInit();
    if (ret < 0) {
        debugNetPrintf(ERROR, "[InputHandler] Failed to initialize orbisPad: %d\n", ret);
        return false;
    }

    initialized_ = true;
    debugNetPrintf(INFO, "[InputHandler] Initialized\n");
    return true;
}

void InputHandler::shutdown() {
    if (initialized_) {
        orbisPadFinish();
        initialized_ = false;
    }
}

void InputHandler::update() {
    if (!initialized_) return;

    // Save previous state
    prev_pad_data_ = pad_data_;

    // Get current pad state
    orbisPadGetData(0, &pad_data_);
}

InputAction InputHandler::getAction() {
    return translatePadInput();
}

bool InputHandler::isPressed(int button) {
    return checkButtonPressed(button);
}

bool InputHandler::isJustPressed(int button) {
    return checkButtonJustPressed(button);
}

bool InputHandler::isJustReleased(int button) {
    return checkButtonJustReleased(button);
}

float InputHandler::getAnalogX(int stick) {
    if (stick == 0) { // Left stick
        return static_cast<float>(pad_data_.leftStick.x) / 128.0f - 1.0f;
    } else { // Right stick
        return static_cast<float>(pad_data_.rightStick.x) / 128.0f - 1.0f;
    }
}

float InputHandler::getAnalogY(int stick) {
    if (stick == 0) { // Left stick
        return static_cast<float>(pad_data_.leftStick.y) / 128.0f - 1.0f;
    } else { // Right stick
        return static_cast<float>(pad_data_.rightStick.y) / 128.0f - 1.0f;
    }
}

void InputHandler::setActionCallback(ActionCallback callback) {
    action_callback_ = callback;
}

InputAction InputHandler::translatePadInput() {
    InputAction action = InputAction::NONE;

    // D-Pad / Left Stick for navigation
    if (checkButtonJustPressed(ORBIS_PAD_UP) || getAnalogY(0) < -0.5f) {
        action = InputAction::UP;
    } else if (checkButtonJustPressed(ORBIS_PAD_DOWN) || getAnalogY(0) > 0.5f) {
        action = InputAction::DOWN;
    } else if (checkButtonJustPressed(ORBIS_PAD_LEFT) || getAnalogX(0) < -0.5f) {
        action = InputAction::LEFT;
    } else if (checkButtonJustPressed(ORBIS_PAD_RIGHT) || getAnalogX(0) > 0.5f) {
        action = InputAction::RIGHT;
    }
    // Cross (X) - Select/Launch
    else if (checkButtonJustPressed(ORBIS_PAD_CROSS)) {
        action = InputAction::SELECT;
    }
    // Circle (O) - Back
    else if (checkButtonJustPressed(ORBIS_PAD_CIRCLE)) {
        action = InputAction::BACK;
    }
    // Square ([]) - Copy game
    else if (checkButtonJustPressed(ORBIS_PAD_SQUARE)) {
        action = InputAction::COPY_GAME;
    }
    // Triangle - Launch game
    else if (checkButtonJustPressed(ORBIS_PAD_TRIANGLE)) {
        action = InputAction::LAUNCH_GAME;
    }
    // Options - Refresh
    else if (checkButtonJustPressed(ORBIS_PAD_OPTIONS)) {
        action = InputAction::REFRESH;
    }
    // PS Button - Quit
    else if (checkButtonJustPressed(ORBIS_PAD_PS)) {
        action = InputAction::QUIT;
    }

    if (action != InputAction::NONE && action_callback_) {
        action_callback_(action);
    }

    return action;
}

bool InputHandler::checkButtonPressed(int button) {
    return (pad_data_.buttons & button) != 0;
}

bool InputHandler::checkButtonJustPressed(int button) {
    return (pad_data_.buttons & button) && !(prev_pad_data_.buttons & button);
}

bool InputHandler::checkButtonJustReleased(int button) {
    return !(pad_data_.buttons & button) && (prev_pad_data_.buttons & button);
}

} // namespace ps4launcher