#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00594DB0 */
extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

/* Prints length characters of text with its top left corner at (x, y), at a uniform scale. */
void font_print_scaled_mp(s32 color, s32 text, s32 length, f32 x, f32 y, f32 scale) {
    font_draw_string(x, y, scale, scale, color, text, length, 0, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_L39_00594DB0 */
