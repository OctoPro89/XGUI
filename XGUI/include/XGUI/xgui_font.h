#pragma once

#include <XGUI/xgui_common.h>

namespace xgui
{
    namespace font
    {
        i32 fromTGA(const char* filepath);
        void fontFree(i32 tex_id);
    }
}