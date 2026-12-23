#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/math/colour_lerp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void colour_lerp(s32, s32, f32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_0038DBD8);

ASM_FUNC("asm/handwritten", func_0038DC20);

LINKER_REMNANT("asm/remnants", func_0038DD18);

ASM_FUNC("asm/handwritten", func_0038DD20);

/* localdecomp:start func_0038DE18 */
typedef struct { u32 f0; u32 f4; } FontGlyph;
typedef struct { s32 n; FontGlyph e[1]; } FontGlyphTable;
extern s32 font_headers[2];
extern FontGlyph *font_glyph_tables[2];
extern u8 *font_kerning_tables[2];
/* Registers font font_index: font is its header and glyph_table holds a count followed by
   two-word entries, with the kerning lists after them. Glyphs whose kerning list is empty get
   their kerning offset cleared. */
void font_register(s32 font_index, s32 font, FontGlyphTable *glyph_table) {
    s32 glyph_count = glyph_table->n;
    s32 j;
    font_headers[font_index] = font;
    font_glyph_tables[font_index] = glyph_table->e;
    font_kerning_tables[font_index] = (u8 *)glyph_table + glyph_count * 8 + 4;
    for (j = 0; j < glyph_count; j++) {
        FontGlyph *glyph = &font_glyph_tables[font_index][j];
        u8 *kerning = font_kerning_tables[font_index] + ((glyph->f0 >> 2) & 0x3FFC);
        if (kerning != 0 && kerning[3] != 0) {
            glyph->f0 &= 0xFFFF000F;
        }
    }
}
/* localdecomp:end func_0038DE18 */
