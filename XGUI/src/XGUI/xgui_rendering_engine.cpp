#include <XGUI/xgui_rendering_engine.h>
#include <string>
#include <cstring>
#include <glad/glad.h>
#include <algorithm>

namespace xgui
{
    std::vector<xgui_render_command> render_commands;
    u64 global_submission_counter;

    static void applyClip(const Context& ctx, const Rect& r)
    {
        glEnable(GL_SCISSOR_TEST);

        glScissor(
            (int)r.x,
            (int)(ctx.screen_height - (r.y + r.h)), // OpenGL Y flip
            (int)r.w,
            (int)r.h
        );
    }

    static void disableClip()
    {
        glDisable(GL_SCISSOR_TEST);
    }

    static void renderRect(Context& ctx, xgui_render_command& cmd)
    {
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

            glUseProgram(ctx.sdf_button_shader_program);
            glUniformMatrix4fv(glGetUniformLocation(ctx.sdf_button_shader_program, "projection"), 1, GL_FALSE, projection);
            ctx.projection_updated = true;
        }

        // Bind shader and set uniforms
        glUseProgram(ctx.sdf_button_shader_program);
        glUniform4fv(glGetUniformLocation(ctx.sdf_button_shader_program, "color"), 1, &cmd.color.r);
        glUniform1f(glGetUniformLocation(ctx.sdf_button_shader_program, "cornerRadius"), cmd.corner_radius);
        glUniform2f(glGetUniformLocation(ctx.sdf_button_shader_program, "rectSize"), cmd.rect.w, cmd.rect.h);
        glUniform2f(glGetUniformLocation(ctx.sdf_button_shader_program, "rectPos"), cmd.rect.x, cmd.rect.y);
        glUniform1f(glGetUniformLocation(ctx.sdf_button_shader_program, "screenHeight"), ctx.screen_height);

        // Generate vertices based on actual rectangle dimensions
        f32 vertices[] = {
            cmd.rect.x + cmd.rect.w, cmd.rect.y,            // top-right
            cmd.rect.x + cmd.rect.w, cmd.rect.y + cmd.rect.h,   // bottom-right
            cmd.rect.x,          cmd.rect.y + cmd.rect.h,   // bottom-left
            cmd.rect.x,          cmd.rect.y,   // top-left
        };

        u32 indices[] = { 0, 1, 3, 1, 2, 3 };

