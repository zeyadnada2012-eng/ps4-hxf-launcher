#include "ui_renderer.h"
#include "launcher.h"

#include <orbis2d.h>
#include <debugnet.h>
#include <png.h>
#include <freetype/freetype.h>

#include <string>
#include <vector>

namespace ps4launcher {

UIRenderer::UIRenderer()
    : context_(nullptr)
    , background_texture_(nullptr)
    , screen_width_(1920)
    , screen_height_(1080)
    , font_size_(24)
    , current_color_(0xFFFFFFFF) {
}

UIRenderer::~UIRenderer() {
    shutdown();
}

bool UIRenderer::initialize(int width, int height) {
    screen_width_ = width;
    screen_height_ = height;

    context_ = orbis2dCreateContext(width, height);
    if (!context_) {
        debugNetPrintf(ERROR, "[UIRenderer] Failed to create 2D context\n");
        return false;
    }

    // Load default background
    background_texture_ = orbis2dLoadPNG("/data/hxf_launcher/assets/background.png");
    if (!background_texture_) {
        // Create a default gradient background
        background_texture_ = createDefaultBackground();
    }

    debugNetPrintf(INFO, "[UIRenderer] Initialized (%dx%d)\n", width, height);
    return true;
}

void UIRenderer::shutdown() {
    if (background_texture_) {
        orbis2dDestroyTexture(background_texture_);
        background_texture_ = nullptr;
    }

    if (context_) {
        orbis2dDestroyContext(context_);
        context_ = nullptr;
    }
}

void UIRenderer::beginFrame() {
    orbis2dStartDrawing(context_);
    orbis2dClear(context_, 0xFF1a1a2e); // Dark blue background
}

void UIRenderer::endFrame() {
    orbis2dFinishDrawing(context_);
}

void UIRenderer::drawBackground() {
    if (background_texture_) {
        drawTexture(background_texture_, 0, 0, screen_width_, screen_height_);
    } else {
        // Draw gradient background
        for (int y = 0; y < screen_height_; y++) {
            float t = static_cast<float>(y) / screen_height_;
            uint8_t r = static_cast<uint8_t>(26 + t * 20);
            uint8_t g = static_cast<uint8_t>(26 + t * 10);
            uint8_t b = static_cast<uint8_t>(46 + t * 30);
            drawRect(0, y, screen_width_, 1, makeColor(r, g, b));
        }
    }
}

void UIRenderer::drawGameList(const std::vector<GameInfo>& games, size_t selected_index) {
    const int list_x = 50;
    const int list_y = 120;
    const int item_height = 60;
    const int max_visible = 12;

    int start_index = 0;
    if (selected_index >= max_visible) {
        start_index = selected_index - max_visible + 1;
    }

    int end_index = std::min(start_index + max_visible, static_cast<int>(games.size()));

    for (int i = start_index; i < end_index; i++) {
        int y = list_y + (i - start_index) * item_height;
        bool is_selected = (static_cast<size_t>(i) == selected_index);

        // Selection highlight
        if (is_selected) {
            drawRect(list_x - 10, y - 5, 500, item_height, makeColor(80, 120, 200, 180));
        }

        // Game icon placeholder
        drawRect(list_x, y, 50, 50, makeColor(100, 100, 120));

        // Game name
        drawText(list_x + 65, y + 5, games[i].name, is_selected ? 0xFFFFFFFF : 0xFFCCCCCC);

        // Game path (truncated)
        std::string path_display = games[i].path;
        if (path_display.length() > 40) {
            path_display = "..." + path_display.substr(path_display.length() - 37);
        }
        drawText(list_x + 65, y + 28, path_display, 0xFF888888);
    }

    // Scroll indicator
    if (games.size() > max_visible) {
        float scroll_pos = static_cast<float>(start_index) / (games.size() - max_visible);
        int scroll_bar_height = max_visible * item_height;
        int scroll_handle_height = std::max(30, static_cast<int>(scroll_bar_height * max_visible / games.size()));
        int scroll_y = list_y + static_cast<int>(scroll_pos * (scroll_bar_height - scroll_handle_height));

        drawRect(screen_width_ - 30, list_y, 10, scroll_bar_height, makeColor(60, 60, 80));
        drawRect(screen_width_ - 30, scroll_y, 10, scroll_handle_height, makeColor(120, 160, 220));
    }
}

void UIRenderer::drawGameDetails(const GameInfo& game) {
    const int detail_x = 600;
    const int detail_y = 120;
    const int detail_width = 600;

    // Draw detail panel background
    drawRect(detail_x - 20, detail_y - 20, detail_width + 40, 500, makeColor(30, 30, 50, 200));

    // Game icon
    if (!game.icon_path.empty() && fileExists(game.icon_path)) {
        Orbis2dTexture* icon = orbis2dLoadPNG(game.icon_path.c_str());
        if (icon) {
            drawTexture(icon, detail_x, detail_y, 128, 128);
            orbis2dDestroyTexture(icon);
        } else {
            drawRect(detail_x, detail_y, 128, 128, makeColor(100, 100, 120));
        }
    } else {
        drawRect(detail_x, detail_y, 128, 128, makeColor(100, 100, 120));
        drawText(detail_x + 20, detail_y + 50, "ICON", makeColor(180, 180, 200));
    }

    // Game info
    int text_y = detail_y;
    drawText(detail_x + 150, text_y, game.name, 0xFFFFFFFF);
    text_y += 35;

    drawText(detail_x, text_y, "Path: " + game.path, 0xFFCCCCCC);
    text_y += 25;

    drawText(detail_x, text_y, "Type: " + std::string(game.is_haxeflixel ? "HaxeFlixel" : "Unknown"), 0xFFCCCCCC);
    text_y += 25;

    // Format size
    std::string size_str;
    double size_mb = game.size_bytes / (1024.0 * 1024.0);
    if (size_mb >= 1024) {
        size_str = std::to_string(size_mb / 1024.0).substr(0, 5) + " GB";
    } else {
        size_str = std::to_string(size_mb).substr(0, 5) + " MB";
    }
    drawText(detail_x, text_y, "Size: " + size_str, 0xFFCCCCCC);
    text_y += 25;

    if (!game.executable.empty()) {
        drawText(detail_x, text_y, "Executable: " + getFileName(game.executable), 0xFF88FF88);
        text_y += 25;
    } else {
        drawText(detail_x, text_y, "Executable: Not found (needs compilation)", 0xFFFF8888);
        text_y += 25;
    }

    text_y += 10;
    drawText(detail_x, text_y, "Description:", 0xFFAAAAAA);
    text_y += 25;

    // Wrap description text
    std::string desc = game.description;
    const int max_width = detail_width - 20;
    size_t start = 0;
    while (start < desc.length()) {
        size_t end = start;
        int line_width = 0;
        while (end < desc.length() && line_width < max_width) {
            line_width += font_size_ * 0.6;
            end++;
        }
        if (end < desc.length()) {
            // Find last space
            size_t space = desc.find_last_of(' ', end);
            if (space > start) end = space;
        }
        drawText(detail_x, text_y, desc.substr(start, end - start), 0xFFDDDDDD);
        text_y += 22;
        start = end;
        while (start < desc.length() && desc[start] == ' ') start++;
    }

    // Controls hint
    text_y += 20;
    drawText(detail_x, text_y, "X: Launch  |  []: Copy to Launcher  |  O: Back", makeColor(150, 200, 150));
}

void UIRenderer::drawHeader(const std::string& title) {
    drawRect(0, 0, screen_width_, 80, makeColor(20, 20, 40, 230));
    drawRect(0, 80, screen_width_, 2, makeColor(80, 120, 200));

    drawText(50, 22, title, 0xFFFFFFFF, 36);

    // Version
    drawText(screen_width_ - 200, 22, "v1.0.0", makeColor(120, 160, 220), 24);
}

void UIRenderer::drawFooter(const std::string& controls) {
    drawRect(0, screen_height_ - 60, screen_width_, 60, makeColor(20, 20, 40, 230));
    drawRect(0, screen_height_ - 60, screen_width_, 2, makeColor(80, 120, 200));

    drawText(50, screen_height_ - 40, controls, makeColor(180, 180, 200), 20);
}

void UIRenderer::drawProgressBar(float progress, const std::string& label) {
    int bar_width = 600;
    int bar_height = 30;
    int x = (screen_width_ - bar_width) / 2;
    int y = (screen_height_ - bar_height) / 2;

    // Background
    drawRect(x - 10, y - 40, bar_width + 20, bar_height + 60, makeColor(30, 30, 50, 220));

    // Label
    drawText(x, y - 30, label, 0xFFFFFFFF);

    // Progress bar background
    drawRect(x, y, bar_width, bar_height, makeColor(60, 60, 80));

    // Progress bar fill
    int fill_width = static_cast<int>(bar_width * std::clamp(progress, 0.0f, 1.0f));
    drawRect(x, y, fill_width, bar_height, makeColor(80, 180, 100));

    // Percentage text
    std::string percent = std::to_string(static_cast<int>(progress * 100)) + "%";
    drawText(x + bar_width / 2 - 20, y + 5, percent, 0xFFFFFFFF);
}

void UIRenderer::drawMessageBox(const std::string& title, const std::string& message) {
    int box_width = 700;
    int box_height = 300;
    int x = (screen_width_ - box_width) / 2;
    int y = (screen_height_ - box_height) / 2;

    // Background overlay
    drawRect(0, 0, screen_width_, screen_height_, makeColor(0, 0, 0, 180));

    // Message box
    drawRect(x, y, box_width, box_height, makeColor(40, 40, 60, 240));
    drawRect(x, y, box_width, 2, makeColor(80, 120, 200));

    // Title
    drawText(x + 20, y + 20, title, 0xFFFFFFFF, 28);

    // Message (word wrapped)
    int text_y = y + 70;
    std::string msg = message;
    size_t start = 0;
    while (start < msg.length()) {
        size_t end = start;
        int line_width = 0;
        while (end < msg.length() && line_width < box_width - 40) {
            if (msg[end] == '\n') break;
            line_width += font_size_ * 0.6;
            end++;
        }
        if (end < msg.length() && msg[end] == '\n') end++;
        drawText(x + 20, text_y, msg.substr(start, end - start), 0xFFDDDDDD);
        text_y += font_size_ + 4;
        start = end;
    }
}

void UIRenderer::drawLoadingScreen(const std::string& message) {
    drawBackground();

    int x = (screen_width_ - 400) / 2;
    int y = (screen_height_ - 150) / 2;

    drawRect(x - 20, y - 20, 440, 190, makeColor(30, 30, 50, 230));
    drawRect(x - 20, y - 20, 440, 2, makeColor(80, 120, 200));

    drawText(x + 20, y + 20, "Loading...", 0xFFFFFFFF, 32);
    drawText(x + 20, y + 80, message, 0xFFCCCCCC, 24);

    // Spinner animation would go here
    drawRect(x + 180, y + 130, 40, 4, makeColor(80, 180, 100));
}

void UIRenderer::setFontSize(int size) {
    font_size_ = size;
}

void UIRenderer::setColor(uint32_t color) {
    current_color_ = color;
}

void UIRenderer::drawText(int x, int y, const std::string& text, uint32_t color, int size) {
    // This is a simplified implementation
    // In a real implementation, you'd use FreeType or orbis2d text rendering
    // For now, we'll use a placeholder
    orbis2dDrawText(context_, x, y, text.c_str(), color, size > 0 ? size : font_size_);
}

void UIRenderer::drawRect(int x, int y, int w, int h, uint32_t color) {
    orbis2dDrawRect(context_, x, y, w, h, color);
}

void UIRenderer::drawTexture(Orbis2dTexture* texture, int x, int y, int w, int h) {
    if (texture) {
        orbis2dDrawTexture(context_, texture, x, y, w, h);
    }
}

uint32_t UIRenderer::makeColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    return (a << 24) | (r << 16) | (g << 8) | b;
}

Orbis2dTexture* UIRenderer::createDefaultBackground() {
    // Create a simple gradient texture programmatically
    // This is a placeholder - in reality you'd generate a proper texture
    return nullptr;
}

bool UIRenderer::fileExists(const std::string& path) {
    FILE* f = fopen(path.c_str(), "r");
    if (f) {
        fclose(f);
        return true;
    }
    return false;
}

} // namespace ps4launcher