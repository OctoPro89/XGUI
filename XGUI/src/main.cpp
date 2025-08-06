#include "Window/Win32Window.h"
#include <stdio.h>
#include <crtdbg.h>

#include <XGUI/xgui.h>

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

    xgui::init();

    auto& ctx = xgui::Context::get();
    ctx.font_char_width = 50.0f;
    ctx.font_char_height = 50.0f;
    ctx.spacing = 1.2f;

    while (!window.ShouldClose())
    {
        window.PollEvents();

        // Process input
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

        ctx.style = btnStyle;

        if (xgui::button("Rounded button!", (float)x, (float)y, 200.0f, 100.0f))
        {
            printf("Button clicked!\n");
        }
        
        xgui::endFrame();
        
        window.SwapDC();
    }

    xgui::shutdown();

    _CrtDumpMemoryLeaks();
    return 0;
}