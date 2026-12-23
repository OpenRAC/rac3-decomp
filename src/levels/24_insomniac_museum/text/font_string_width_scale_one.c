#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"

/* localdecomp:start func_L24_003FA970 */
extern s32 font_string_width(u8 *str, s32 len, f32 scale);

/* Calls `font_string_width` on a string and length with a scale of 1.0, and returns its result. */
s32 font_string_width_scale_one(u8 *str, s32 len) {
    return font_string_width(str, len, 1.0f);
}
/* localdecomp:end func_L24_003FA970 */
