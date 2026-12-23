#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_decode_glyph.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_select(s32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */
typedef struct { s16 x; s16 y; } FontPageSize;
typedef struct {
    u8 n0; u8 n1; u8 p2[0x2E];
    u8 k30[0x10];
    u8 k40[0x10];
    FontPageSize pt[0x10];
    s32 o90[0x10];
    s32 oD0[0x10];
} FontHeader;
extern FontHeader *font_headers[2];
extern s32 frame_counter_total;
extern s32 font_upload_stamp;
extern u8 *font_active_pages;
extern u8 *font_active_palettes;
extern s32 font_upload_dirty;
extern s32 font_current_index;
extern s32 font_palette_handles[][16];
extern s32 font_page_handles[][16];
extern s32 upload_palette(s32 a, s32 b);
extern s32 upload_texture(s32, s32, s32, s32);

/* localdecomp:start func_0038E488 */
/* Reads the glyph code at text[pos] into *code. A byte with the top bit set starts a two-byte
   code (offset by 0x7F); returns 1 in that case, else 0, so the caller can skip the extra byte. */
s32 font_decode_char(u8 *text, s32 pos, s32 *code) {
    u8 *bytes = text + pos;
    s32 extra_bytes = 0;
    s32 first_byte = bytes[0];
    *code = first_byte;
    if (first_byte & 0x80) {
        extra_bytes = 1;
        *code = (((first_byte & 0x7F) << 8) | bytes[1]) + 0x7F;
    }
    return extra_bytes;
}
/* localdecomp:end func_0038E488 */

extern u8 first_font_texture_header[];
extern u8 first_font_glyph_table[];
extern u8 second_font_texture_header[];
extern u8 second_font_glyph_table[];
extern void font_register(s32, void *, void *);
/* localdecomp:start func_0038E4C8 */
/* Registers both fonts and selects font 0. */
void fonts_init(void) {
    font_register(0, first_font_texture_header, first_font_glyph_table);
    font_register(1, second_font_texture_header, second_font_glyph_table);
    font_select(0);
}
/* localdecomp:end func_0038E4C8 */
