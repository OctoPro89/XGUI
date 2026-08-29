#include "Window/Win32window.h"
#include <stdio.h>
#include <crtdbg.h>

#include <XGUI/xgui.h>

char state_char = 0;
bool shift = false;
bool enter = false;
bool control = false;
bool left = false;
bool right = false;
bool backspace = false;
bool del = false;

const bool* m_keys = NULL;

Win32Window* window{};

wchar_t TranslateKeyToChar(UINT vkCode)
{
    BYTE keyboardState[256];
    GetKeyboardState(keyboardState); // get current state (shift, caps, etc.)

    keyboardState[VK_CONTROL] = false;
    keyboardState[VK_LCONTROL] = false;
    keyboardState[VK_RCONTROL] = false;

    wchar_t buff[5] = { 0 };
    int ret = ToUnicode(vkCode, MapVirtualKey(vkCode, MAPVK_VK_TO_VSC), keyboardState, buff, 4, 0);
    if (ret > 0)
        return buff[0];
    return 0;
}

void cb(int vkCode, bool isPressed)
{
    bool ctrl = m_keys[VK_CONTROL] || m_keys[VK_LCONTROL] || m_keys[VK_RCONTROL];
    bool shft = m_keys[VK_SHIFT] || m_keys[VK_LSHIFT] || m_keys[VK_RSHIFT];

    control = ctrl;
    shift = shft;
    enter = m_keys[VK_RETURN];
    left = m_keys[VK_LEFT];
    right = m_keys[VK_RIGHT];
    del = m_keys[VK_DELETE];
    backspace = m_keys[VK_BACK];

    // Ignore non-printable or control keys for text input
    if (!isPressed) return;

    wchar_t ch = TranslateKeyToChar(vkCode);
    if (ch != 0)
    {
        char c = (char)ch;
        state_char = c;
    }
}

void render()
{
    auto& ctx = xgui::Context::get();

    m_keys = window->GetKeyboardState();

    window->PollEvents();

    // Process input
    xgui::InputState input{};
    input.mouse_down[0] = window->IsMouseButtonDown(0);
    input.mouse_down[1] = window->IsMouseButtonDown(1);
    input.mouse_down[2] = window->IsMouseButtonDown(2);

    int x = 0, y = 0;
    window->GetMousePosition(x, y);
    input.mouse_pos.x = (float)x;
    input.mouse_pos.y = (float)y;
    input.mouse_wheel = window->GetMouseWheelDelta();

    input.input_char = control ? 0 : state_char;
    input.key_ctrl = control;
    input.key_enter = enter;
    input.key_shift = shift;
    input.key_left = left;
    input.key_right = right;
    input.key_c = state_char == 'c';
    input.key_x = state_char == 'x';
    input.key_v = state_char == 'v';
    input.key_a = state_char == 'a';
    input.key_delete = del;
    input.key_backspace = backspace;

    // Begin frame
    xgui::beginFrame(input);

    static bool fileMenuOpen = false;
    f32 file_x_off = 0.0f;

    xgui::menuBar(20.0f);
    if (xgui::menuBarItem("Menu Bar Item", &file_x_off)) {
        fileMenuOpen = !fileMenuOpen;
    }

    if (fileMenuOpen) {
        static xgui::MenuItem exportSubmenu[] = {
            { "Submenu Item 1" },
            { "Submenu Item 2" }
        };

        static xgui::MenuItem fileMenu[] = {
            { "Menu Item 1" },
            { "Menu Item 2", exportSubmenu, _countof(exportSubmenu) },
            { "Menu Item 3" }
        };

        int selected = xgui::menu(fileMenu, _countof(fileMenu), file_x_off, ctx.current_menu_bar.height);
        if (selected != -1) {
            int parent = XGUI_MENUBAR_PARENT(selected);
            int child = XGUI_MENUBAR_CHILD(selected);

            if (parent == 0) printf("Menu Item 1\n");
            if (parent == 2) printf("Menu Item 3\n");
            if (parent == 1 && child == 0) printf("Submenu Item 1\n");
            if (parent == 1 && child == 1) printf("Submenu Item 2\n");

            fileMenuOpen = false;
        }
    }

    xgui::beginWindow("XGUI Demo Window", 200.0f, 200.0f, 300.0f, 250.0f, true);

    xgui::WindowedUILayout wlayout{};
    wlayout.UIbegin(0.8f, 20.0f);

    if (wlayout.UIbutton("Button", 25.0f))
    {
        printf("Button pressed!\n");
    }

    static float volume = 0.5f;
    wlayout.UIslider("Slider", &volume, 0.0f, 1.0f, 25.0f);

    static char buffer[250];
    wlayout.UItextbox("Textbox##popup", &buffer[0], 250, 25.0f);

    static bool toggle = false;
    wlayout.UIcheckbox("Checkbox", &toggle, 25.0f);

    char cbuffer[50];

    snprintf(cbuffer, sizeof(cbuffer), "Window Content Height: %.3f", ctx.current_window->content_height);
    wlayout.UItext(cbuffer, 25.0f);

    wlayout.UIend();

    xgui::endWindow();

    xgui::beginWindow("XGUI Version 1.0", 550.0f, 350.0f, 300.0f, 400.0f);

    wlayout.UIbegin(0.8f, 20.0f);

    wlayout.UItext("Hello World from XGUI!", 20.0f);

    xgui::Colors::Text = xgui::Context::get().is_using_cursor ? xgui::Colors::Color{ 0.3f, 0.9f, 0.15f, 1.0f } : xgui::Colors::Color{ 0.9f, 0.15f, 0.15f, 1.0f };
    wlayout.UItext("Context::is_using_cursor", 25.0f);
    xgui::Colors::Text = xgui::Colors::White;

    snprintf(cbuffer, sizeof(cbuffer), "Window Content Height: %.3f", ctx.current_window->content_height);
    wlayout.UItext(cbuffer, 25.0f);

    static bool popup_opened = false;

    if (wlayout.UIbutton("Open Popup", 20.0f))
    {
        popup_opened = true;
    }

    const char* labels[] = {
        "Radio1",
        "Radio2",
        "Radio3",
    };

    const f32 y_positions[] = {
        wlayout.current_y,
        wlayout.current_y + (16.0f) + wlayout.spacing,
        wlayout.current_y + (16.0f + 36.0f) + wlayout.spacing,
    };

    static bool values[3] = { false, false, false };

    wlayout.current_y += 36.0f + (wlayout.spacing * 2);

    xgui::radioButtons(labels, values, 3, wlayout.start_x, (f32*)y_positions, 24.0f);

    xgui::endWindow();

    if (popup_opened)
    {
        xgui::beginPopup("Popup", 200, 200, false);
        xgui::WindowedUILayout popupLayout{};
        popupLayout.UIbegin(0.8f, 20.0f);

        bool closePressed = false;
        bool cancelPressed = false;

        xgui::WindowedUILayout::RowButton row[] =
        {
            {"Close", 70.0f, &closePressed},
            {"Cancel", 70.0f, &cancelPressed}
        };

        popupLayout.UIrowButtons(row, 2, 20.0f);

        if (closePressed)  popup_opened = false;
        if (cancelPressed) popup_opened = false;
        
        popupLayout.UIend();
        xgui::endPopup();
    }

    if (ctx.active_id == 0 && ctx.hot_id == 0 && ctx.input.mouse_down[0]) fileMenuOpen = false;

    // End frame
    xgui::endFrame();

    state_char = 0;
    shift = false;
    enter = false;
    control = false;
    left = false;
    right = false;
    backspace = false;
    window->ResetMouseWheelDelta();
}

