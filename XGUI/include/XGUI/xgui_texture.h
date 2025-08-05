#ifndef XGUI_TEXTURE_H
#define XGUI_TEXTURE_H

#include <XGUI/xgui_common.h>

namespace xgui
{
    struct uvRect
    {
        f32 u0, v0;
        f32 u1, v1;
    };

    struct textureAtlas
    {
        i32 texture_id;
        i32 sprite_width;
        i32 sprite_height;
        i32 atlas_width;
        i32 atlas_height;
        i32 sprite_count;
        uvRect* uvs; // Array of sprite_count rects
    };
}

#endif // XGUI_TEXTURE_H