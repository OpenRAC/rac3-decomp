#include "common.h"
#include "names/levels/level_33.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
} ColorFloats;

/* localdecomp:start func_L33_00344F88 */
/* Unpacks a packed 32-bit color into four floats in the order red, green, blue, alpha (0 to
   255). Does nothing when the output is null. */
void color_unpack_floats(ColorFloats *out, s32 color) {
    u32 t;
    s32 alpha;
    f32 red;
    if (out != 0) {
        out->f4 = (f32)((color & 0xFF00) >> 8);
        red = (f32)(color & 0xFF);
        out->f8 = (f32)(s32)(((u32)color >> 16) & 0xFF);
        out->f0 = red;
        t = color & 0xFF000000;
        alpha = t >> 24;
        if (alpha >= 0) {
            out->fC = (f32)alpha;
        } else {
            s32 x = (alpha & 1) | (t >> 25);
            f32 y = (f32)x;
            out->fC = y + y;
        }
    }
}
/* localdecomp:end func_L33_00344F88 */
