#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_glyph_count.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E1C8 */
extern s32 *current_font_tables[];
/* Returns the current font's glyph count (the word before the glyph table), or -1 when no font
   is selected. */
s32 font_glyph_count(void) {
    s32 *glyphs = current_font_tables[0];
    s32 count = -1;
    if (glyphs) count = glyphs[-1];
    return count;
}
/* localdecomp:end func_0038E1C8 */
