#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/text/font_select.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_select(s32);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
void font_select(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0038E150 */
/* the copy of func_0038E530 */
extern u8 *font_active_palettes_0038E150 __asm__("D_001D5B3C");
extern u8 *font_active_palettes_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 font_current_kerning_0038E150 __asm__("D_001D55C8");
extern u8 *font_active_palettes_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 font_current_index_0038E150 __asm__("D_001D55E8");
extern s32 font_current_kerning_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *font_active_pages_0038E150 __asm__("D_001D5B38");
extern u8 font_palette_handles_0038E150[] __asm__("D_0031CFD0");
extern u8 *font_active_palettes_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 font_current_index_0038E150 __asm__("D_001D55E8_0038E150");
extern s32 font_current_kerning_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *font_active_pages_0038E150 __asm__("D_001D5B38_0038E150");
extern u8 font_palette_handles_0038E150[] __asm__("D_0031CFD0_0038E150");
extern u8 font_page_handles_0038E150[] __asm__("D_0031CF50");
extern u8 *font_active_palettes_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 font_current_index_0038E150 __asm__("D_001D55E8_0038E150");
extern s32 font_current_kerning_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *font_active_pages_0038E150 __asm__("D_001D5B38_0038E150");
extern u8 font_palette_handles_0038E150[] __asm__("D_0031CFD0_0038E150");
extern u8 font_page_handles_0038E150[] __asm__("D_0031CF50_0038E150");
extern s32 font_current_header_0038E150 __asm__("D_001D55C0");
extern s32 font_current_header_0038E150 __asm__("D_001D55C0_0038E150");
extern s32 font_current_index_0038E150 __asm__("D_001D55E8_0038E150");
extern u8 font_page_handles_0038E150[] __asm__("D_0031CF50_0038E150");
extern u8 *font_active_palettes_0038E150 __asm__("D_001D5B3C_0038E150");
extern s32 font_current_kerning_0038E150 __asm__("D_001D55C8_0038E150");
extern u8 *font_active_pages_0038E150 __asm__("D_001D5B38_0038E150");
extern u8 font_palette_handles_0038E150[] __asm__("D_0031CFD0_0038E150");
extern s32 current_font_tables_0038E150 __asm__("D_001D55C4");
__asm__(".extern D_001D5B38, 4");
__asm__(".extern D_001D5B3C, 4");
__asm__(".extern D_001D55E8, 4");
extern s32 font_headers_0038E150[2] __asm__("D_001D55D0");
extern s32 font_glyph_tables_0038E150[2] __asm__("D_001D55D8");
extern s32 font_kerning_tables_0038E150[2] __asm__("D_001D55E0");
/* Selects font index as current: copies its header, glyph table and kerning data pointers and
   points at its texture and palette block tables. */
void font_select(s32 index) {
    font_current_index_0038E150 = index;
    font_current_header_0038E150 = font_headers_0038E150[index];
    current_font_tables_0038E150 = font_glyph_tables_0038E150[index];
    font_current_kerning_0038E150 = font_kerning_tables_0038E150[index];
    font_active_pages_0038E150 = font_page_handles_0038E150 + index * 64;
    font_active_palettes_0038E150 = font_palette_handles_0038E150 + index * 64;
}
/* localdecomp:end func_0038E150 */

extern s32 font_headers[];
extern s32 font_glyph_tables[];
extern s32 font_kerning_tables[];
extern s32 font_current_header;
extern s32 current_font_tables_0038E150;
extern s32 font_current_kerning;
extern u8 font_page_handles[];
extern u8 font_palette_handles[];
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_current_index;
