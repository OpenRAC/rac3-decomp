#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/font_select.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_select(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E518.c's earlier functions */
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_current_index;

extern s32 font_headers[];
extern s32 font_glyph_tables[];
extern s32 font_kerning_tables[];
extern s32 font_current_header;
extern s32 font_current_glyphs;
extern s32 font_current_kerning;
extern u8 font_page_handles[];
extern u8 font_palette_handles[];
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_current_index;
/* localdecomp:start func_0038E530 */
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001D55E8, 4");
extern s32 font_headers_0038E530[2];
extern s32 font_glyph_tables_0038E530[2];
extern s32 font_kerning_tables_0038E530[2];
/* Makes font `index` current: its texture header, glyph table, kerning lists and uploaded
   texture and palette handles. */
void font_select(s32 index) {
    font_current_index = index;
    font_current_header = font_headers_0038E530[index];
    font_current_glyphs = font_glyph_tables_0038E530[index];
    font_current_kerning = font_kerning_tables_0038E530[index];
    font_active_pages = font_page_handles + index * 64;
    font_active_palettes = font_palette_handles + index * 64;
}
/* localdecomp:end func_0038E530 */
