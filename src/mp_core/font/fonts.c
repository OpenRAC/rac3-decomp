#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_bind_font */
typedef struct { u32 pageAndKerning; u32 metrics; } FontGlyph;
typedef struct { s32 count; FontGlyph glyphs[1]; } GlyphDirectory;
extern void *mp_font_atlases[2];
extern FontGlyph *mp_font_glyph_tables[2];
extern u8 *mp_font_kerning_tables[2];
/* mp_bind_font: Bind the font data and counted glyph table to slot. Locate the kerning data
   after the entries and clear offsets to empty runs. */
void mp_bind_font(s32 slot, void *font, void *table) {
    GlyphDirectory *header = table;
    s32 glyphCount = header->count;
    s32 index;
    mp_font_atlases[slot] = font;
    mp_font_glyph_tables[slot] = header->glyphs;
    mp_font_kerning_tables[slot] = (u8 *)header + glyphCount * 8 + 4;
    for (index = 0; index < glyphCount; index++) {
        FontGlyph *glyph = &mp_font_glyph_tables[slot][index];
        u8 *pairs = mp_font_kerning_tables[slot] + ((glyph->pageAndKerning >> 2) & 0x3FFC);
        if (pairs != 0 && pairs[3] != 0) {
            glyph->pageAndKerning &= 0xFFFF000F;
        }
    }
}
/* localdecomp:end mp_bind_font */

/* localdecomp:start mp_upload_fonts */
extern void mp_select_font(s32);
__asm__(".extern mp_font_upload_frame, 4");
__asm__(".extern mp_active_font_pages, 4");
__asm__(".extern mp_active_font_palettes, 4");
__asm__(".extern mp_font_upload_dirty, 4");
__asm__(".extern mp_font_index, 4");
typedef struct { s16 widthLog2; s16 heightLog2; } PageDimensions;
typedef struct {
    u8 paletteCount; u8 pageCount; u8 p2[0x2E];
    u8 paletteFormats[0x10];
    u8 pageFormats[0x10];
    PageDimensions dimensions[0x10];
    s32 paletteOffsets[0x10];
    s32 pageOffsets[0x10];
} FontAtlas;
extern FontAtlas *mp_font_atlases_00280B18[2];
extern s32 mp_frame_number_00280B18;
extern s32 mp_font_upload_frame;
extern u8 *mp_active_font_pages;
extern u8 *mp_active_font_palettes;
extern s32 mp_font_upload_dirty;
extern s32 mp_font_index;
extern s32 mp_font_palette_blocks_00280B18[][16];
extern s32 mp_font_page_blocks_00280B18[][16];
extern s32 mp_upload_font_palette(s32 a, s32 b);
extern s32 mp_upload_font_page(s32, s32, s32, s32);
/* mp_upload_fonts: Queue palettes and bitmaps for both fonts once per frame or after
   invalidation. Restore the selected font's texture tables. */
void mp_upload_fonts(void) {
    s32 fontIndex, pageIndex;
    s32 uploadedFrame = mp_font_upload_frame;
    s32 frame = mp_frame_number_00280B18;
    if (uploadedFrame == frame && mp_active_font_pages && mp_active_font_palettes && mp_font_upload_dirty == 0) return;
    mp_font_upload_frame = frame;
    mp_font_upload_dirty = 0;
    for (fontIndex = 0; fontIndex < 2; fontIndex++) {
        for (pageIndex = 0; pageIndex < mp_font_atlases_00280B18[fontIndex]->paletteCount; pageIndex++) {
            mp_font_palette_blocks_00280B18[fontIndex][pageIndex] = mp_upload_font_palette((s32)mp_font_atlases_00280B18[fontIndex] + mp_font_atlases_00280B18[fontIndex]->paletteOffsets[pageIndex],
                (mp_font_atlases_00280B18[fontIndex]->paletteFormats[pageIndex] == 0x14) ? 0x14 : 0x13);
        }
        for (pageIndex = 0; pageIndex < mp_font_atlases_00280B18[fontIndex]->pageCount; pageIndex++) {
            mp_font_page_blocks_00280B18[fontIndex][pageIndex] = mp_upload_font_page((s32)mp_font_atlases_00280B18[fontIndex] + mp_font_atlases_00280B18[fontIndex]->pageOffsets[pageIndex],
                mp_font_atlases_00280B18[fontIndex]->dimensions[pageIndex].widthLog2, mp_font_atlases_00280B18[fontIndex]->dimensions[pageIndex].heightLog2,
                (mp_font_atlases_00280B18[fontIndex]->pageFormats[pageIndex] == 0x14) ? 0x14 : 0x13);
        }
    }
    mp_select_font(mp_font_index);
}
/* localdecomp:end mp_upload_fonts */

/* localdecomp:start mp_decode_glyph */
/* mp_decode_glyph: Read a glyph index at byte offset in text into out. Return the number of
   extra bytes consumed, one for a high-bit lead byte and zero otherwise. */
s32 mp_decode_glyph(u8 *text, s32 offset, s32 *out) {
    u8 *encoded = text + offset;
    s32 extraBytes = 0;
    s32 lead = encoded[0];
    *out = lead;
    if (lead & 0x80) {
        extraBytes = 1;
        *out = (((lead & 0x7F) << 8) | encoded[1]) + 0x7F;
    }
    return extraBytes;
}
/* localdecomp:end mp_decode_glyph */

/* localdecomp:start mp_init_fonts */
extern void mp_select_font(s32);
extern u8 mp_first_font_atlas[];
extern u8 mp_first_font_glyphs[];
extern u8 mp_second_font_atlas[];
extern u8 mp_second_font_glyphs[];
extern void mp_bind_font(s32, void *, void *);
/* mp_init_fonts: Bind the two built-in font atlases and select slot zero for the first draw. */
void mp_init_fonts(void) {
    mp_bind_font(0, mp_first_font_atlas, mp_first_font_glyphs);
    mp_bind_font(1, mp_second_font_atlas, mp_second_font_glyphs);
    mp_select_font(0);
}
/* localdecomp:end mp_init_fonts */
