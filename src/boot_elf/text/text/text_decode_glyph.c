#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_ui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void font_select(s32);
/* --- end of declarations from other files --- */

/* declarations of 38E1F8.c's earlier functions (tools/port_from_us.py) */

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
