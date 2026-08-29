#ifndef XGUI_COLORS_H
#define XGUI_COLORS_H

#include <XGUI/xgui_common.h>

namespace xgui {
    namespace Colors {
        struct Color {
            f32 r, g, b, a;

            constexpr Color(f32 _r, f32 _g, f32 _b, f32 _a) : r(_r), g(_g), b(_b), a(_a) {}
            Color() = default;
        };

        // Global colors
        extern Color White;
        extern Color Text;
    }
}

#endif // XGUI_COLORS_H