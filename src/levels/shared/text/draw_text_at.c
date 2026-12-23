#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00400000 */
extern void font_draw_string(f32 x, f32 y, s32 a, s32 b, s32 c, f32 sx, f32 sy, s32 d, s32 e, f32 f, f32 g, unsigned long h);
/* Draws a string at integer screen coordinates at scale 1, without shadow. */
void draw_text_at(s32 x, s32 y, s32 color, s32 text, s32 length) {
    font_draw_string((f32)x, (f32)y, color, text, length, 1.0f, 1.0f, 0, 0, 0.0f, 0.0f, 0x80000000UL);
}
/* localdecomp:end func_L03_00400000 */
