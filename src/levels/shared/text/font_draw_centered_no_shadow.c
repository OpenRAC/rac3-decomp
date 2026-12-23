#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00412858 */
extern void font_string_width();

extern void font_draw_string(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);
/* Draws len characters of str in the given color, centered horizontally on x with its top at y
   and no drop shadow. Returns the x of the text's left edge. */
s32 font_draw_centered_no_shadow(s32 x, s32 y, s32 color, s32 str, s32 len) {
    ((void (*)(float, float, float, float, float, float, s32, s32, s32, s32, s32, unsigned long))font_draw_string)((float)x, (float)y, 1.0f, 1.0f, 0.0f, 0.0f, color, str, len, 1, 0, 0x80000000UL);
    return x - (((s32 (*)(s32, s32, float))font_string_width)(str, len, 1.0f) >> 1);
}
/* localdecomp:end func_L01_00412858 */
