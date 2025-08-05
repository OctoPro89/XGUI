#include "Window/Win32Window.h"
#include <stdio.h>
#include <crtdbg.h>

#include <XGUI/xgui.h>
#include <XGUI/xgui_bitmap_font.h>
#include <XGUI/asset_loader.h>

void HandleEvent(UINT msg, WPARAM wParam, LPARAM lParam)
{}

void KeyCallbackFunc(int vkCode, bool isPressed)
{}


int main() {
    Win32Window window("XGUI Demo", 800, 600);
    window.Show();
    if (!window.SetupGLContext())
    {
        MessageBoxA(NULL, "Failed to initialize OpenGL", "", MB_OK);
        return -1;
    }

    // xgui::init();
    if (!xgui::renderer2D_init(800, 600)) {
        return -1;
    }

    /*
    xgui::bitmapFont font{};
    font.texture_id = xgui::asset_loader_load_texture_from_tga("font_en.tga");
    font.glyph_width = 5;
    font.glyph_height = 7;
    font.atlas_columns = 12;
    font.atlas_rows = 8;
    font.space_width = 1.0f;
    font.kerning = 1.2f;
    */

    while (!window.ShouldClose())
    {
        window.PollEvents();

        // Process input
        /*
        xgui::InputState input{};
        input.mouse_clicked[0] = window.IsMouseButtonDown(0);
        input.mouse_clicked[1] = window.IsMouseButtonDown(1);
        input.mouse_clicked[2] = window.IsMouseButtonDown(2);

        int x = 0, y = 0;
        window.GetMousePosition(x, y);
        input.mouse_pos.x = (float)x;
        input.mouse_pos.y = (float)y;

        // Begin frame
        xgui::beginFrame(input);

        xgui::Style btnStyle{};
        btnStyle.corner_radius = 15.0f;

        xgui::Context::get().style = btnStyle;

        if (xgui::button("Click me!", (float)x, (float)y, 200.0f, 200.0f))
        {
            printf("Button clicked!\n");
        }
        
        xgui::endFrame();

        */

        xgui::renderer2D_begin_batch();

        xgui::renderer2D_draw_quad(200.0f, 200.0f, 50.0f, 50.0f, -1, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f);

        // xgui::renderer2D_draw_bitmap_text(100.0f, 100.0f, 16.0f, "Click me!", font, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f);

        xgui::renderer2D_end_batch();
        xgui::renderer2D_flush();

        window.SwapDC();
    }

    xgui::shutdown();

    _CrtDumpMemoryLeaks();
    return 0;
}