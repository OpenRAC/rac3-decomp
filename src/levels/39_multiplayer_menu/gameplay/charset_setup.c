#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/charset_setup.h"

/* localdecomp:start func_L39_00595020 */
/*
 * The table `mp_keyboard_code_table` starts with a pair of marker bytes: if the first is 0xFF the
 * second is set to 0xFE and the table is treated as big-endian (`charset_table_byte_swapped` = 0),
 * otherwise if the second is 0xFF the first is set to 0xFE and it is little-endian
 * (`charset_table_byte_swapped` = 1).
 */
extern u8 mp_keyboard_code_table[];
extern u8 charset_table_loaded;
extern u8 charset_table_byte_swapped;
extern u8 *charset_table_entries;
extern s32 charset_table_entry_count;
extern s32 font_glyph_count(void);

/*
 * Prepares the game's text code page tables before a conversion. `charset_table_loaded` is set to
 * 1 (table loaded), `charset_table_entries` points at the entries after the marker and
 * `charset_table_entry_count` gets the entry count from `font_glyph_count`. Finds the byte order
 * of the character table from its first two bytes and sets the table up.
 */
void charset_setup(void) {
    if (mp_keyboard_code_table[0] == 0xFF) {
        mp_keyboard_code_table[1] = 0xFE;
        charset_table_loaded = 1;
        charset_table_byte_swapped = 0;
    } else if (mp_keyboard_code_table[1] == 0xFF) {
        mp_keyboard_code_table[0] = 0xFE;
        charset_table_loaded = 1;
        charset_table_byte_swapped = 1;
    }
    charset_table_entries = &mp_keyboard_code_table[2];
    charset_table_entry_count = font_glyph_count();
}
/* localdecomp:end func_L39_00595020 */

/* localdecomp:start func_L39_00595098 */
/*
 * Writes the UTF-8 bytes (1 to 6, then a 0 terminator) for the character whose 16-bit big-endian
 * code is at src (two bytes) into dst. The longer 4, 5 and 6 byte forms are included, though a
 * 16-bit code only ever needs up to 3.
 */
void ucs2_to_utf8_char(u8 *src, u8 *dst) {
    u32 c = ((src[0] << 8) | src[1]) & 0xFFFF;

    if (c < 0x80) {
        dst[0] = c & 0x7F;
        dst[1] = 0;
    } else if (c >= 0x80 && c < 0x800) {
        dst[0] = 0xC0 | ((c >> 6) & 0x1F);
        dst[1] = 0x80 | (c & 0x3F);
        dst[2] = 0;
    } else if (c >= 0x800 && c < 0x10000) {
        dst[0] = 0xE0 | ((c >> 12) & 0x0F);
        dst[1] = 0x80 | ((c >> 6) & 0x3F);
        dst[2] = 0x80 | (c & 0x3F);
        dst[3] = 0;
    } else if (c >= 0x10000 && c < 0x200000) {
        dst[0] = 0xF0 | ((c >> 18) & 0x07);
        dst[1] = 0x80 | ((c >> 12) & 0x3F);
        dst[2] = 0x80 | ((c >> 6) & 0x3F);
        dst[3] = 0x80 | (c & 0x3F);
        dst[4] = 0;
    } else if (c >= 0x200000 && c < 0x4000000) {
        dst[0] = 0xF8 | ((c >> 24) & 0x03);
        dst[1] = 0x80 | ((c >> 18) & 0x3F);
        dst[2] = 0x80 | ((c >> 12) & 0x3F);
        dst[3] = 0x80 | ((c >> 6) & 0x3F);
        dst[4] = 0x80 | (c & 0x3F);
        dst[5] = 0;
    } else if (c >= 0x4000000 && c < 0x80000000) {
        dst[0] = 0xFC | ((c >> 30) & 0x01);
        dst[1] = 0x80 | ((c >> 24) & 0x3F);
        dst[2] = 0x80 | ((c >> 18) & 0x3F);
        dst[3] = 0x80 | ((c >> 12) & 0x3F);
        dst[4] = 0x80 | ((c >> 6) & 0x3F);
        dst[5] = 0x80 | (c & 0x3F);
        dst[6] = 0;
    }
}
/* localdecomp:end func_L39_00595098 */
