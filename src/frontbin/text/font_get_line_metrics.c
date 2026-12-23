#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_get_line_metrics.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E1E8 */
typedef struct { u32 w0; u32 w4; } FontGlyphMetrics;
extern FontGlyphMetrics *current_font_tables;
extern s32 font_glyph_count(void);
/* Gets a reference glyph's height and vertical offset from the current font: glyph 'A' when mode
   is nonzero, otherwise the tallest glyph. Returns 1 if they were written, else 0 with both
   zeroed. */
s32 font_get_line_metrics(f32 *height, f32 *y_offset, s32 mode) {
    s32 found;
    *height = 0.0f;
    *y_offset = 0.0f;
    found = 0;
    if (current_font_tables != 0) {
        if (mode != 0) {
            *height = (f32)((current_font_tables[0x41].w4 >> 17) & 0x3F);
            *y_offset = (f32)((current_font_tables[0x41].w4 >> 9) & 0xFF) * 0.25f;
            found = 1;
        } else {
            s32 count = font_glyph_count();
            if (count > 0) {
                s32 i;
                u32 max_height = 0;
                for (i = 0; i < count; i++) {
                    u32 glyph_height = (current_font_tables[i].w4 >> 17) & 0x3F;
                    if (max_height < glyph_height) {
                        max_height = glyph_height;
                        *y_offset = (f32)((current_font_tables[i].w4 >> 9) & 0xFF) * 0.25f;
                    }
                }
                *height = (f32)max_height;
                found = 1;
            }
        }
    }
    return found;
}
/* localdecomp:end func_0038E1E8 */
