#include "common.h"
#include "version.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/math/colour_lerp.h"
#include "structs/math_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void colour_lerp(s32, s32, f32);
/* --- end of declarations from other files --- */

ASM_FUNC("asm/boot_elf/handwritten", func_0038DFB8);

ASM_FUNC("asm/boot_elf/handwritten", func_0038E000);

LINKER_REMNANT("asm/boot_elf/remnants", func_0038E0F8);

ASM_FUNC("asm/boot_elf/handwritten", func_0038E100);

/* localdecomp:start func_0038E1F8 */
extern void *font_headers[2];
extern ColourLerpFontGlyph *font_glyph_tables[2];
extern u8 *font_kerning_tables[2];
/* Registers a font in the given slot: its texture header and its glyph table (a count, the
   glyphs, then the kerning lists). Clears the kerning offset of every glyph whose kerning list
   is empty. */
void font_register(s32 font, void *texture_header, void *table) {
#ifdef VERSION_ASIA
    typedef struct {
        /* 0x00 */ u32 unk_00 : 9;
        /* bit 9 */ u32 baseline : 8;
        /* bit 17 */ u32 height : 6;
        /* bit 23 */ u32 width : 6;
        /* bit 29 */ u32 advance : 3;
    } GlyphMetrics;
#endif
    FontGlyphTable *header = table;
    s32 glyph_count = header->glyph_count;
    s32 j;
    font_headers[font] = texture_header;
    font_glyph_tables[font] = header->e;
    font_kerning_tables[font] = (u8 *)header + glyph_count * 8 + 4;
#ifdef VERSION_KR
    /* the space is the empty Korean letter's glyph */
    if (glyph_count > 0x80) {
        header->e[0x20] = header->e[0x81];
    }
#endif
    for (j = 0; j < glyph_count; j++) {
        ColourLerpFontGlyph *glyph = &font_glyph_tables[font][j];
        u8 *kern_list = font_kerning_tables[font] + ((glyph->unk_00 >> 2) & 0x3FFC);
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
        if (kern_list != 0 && kern_list[3] != 0) {
            glyph->unk_00 &= 0xFFFF000F;
        }
    }
}
/* localdecomp:end func_0038E1F8 */
