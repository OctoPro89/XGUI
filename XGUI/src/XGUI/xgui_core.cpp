// xgui_core.cpp
#include <XGUI/xgui_core.h>
#include <XGUI/xgui_texture.h>
#include <Filesystem.h>

#include <glad/glad.h>
#include <string>
#include <cstring>

namespace xgui
{
    namespace
    {
        static u32 createShaderProgram(const char* vertexSource, const char* fragmentSource)
        {
            unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vertexShader, 1, &vertexSource, NULL);
            glCompileShader(vertexShader);
            // check for shader compile errors
            int success;
            char infoLog[512];
            glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
                printf("Failed to compile vertex shader! | %s\n", infoLog);
            }
            // fragment shader
            unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
            glCompileShader(fragmentShader);
            // check for shader compile errors
            glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
                printf("Failed to compile fragment shader! | %s\n", infoLog);
            }

            // link shaders
            u32 program = glCreateProgram();
            glAttachShader(program, vertexShader);
            glAttachShader(program, fragmentShader);
            glLinkProgram(program);
            // check for linking errors
            glGetProgramiv(program, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(program, 512, NULL, infoLog);
                printf("Failed to link shader program! | %s\n", infoLog);
            }

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            return program;
        }
    } // anonymous namespace

    // Static context instance
    static Context* s_context = nullptr;

    void Context::init()
    {
        if (!s_context)
        {
            s_context = new Context();

            glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
            
            const char* vertexShaderSource = Filesystem::readFile("vertex.glsl", NULL);
            const char* fragmentShaderSource = Filesystem::readFile("fragment.glsl", NULL);

            s_context->shader_program = createShaderProgram(vertexShaderSource, fragmentShaderSource);

            free((void*)vertexShaderSource);
            free((void*)fragmentShaderSource);

            glGenVertexArrays(1, &s_context->vao);
            glGenBuffers(1, &s_context->vbo);
            glGenBuffers(1, &s_context->ebo);
            // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
            glBindVertexArray(s_context->vao);

            glBindBuffer(GL_ARRAY_BUFFER, s_context->vbo);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_context->ebo);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(f32), (void*)0);
            glEnableVertexAttribArray(0);

            glUseProgram(s_context->shader_program);
        }
    }

    void Context::shutdown()
    {
        if (s_context)
        {
            glDeleteProgram(s_context->shader_program);

            // Continue cleanup

            delete s_context;
            s_context = nullptr;
        }
    }

    Context& Context::get()
    {
        return *s_context;
    }

    void init()
    {
        Context::init();
    }

    void shutdown()
    {
        Context::shutdown();
    }

    void beginFrame(const InputState& input)
    {
        Context& ctx = Context::get();
        ctx.input = input;

        // Reset clicked state (this should be done after processing all UI)
        memset(ctx.input.mouse_clicked, 0, sizeof(ctx.input.mouse_clicked));

        glClear(GL_COLOR_BUFFER_BIT);
    }

    void endFrame()
    {
        Context& ctx = Context::get();

        // Reset hot item if mouse button is down
        if (ctx.input.mouse_down[0] || ctx.input.mouse_down[1] || ctx.input.mouse_down[2])
        {
            ctx.hot_id = 0;
        }
    }

    bool button(const char* label, f32 x, f32 y, f32 w, f32 h)
    {
        Context& ctx = Context::get();
        const u32 id = internal::hashString(label);

        const Rect rect = { x, y, w, h };
        const bool is_hovered = internal::isPointInRect(ctx.input.mouse_pos.x, ctx.input.mouse_pos.y, rect);

        // Handle interaction
        bool clicked = false;
        if (is_hovered)
        {
            ctx.hot_id = id;
            if (ctx.input.mouse_clicked[0] && ctx.active_id == id)
            {
                clicked = true;
            }

            if (ctx.input.mouse_down[0])
            {
                ctx.active_id = id;
            }
        }

        // Render
        Color color = ctx.style.button_color;
        if (ctx.active_id == id && is_hovered)
            color = ctx.style.button_active_color;
        else if (ctx.hot_id == id)
            color = ctx.style.button_hover_color;

        internal::renderRect(rect, color, ctx.style.corner_radius);

        // Calculate text position (centered)
        f32 text_x = x + (w / 2.0f); // Should subtract text width/2 for proper centering
        f32 text_y = y + (h / 2.0f); // Should subtract text height/2 for proper centering

        internal::renderText(label, text_x, text_y, ctx.style.text_color);

        return clicked;
    }

    namespace internal
    {
        u32 hashString(const char* str)
        {
            // Simple hash function
            u32 hash = 2166136261u;
            while (*str)
            {
                hash ^= *str++;
                hash *= 16777619u;
            }
            return hash;
        }

        bool isPointInRect(f32 x, f32 y, const Rect& rect)
        {
            return x >= rect.x && x <= rect.x + rect.w &&
                y >= rect.y && y <= rect.y + rect.h;
        }

        void renderRect(const Rect& rect, const Color& color, f32 corner_radius)
        {
            Context& ctx = Context::get();

            // Enable blending for transparency
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            // Update projection matrix if needed
            if (!ctx.projection_updated)
            {
                // Create orthographic projection matrix
                f32 projection[16] = {
                    2.0f / ctx.screen_width, 0.0f,                   0.0f, 0.0f,
                    0.0f,                  -2.0f / ctx.screen_height, 0.0f, 0.0f,
                    0.0f,                  0.0f,                   -1.0f, 0.0f,
                    -1.0f,                 1.0f,                   0.0f, 1.0f
                };

                glUseProgram(ctx.shader_program);
                glUniformMatrix4fv(glGetUniformLocation(ctx.shader_program, "projection"), 1, GL_FALSE, projection);
                ctx.projection_updated = true;
            }

            // Bind shader and set uniforms
            glUseProgram(ctx.shader_program);
            glUniform4fv(glGetUniformLocation(ctx.shader_program, "color"), 1, &color.r);
            glUniform1f(glGetUniformLocation(ctx.shader_program, "cornerRadius"), corner_radius);
            glUniform2f(glGetUniformLocation(ctx.shader_program, "rectSize"), rect.w, rect.h);
            glUniform2f(glGetUniformLocation(ctx.shader_program, "rectPos"), rect.x, rect.y);
            glUniform1f(glGetUniformLocation(ctx.shader_program, "screenHeight"), ctx.screen_height);

            // Calculate vertex positions based on rect parameters
            f32 left = rect.x;
            f32 right = rect.x + rect.w;
            f32 top = rect.y;
            f32 bottom = rect.y + rect.h;

            // Generate vertices based on actual rectangle dimensions
            f32 vertices[] = {
                rect.x + rect.w, rect.y,          0.0f,  // top-right
                rect.x + rect.w, rect.y + rect.h, 0.0f,  // bottom-right
                rect.x,          rect.y + rect.h, 0.0f,  // bottom-left
                rect.x,          rect.y,          0.0f   // top-left
            };

            u32 indices[] = { 0, 1, 3, 1, 2, 3 };
            
            // Upload and draw
            glBindVertexArray(ctx.vao);
            glBindBuffer(GL_ARRAY_BUFFER, ctx.vbo);
            glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ctx.ebo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_DYNAMIC_DRAW);

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            glBindVertexArray(0);

            // Clean up state
            glDisable(GL_BLEND);
        }

        void renderText(const char* text, f32 x, f32 y, const Color& color)
        {

        }
    }
}