#pragma once

#include <orbisPad.h>
#include <functional>

namespace ps4launcher {

enum class InputAction {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    SELECT,
    BACK,
    OPTIONS,
    REFRESH,
    COPY_GAME,
    LAUNCH_GAME,
    QUIT,
    NONE
};

class InputHandler {
public:
    InputHandler();
    ~InputHandler();

    bool initialize();
    void shutdown();
    void update();

    InputAction getAction();
    bool isPressed(int button);
    bool isJustPressed(int button);
    bool isJustReleased(int button);
    float getAnalogX(int stick); // 0 = left, 1 = right
    float getAnalogY(int stick);

    // Callbacks
    using ActionCallback = std::function<void(InputAction)>;
    void setActionCallback(ActionCallback callback);

private:
    OrbisPadData pad_data_;
    OrbisPadData prev_pad_data_;
    bool initialized_;
    ActionCallback action_callback_;

    InputAction translatePadInput();
    bool checkButtonPressed(int button);
    bool checkButtonJustPressed(int button);
    bool checkButtonJustReleased(int button);
};

} // namespace ps4launcher