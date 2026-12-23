#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/font_get_line_metrics.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern s32 font_glyph_count(void);

typedef struct { u32 w0; u32 w4; } FontGlyph;
extern FontGlyph *font_current_glyphs;
/* localdecomp:start func_0038E5C8 */
/* Gets a glyph height and its vertical offset (in quarter pixels, returned in pixels) for the
   current font: from glyph 0x41 ('A') if mode is nonzero, otherwise from the tallest glyph.
   Returns 1 on success, else 0 with both outputs zero. */
s32 font_get_line_metrics(f32 *glyph_height, f32 *y_offset, s32 mode) {
    s32 found;
    *glyph_height = 0.0f;
    *y_offset = 0.0f;
    found = 0;
    if (font_current_glyphs != 0) {
        if (mode != 0) {
            *glyph_height = (f32)((font_current_glyphs[0x41].w4 >> 17) & 0x3F);
            *y_offset = (f32)((font_current_glyphs[0x41].w4 >> 9) & 0xFF) * 0.25f;
            found = 1;
        } else {
            s32 count = font_glyph_count();
            if (count > 0) {
                s32 i;
                u32 max_height = 0;
                for (i = 0; i < count; i++) {
                    u32 height = (font_current_glyphs[i].w4 >> 17) & 0x3F;
                    if (max_height < height) {
                        max_height = height;
                        *y_offset = (f32)((font_current_glyphs[i].w4 >> 9) & 0xFF) * 0.25f;
                    }
                }
                *glyph_height = (f32)max_height;
                found = 1;
            }
        }
    }
    return found;
}
/* localdecomp:end func_0038E5C8 */
