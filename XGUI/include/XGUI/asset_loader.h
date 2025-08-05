#pragma once

#include <XGUI/xgui_common.h>
#include <XGUI/xgui_texture.h>

namespace xgui
{
    typedef struct {
        i32 texture_id;
        i32 sprite_width;
        i32 sprite_height;
        i32 atlas_width;
        i32 atlas_height;
        i32 sprite_count;
        uvRect* uvs; // Array of sprite_count rects
    } texture_atlas;

    i32 asset_loader_load_texture_from_tga(const char* filepath);
    void asset_loader_destroy_texture(i32 tex_id);

    texture_atlas asset_loader_load_texture_atlas_from_tga(const char* filepath, i32 sprite_width, i32 sprite_height, i32 expected_sprite_count);
    void asset_loader_destroy_texture_atlas(texture_atlas* atlas);
}