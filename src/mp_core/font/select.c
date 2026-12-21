#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void mp_select_font(s32);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_select_font */
extern u8 *mp_active_font_pages;
extern u8 *mp_active_font_palettes;
extern s32 mp_font_index;
extern s32 mp_active_font;
extern s32 mp_active_glyphs_00280D98;
extern s32 mp_active_kerning;
extern u8 mp_font_page_blocks[];
extern u8 mp_font_palette_blocks[];
__asm__(".extern mp_active_font_pages, 4");
__asm__(".extern mp_active_font_palettes, 4");
__asm__(".extern mp_font_index, 4");
extern s32 mp_font_atlases_00280D98[2];
extern s32 mp_font_glyph_tables_00280D98[2];
extern s32 mp_font_kerning_tables_00280D98[2];
/* mp_select_font: Select the font by index and point the renderer at its glyphs, kerning pairs
   and VRAM block tables. */
void mp_select_font(s32 index) {
    mp_font_index = index;
    mp_active_font = mp_font_atlases_00280D98[index];
    mp_active_glyphs_00280D98 = mp_font_glyph_tables_00280D98[index];
    mp_active_kerning = mp_font_kerning_tables_00280D98[index];
    mp_active_font_pages = mp_font_page_blocks + index * 64;
    mp_active_font_palettes = mp_font_palette_blocks + index * 64;
}
/* localdecomp:end mp_select_font */
TEXT_PADDING(2);

LINKER_REMNANT("asm/mp_core/remnants", func_00280E18);
