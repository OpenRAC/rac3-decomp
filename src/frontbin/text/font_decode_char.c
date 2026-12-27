#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */


/* localdecomp:start func_0038E0A8 */
/* Reads one character code from str at index into code. Bytes below 0x80 are the code itself;
   otherwise the code takes two bytes. Returns the number of extra bytes used (0 or 1). */
s32 font_decode_char(u8 *str, s32 index, s32 *code) {
    u8 *at = str + index;
    s32 extra = 0;
    s32 first_byte = at[0];
    *code = first_byte;
    if (first_byte & 0x80) {
        extra = 1;
        *code = (((first_byte & 0x7F) << 8) | at[1]) + 0x7F;
    }
    return extra;
}
/* localdecomp:end func_0038E0A8 */

/* localdecomp:start func_0038E0E8 */
/* the copy of `fonts_init_mp` */
void font_register(s32, void *, void *);
void font_select(s32);
extern u8 first_font_glyph_table[];
extern u8 first_font_texture_header[];
extern u8 second_font_glyph_table[];
extern u8 second_font_texture_header[];

/* Registers font 0 and font 1 from their fixed data and selects font 0. */
void fonts_init(void) {
    font_register(0, first_font_texture_header, first_font_glyph_table);
    font_register(1, second_font_texture_header, second_font_glyph_table);
    font_select(0);
}
/* localdecomp:end func_0038E0E8 */