void resize_and_render_resize(int width, int height)
{
    auto& ctx = xgui::Context::get();
    ctx.screen_width = (float)width;
    ctx.screen_height = (float)height;

    ctx.projection_updated_map.values[0] = false; // Rebuild projection matrix
    ctx.projection_updated_map.values[1] = false;
    ctx.projection_updated_map.values[2] = false;
    ctx.projection_updated_map.values[3] = false;

    render();
}

int main() {
    window = new Win32Window("XGUI Demo", 800, 600);
    if (!window->SetupGLContext())
    {
        MessageBoxA(NULL, "Failed to initialize OpenGL", "", MB_OK);
        return -1;
    }

    window->Show();
    window->SetKeyCallback(cb);
    window->SetWindowResizeAndRenderDuringResizeCallback(resize_and_render_resize);

    xgui::init();
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

    auto& ctx = xgui::Context::get();

    /*
    style.window.defaultState = { 0.07f, 0.08f, 0.10f, 1.0f };
    style.window.corner_radius = 10.0f;
    style.window.gradient.enabled = true;
    style.window.gradient.top = { 0.11f, 0.12f, 0.15f, 1.0f };
    style.window.gradient.bottom = { 0.06f, 0.07f, 0.09f, 1.0f };
    style.window.border.enabled = true;
    style.window.border.width = 1.0f;
    style.window.border.color = { 0.20f, 0.22f, 0.27f, 1.0f };
    */

    xgui::Styles::StyleDefaults(ctx.style);

    /*

    // Left panel - left half of the screen, centered vertically
    ctx.dock_points.push_back({
        0.25f, 0.5f,  // center x=25%, center y=50%
        0.5f, 1.0f,    // grow to 50% width, 100% height (left half)
        "Left dock"
    });

    // Right panel - right half, centered vertically
    ctx.dock_points.push_back({
        0.75f, 0.5f,  // center x=75%, center y=50%
        0.5f, 1.0f,    // grow to 50% width, 100% height (right half)
        "Right dock"
    });


    // Top panel - top half, centered horizontally
    ctx.dock_points.push_back({
        0.5f, 0.25f,  // center x=50%, center y=25%
        1.0f, 0.5f,    // grow to full width, 50% height (top half)
        "Top Dock"
    });

    // Bottom panel - bottom half, centered horizontally
    ctx.dock_points.push_back({
        0.5f, 0.75f,  // center x=50%, center y=75%
        1.0f, 0.5f,    // grow to full width, 50% height (bottom half)
        "Bottom Dock"
    });

    */

    while (!window->ShouldClose())
    {
        render();
        
        window->SwapDC();
    }

    xgui::shutdown();

    delete window;

    return 0;
}