#pragma once

#include "launcher.h"
#include <orbis2d.h>
#include <vector>
#include <string>

namespace ps4launcher {

class UIRenderer {
public:
    UIRenderer();
    ~UIRenderer();

    bool initialize(int width, int height);
    void shutdown();

    void beginFrame();
    void endFrame();

    void drawBackground();
    void drawGameList(const std::vector<GameInfo>& games, size_t selected_index);
    void drawGameDetails(const GameInfo& game);
    void drawHeader(const std::string& title);
    void drawFooter(const std::string& controls);
    void drawProgressBar(float progress, const std::string& label);
    void drawMessageBox(const std::string& title, const std::string& message);
    void drawLoadingScreen(const std::string& message);

    void setFontSize(int size);
    void setColor(uint32_t color);

private:
    Orbis2dContext* context_;
    Orbis2dTexture* background_texture_;
    int screen_width_;
    int screen_height_;
    int font_size_;
    uint32_t current_color_;

    void drawText(int x, int y, const std::string& text, uint32_t color);
    void drawRect(int x, int y, int w, int h, uint32_t color);
    void drawTexture(Orbis2dTexture* texture, int x, int y, int w, int h);
    uint32_t makeColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
};

} // namespace ps4launcher