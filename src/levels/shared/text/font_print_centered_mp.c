#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/text/font_print_centered_mp.h"

/* localdecomp:start func_L39_00594BA0 */
extern void font_draw_string_l39(f32, f32, f32, f32, s32, s32, s32, s32, s32, unsigned long, f32, f32);

/* Prints length characters of text, centered horizontally at (x, y), at a uniform scale. */
void font_print_centered_mp(s32 x, s32 y, s32 color, s32 text, s32 length, f32 scale) {
    font_draw_string_l39((f32)x, (f32)y, scale, scale, color, text, length, 1, 0, 0x80000000, 0.0f, 0.0f);
}
/* localdecomp:end func_L39_00594BA0 */

/* localdecomp:start func_L39_00594C00 */
extern s32 font_index_mp;
extern void font_select(s32);
extern void font_draw_string(s32, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
/* Prints length characters of text in font 1, right-aligned at (x, y), then restores the
   previous font. */
void font_print_right_mp(s32 x, s32 y, s32 color, s32 text, s32 length) {
    s32 saved_font;
    saved_font = font_index_mp;
    font_select(1);
    font_draw_string(color, text, length, 2, 0, 0x80000000, (f32)x, (f32)y, 1.0f, 1.0f, 0.0f, 0.0f);
    font_select(saved_font);
}
/* localdecomp:end func_L39_00594C00 */
