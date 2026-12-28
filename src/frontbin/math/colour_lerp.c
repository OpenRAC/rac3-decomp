#include "common.h"
#include "version.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/math/colour_lerp.h"
#include "structs/math_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void colour_lerp(s32, s32, f32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/handwritten", func_0038DBD8);

ASM_FUNC("asm/handwritten", func_0038DC20);

LINKER_REMNANT("asm/remnants", func_0038DD18);

ASM_FUNC("asm/handwritten", func_0038DD20);

/* localdecomp:start func_0038DE18 */
extern s32 font_headers[2];
extern ColourLerpFontGlyph *font_glyph_tables[2];
extern u8 *font_kerning_tables[2];
/* Registers font font_index: font is its header and glyph_table holds a count followed by
   two-word entries, with the kerning lists after them. Glyphs whose kerning list is empty get
   their kerning offset cleared. */
void font_register(s32 font_index, s32 font, FontGlyphTable *glyph_table) {
#ifdef VERSION_ASIA
    typedef struct {
        /* 0x00 */ u32 unk_00 : 9;
        /* bit 9 */ u32 baseline : 8;
        /* bit 17 */ u32 height : 6;
        /* bit 23 */ u32 width : 6;
        /* bit 29 */ u32 advance : 3;
    } GlyphMetrics;
#endif
    s32 glyph_count = glyph_table->glyph_count;
    s32 j;
    font_headers[font_index] = font;
    font_glyph_tables[font_index] = glyph_table->e;
    font_kerning_tables[font_index] = (u8 *)glyph_table + glyph_count * 8 + 4;
#ifdef VERSION_KR
    /* the space is the empty Korean letter's glyph */
    if (glyph_count > 0x80) {
        glyph_table->e[0x20] = glyph_table->e[0x81];
    }
#endif
    for (j = 0; j < glyph_count; j++) {
        ColourLerpFontGlyph *glyph = &font_glyph_tables[font_index][j];
        u8 *kerning = font_kerning_tables[font_index] + ((glyph->unk_00 >> 2) & 0x3FFC);
#ifdef VERSION_JP
        /* the Japanese letters sit 4 lines lower */
        if (j >= 0x80) {
            GlyphMetrics *metrics = (GlyphMetrics *)&glyph->unk_04;
            u32 most = 0xFF - 4;
            if (metrics->baseline <= most) {
                metrics->baseline += 4;
            } else {
                metrics->baseline = 0xFF;
            }
        }
#endif
#ifdef VERSION_KR
        /* the Korean letters stand 4 quarters of a pixel further apart */
        if (j > 0x80) {
            GlyphMetrics *metrics = (GlyphMetrics *)&glyph->unk_04;
            if ((u32)metrics->advance <= 3) {
                metrics->advance += 4;
            } else {
                metrics->advance = 7;
            }
        }
#endif
        if (kerning != 0 && kerning[3] != 0) {
            glyph->unk_00 &= 0xFFFF000F;
        }
    }
}
/* localdecomp:end func_0038DE18 */