        // Upload and draw
        glBindVertexArray(ctx.sdf_button_vao);
        glBindBuffer(GL_ARRAY_BUFFER, ctx.sdf_button_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ctx.sdf_button_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_DYNAMIC_DRAW);

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    static void renderCheckmark(Context& ctx, xgui_render_command& cmd)
    {
        f32 thickness = cmd.size * 0.12f; // line thickness
        f32 x0 = cmd.x + cmd.size * 0.2f; // start left
        f32 y0 = cmd.y + cmd.size * 0.55f;

        f32 x1 = cmd.x + cmd.size * 0.4f; // middle join
        f32 y1 = cmd.y + cmd.size * 0.75f;

        f32 x2 = cmd.x + cmd.size * 0.8f; // end right
        f32 y2 = cmd.y + cmd.size * 0.25f;

        auto addSegment = [&](f32 sx, f32 sy, f32 ex, f32 ey, std::vector<f32>& verts, std::vector<u32>& inds, u32& idx)
            {
                f32 dx = ex - sx;
                f32 dy = ey - sy;
                f32 len = sqrtf(dx * dx + dy * dy);
                f32 nx = -(dy / len) * thickness * 0.5f;
                f32 ny = (dx / len) * thickness * 0.5f;

                verts.insert(verts.end(), {
                    sx + nx, sy + ny, // top-left
                    ex + nx, ey + ny, // top-right
                    ex - nx, ey - ny, // bottom-right
                    sx - nx, sy - ny, // bottom-left
                    });

                inds.insert(inds.end(), {
                    idx, idx + 1, idx + 2,
                    idx, idx + 2, idx + 3
                    });

                idx += 4;
            };

        std::vector<f32> vertices;
        std::vector<u32> indices;
        u32 index_offset = 0;

        // Left short stroke
        addSegment(x0, y0, x1, y1, vertices, indices, index_offset);
        // Right long stroke
        addSegment(x1, y1, x2, y2, vertices, indices, index_offset);

        // Bind shader
        glUseProgram(ctx.primitive_shader_program);

        f32 projection[16] = {
            2.0f / ctx.screen_width, 0.0f,                    0.0f, 0.0f,
            0.0f,                  -2.0f / ctx.screen_height, 0.0f, 0.0f,
            0.0f,                   0.0f,                    -1.0f, 0.0f,
            -1.0f,                   1.0f,                     0.0f, 1.0f
        };
        glUniformMatrix4fv(glGetUniformLocation(ctx.primitive_shader_program, "projection"), 1, GL_FALSE, projection);
        glUniform4fv(glGetUniformLocation(ctx.primitive_shader_program, "color"), 1, &cmd.color.r);

        // Upload and draw
        glBindVertexArray(ctx.primitive_vao);
        glBindBuffer(GL_ARRAY_BUFFER, ctx.primitive_vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(f32), vertices.data(), GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ctx.primitive_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(u32), indices.data(), GL_DYNAMIC_DRAW);

        glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);
    }

    static void renderRightArrow(Context& ctx, xgui_render_command& cmd)
    {
        std::vector<f32> vertices = {
            cmd.x,       cmd.y,        // left top
            cmd.x,       cmd.y + cmd.size,  // left bottom
            cmd.x + cmd.size * 0.6f, cmd.y + cmd.size * 0.5f // right point
        };

        std::vector<u32> indices = { 0, 1, 2 };

        glUseProgram(ctx.primitive_shader_program);

        f32 projection[16] = {
            2.0f / ctx.screen_width, 0.0f,                    0.0f, 0.0f,
            0.0f,                  -2.0f / ctx.screen_height, 0.0f, 0.0f,
            0.0f,                   0.0f,                    -1.0f, 0.0f,
            -1.0f,                   1.0f,                     0.0f, 1.0f
        };
        glUniformMatrix4fv(glGetUniformLocation(ctx.primitive_shader_program, "projection"), 1, GL_FALSE, projection);
        glUniform4fv(glGetUniformLocation(ctx.primitive_shader_program, "color"), 1, &cmd.color.r);

        glBindVertexArray(ctx.primitive_vao);
        glBindBuffer(GL_ARRAY_BUFFER, ctx.primitive_vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(f32), vertices.data(), GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ctx.primitive_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(u32), indices.data(), GL_DYNAMIC_DRAW);

        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);
    }

    std::vector<f32> __vertices__;
    std::vector<u32> __indices__;

    static void renderText(Context& ctx, xgui_render_command& cmd)
    {
        {
            f32 projection[16] = {
                2.0f / ctx.screen_width, 0.0f,                    0.0f, 0.0f,
                0.0f,                  -2.0f / ctx.screen_height, 0.0f, 0.0f,
                0.0f,                   0.0f,                    -1.0f, 0.0f,
               -1.0f,                   1.0f,                     0.0f, 1.0f
            };

            glUseProgram(ctx.sdf_text_shader_program);
            glUniformMatrix4fv(glGetUniformLocation(ctx.sdf_text_shader_program, "projection"), 1, GL_FALSE, projection);
        }

        glUseProgram(ctx.sdf_text_shader_program);
        glUniform4fv(glGetUniformLocation(ctx.sdf_text_shader_program, "color"), 1, &cmd.color.r);

        // Bind font texture
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, ctx.font_texture);
        glUniform1i(glGetUniformLocation(ctx.sdf_text_shader_program, "textAtlas"), 0);

        glBindVertexArray(ctx.sdf_text_vao);

        __vertices__.reserve(strlen(cmd.text.c_str()) * 6 * 5);
        __indices__.reserve(strlen(cmd.text.c_str()) * 6);

        f32 xpos = cmd.x;
        f32 ypos = cmd.y;

        u32 index_offset = 0;
        for (const char* p = cmd.text.c_str(); *p; p++)
        {
            u8 c = static_cast<u8>(*p);
            if (c < 32 || c >= 128)
                continue;

            font::GlyphInfo& g = ctx.glyphs[c];

            f32 x0 = xpos + g.xoff;
            f32 y0 = ypos + g.yoff;
            f32 w = (g.u1 - g.u0) * 512.0f; // atlas size hardcoded to 512
            f32 h = (g.v1 - g.v0) * 512.0f;

            // Positions: z=0.0
            __vertices__.insert(__vertices__.end(), {
                x0,     y0,      g.u0, g.v0, // top-left
                x0 + w, y0,      g.u1, g.v0, // top-right
                x0 + w, y0 + h,  g.u1, g.v1, // bottom-right
                x0,     y0 + h,  g.u0, g.v1  // bottom-left
            });

            __indices__.insert(__indices__.end(), {
                index_offset + 0, index_offset + 1, index_offset + 2,
                index_offset + 0, index_offset + 2, index_offset + 3
            });

            index_offset += 4;
            xpos += g.xadvance; // move to next glyph
        }

        // Upload geometry
        glBindBuffer(GL_ARRAY_BUFFER, ctx.sdf_text_vbo);
        glBufferData(GL_ARRAY_BUFFER, __vertices__.size() * sizeof(f32), __vertices__.data(), GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ctx.sdf_text_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, __indices__.size() * sizeof(u32), __indices__.data(), GL_DYNAMIC_DRAW);

        // Draw all characters in one call
        glDrawElements(GL_TRIANGLES, (GLsizei)__indices__.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        __vertices__.clear();
        __indices__.clear();
    }

    static void renderImageView(Context& ctx, xgui_render_command& cmd)
    {
        // Upload 2D orthographic projection (same as text rendering)
        f32 projection[16] = {
            2.0f / ctx.screen_width, 0.0f,                    0.0f, 0.0f,
            0.0f,                  -2.0f / ctx.screen_height, 0.0f, 0.0f,
            0.0f,                   0.0f,                    -1.0f, 0.0f,
           -1.0f,                   1.0f,                     0.0f, 1.0f
        };

        glUseProgram(ctx.image_shader_program);
        glUniformMatrix4fv(glGetUniformLocation(ctx.image_shader_program, "projection"), 1, GL_FALSE, projection);
        
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, cmd.gl_id);
        glUniform1i(glGetUniformLocation(ctx.image_shader_program, "tex"), 0);

        f32 vertices[] = {
            cmd.x,     cmd.y,      0.0f, 0.0f,  // Top-left
            cmd.x + cmd.w,   cmd.y,      1.0f, 0.0f,  // Top-right
            cmd.x + cmd.w,   cmd.y + cmd.h,    1.0f, 1.0f,  // Bottom-right
            cmd.x,     cmd.y + cmd.h,    0.0f, 1.0f   // Bottom-left
        };

        u32 indices[] = {
            0, 1, 2,
            0, 2, 3
        };

        glBindVertexArray(ctx.image_vao);

        glBindBuffer(GL_ARRAY_BUFFER, ctx.image_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ctx.image_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_DYNAMIC_DRAW);

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glBindVertexArray(0);
    }

	void xgui_rendering_engine_exec_commands()
	{
        std::sort(render_commands.begin(), render_commands.end(),
        [](const xgui_render_command& a, const xgui_render_command& b)
        {
            if (a.layer != b.layer)
                return a.layer < b.layer;

            return a.submission_id < b.submission_id;
        });

        Context& ctx = Context::get();

        size_t remaining_elements = render_commands.size();

        glDepthMask(GL_FALSE);
        for (size_t i = 0; i < remaining_elements; ++i)
        {
            auto& cmd = render_commands[i];

            if (cmd.use_clip)
                applyClip(ctx, cmd.clip_rect);
            else
                disableClip();

            switch (render_commands[i].render_type)
            {
                case XGUI_RENDER_TYPE_RECT:
                {
                    renderRect(ctx, render_commands[i]);
                    break;
                }
                case XGUI_RENDER_TYPE_TEXT:
                {
                    renderText(ctx, render_commands[i]);
                    break;
                }
                case XGUI_RENDER_TYPE_IMAGEVIEW:
                {
                    renderImageView(ctx, render_commands[i]);
                    break;
                }
                case XGUI_RENDER_TYPE_CHECKMARK:
                {
                    renderCheckmark(ctx, render_commands[i]);
                    break;
                }
                case XGUI_RENDER_TYPE_RARROW:
                {
                    renderRightArrow(ctx, render_commands[i]);
                    break;
                }
            }
        }
        glDepthMask(GL_TRUE);
        disableClip();

        render_commands.clear();
	}
} // namespace xgui