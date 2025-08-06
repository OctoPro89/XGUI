#ifndef XGUI_CORE_H
#define XGUI_CORE_H

#include "xgui.h"
#include <vector>
#include <string>
#include <functional>

namespace xgui
{
    // Forward declarations
    struct Context;
    struct Window;

    // Basic types
    struct Color { f32 r, g, b, a; };
    struct Rect { f32 x, y, w, h; };
    struct Vec2 { f32 x, y; };

    // Style settings
    struct Style
    {
        Color button_color = { 0.2f, 0.2f, 0.2f, 1.0f };
        Color button_hover_color = { 0.3f, 0.3f, 0.3f, 1.0f };
        Color button_active_color = { 0.1f, 0.1f, 0.1f, 1.0f };
        Color text_color = { 1.0f, 1.0f, 1.0f, 1.0f };
        f32 corner_radius = 4.0f;
        f32 padding = 8.0f;
        // Add more style parameters as needed
    };

    // Input state
    struct InputState
    {
        Vec2 mouse_pos;
        bool mouse_down[3] = { false, false, false }; // Left, Right, Middle
        bool mouse_clicked[3] = { false, false, false };
        // Add keyboard state if needed
    };

    // UI context (singleton)
    struct XAPI Context
    {
        Style style;
        InputState input;
        u32 hot_id = 0;
        u32 active_id = 0;
        Window* current_window = nullptr;

        // Rendering state
        u32 shader_program = 0;
        u32 text_shader_program = 0;

        u32 vao = 0;
        u32 vbo = 0;
        u32 ebo = 0;

        u32 text_vao = 0;
        u32 text_vbo = 0;
        u32 text_ebo = 0;

        // Matrix properties
        f32 screen_width = 800.0f;
        f32 screen_height = 600.0f;
        bool projection_updated = false;

        u32 font_texture = 0;
        f32 font_char_width = 8.0f;
        f32 font_char_height = 8.0f;
        f32 glyph_width = 5.0f;
        f32 glyph_height = 7.0f;
        f32 spacing = 1.0f;

        // Initialize the context
        static void init();
        static void shutdown();
        static Context& get();

    private:
        Context() = default;
        ~Context() = default;
    };

    // Initialize the UI system
    XAPI void init();

    // Shutdown the UI system
    XAPI void shutdown();

    // Begin a new frame (call at start of frame)
    XAPI void beginFrame(const InputState& input);

    // End frame (call at end of frame)
    XAPI void endFrame();

    // Begin a new window
    XAPI void beginWindow(const char* title, f32 x, f32 y, f32 w, f32 h);

    // End current window
    XAPI void endWindow();

    // Button control
    XAPI bool button(const char* label, f32 x, f32 y, f32 w = 100.0f, f32 h = 30.0f);

    // Helper functions
    namespace internal
    {
        u32 hashString(const char* str);
        bool isPointInRect(f32 x, f32 y, const Rect& rect);
        void renderRect(const Rect& rect, const Color& color, f32 corner_radius = 0.0f);
        void renderText(const char* text, f32 x, f32 y, const Color& color);
    }
}

#endif // XGUI_CORE_H