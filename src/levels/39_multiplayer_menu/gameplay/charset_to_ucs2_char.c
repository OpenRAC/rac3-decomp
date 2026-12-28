#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/charset_to_ucs2_char.h"

/* localdecomp:start func_L39_005953D8 */
extern u8 charset_table_loaded;
extern u8 charset_table_byte_swapped;
extern u8 *charset_table_entries;

/*
 * Converts one character to UCS-2 with the character table. Converts one character code of the
 * game's code page to its 16-bit Unicode value. Codes below 0x80, or any code when no table is
 * loaded (`charset_table_loaded` == 0), are returned as they are; otherwise the value is looked up
 * at index v - 33 in the table (`charset_table_entries`) and byte swapped when the table is
 * little-endian (`charset_table_byte_swapped`).
 */
s32 charset_to_ucs2_char(s32 code) {
    s32 value = code;
    if (value >= 0x80 && charset_table_loaded != 0) {
        value = (s16)((u16 *)charset_table_entries)[value - 33];
        if (charset_table_byte_swapped != 0) {
            value = ((value & 0xFF) << 8) | ((value >> 8) & 0xFF);
        }
    }
    return (s16)value;
}
/* localdecomp:end func_L39_005953D8 */

/* localdecomp:start func_L39_00595430 */
extern s32 charset_table_entry_count;
extern s32 charset_direct_limit;
extern s32 D_001D7154_sda;
extern s32 charset_table_code_base;
extern s32 charset_to_ucs2_char(s32 v);

/*
 * Finds the character of a UCS-2 code in the character table. The reverse of charset_to_ucs2_char:
 * finds the code page code for a 16-bit Unicode character c. Without a table it returns the low
 * byte.
 */
s32 ucs2_to_charset_char(s16 c) {
    s32 found;
    s32 limit;
    s32 entry_count;
    s32 code_no;
    s32 direct_index;
    s32 table_index;
    s32 entry;

    if (charset_table_loaded == 0) {
        return c & 0xFF;
    }
    found = -1;
    entry_count = charset_table_entry_count;
    limit = charset_direct_limit;
    if (entry_count < limit) {
        limit = entry_count;
    }
    code_no = D_001D7154_sda;
    for (direct_index = 0; found < 0 && direct_index < limit; direct_index++) {
        if (direct_index == c - 32) {
            found = c;
        }
    }
    for (table_index = limit; found < 0 && table_index < charset_table_entry_count; table_index++) {
        entry = charset_to_ucs2_char(table_index);
        if (ASIA_ONLY((u16))entry >= 0x80) {
            switch ((u8)code_no) {
            case 0:
            case 0x25:
            case 0x5C:
                code_no++;
                break;
            }
            if (entry == c) {
                found = code_no + charset_table_code_base;
            }
            code_no++;
        }
    }
    if (found > -1) {
        return found;
    }
    return 0x20;
}
/* localdecomp:end func_L39_00595430 */

/* localdecomp:start func_L39_00595570 */
extern void charset_setup(void);
extern s32 font_decode_char(u8 *p, s32 off, s32 *out);

/*
 * Converts text from the game's character set to UCS-2, high byte first. Converts the 0-terminated
 * code page string src to a 0-terminated string of 16-bit big-endian Unicode characters in dst.
 * Reads each character with `font_decode_char` (which may take more than one byte) and maps it
 * with charset_to_ucs2_char.
 */
void charset_to_ucs2(u8 *src, u8 *dst) {
    s32 code = 0;
    s32 src_pos = 0;
    s32 dst_pos = 0;
    s32 ucs2;

    charset_setup();
    if (src[0] != 0) {
        do {
            src_pos += font_decode_char(src, src_pos, &code);
            src_pos++;
            ucs2 = charset_to_ucs2_char(code);
            dst[dst_pos] = ucs2 >> 8;
            dst_pos++;
            dst[dst_pos] = ucs2;
            dst_pos++;
        } while (src[src_pos] != 0);
    }
    dst[dst_pos] = 0;
    dst_pos++;
    dst[dst_pos] = 0;
}
/* localdecomp:end func_L39_00595570 */

/* localdecomp:start func_L39_00595628 */
/*
 * Converts the big-endian 16-bit Unicode string a0 (ended by a 0 code) to code page bytes in a1,
 * with a0's characters mapped by ucs2_to_charset_char. A result with bit 0x8000 set takes two
 * bytes, otherwise one.
 */
extern s32 ucs2_to_charset_char(s16 ucs2);

/*
 * Converts UCS-2 text, high byte first, to the game's character set. Ends the output with a 0
 * byte.
 */
void ucs2_to_charset(void *in, void *out) {
    u8 *src = in;
    u8 *dst = out;
    s32 out_pos = 0;
    s32 ucs2;
    s32 code;

    charset_setup();
    while (src[0] | src[1]) {
        ucs2 = (src[0] << 8) | src[1];
        code = ucs2_to_charset_char(ucs2);
        if (code & 0x8000) {
            dst[out_pos++] = code >> 8;
            dst[out_pos++] = code;
        } else {
            dst[out_pos++] = code;
        }
        src += 2;
    }
    dst[out_pos] = 0;
}
/* localdecomp:end func_L39_00595628 */

/* localdecomp:start func_L39_005956D0 */
extern void ucs2_to_utf8_char(u8 *, u8 *);
extern s32 mp_strlen(u8 *);

/*
 * Converts UCS-2 text to UTF-8. Converts a 0-terminated big-endian 16-bit Unicode string to a
 * UTF-8 string in dst, one character at a time with ucs2_to_utf8_char.
 */
void ucs2_to_utf8(u8 *src, u8 *dst) {
    s32 out_pos = 0;
    u8 *cur;

    if (src[0] | src[1]) {
        cur = src;
        do {
            ucs2_to_utf8_char(cur, dst + out_pos);
            cur += 2;
            out_pos += mp_strlen(dst + out_pos);
        } while (cur[0] | cur[1]);
    }
    dst[out_pos] = 0;
}
/* localdecomp:end func_L39_005956D0 */

/* localdecomp:start func_L39_00595760 */
extern s32 utf8_next_char(u8 *utf8, s32 *pos);

/*
 * Converts UTF-8 text to UCS-2, high byte first. Converts a UTF-8 string s to a 0-terminated
 * string of big-endian 16-bit characters in d, reading one UTF-8 character at a time with
 * `utf8_next_char` (which advances pos).
 */
void utf8_to_ucs2(u8 *utf8, u8 *ucs2) {
    s32 pos = 0;
    s32 out_pos = 0;
    s32 code;

    if (*utf8 != 0) {
        do {
            code = utf8_next_char(utf8, &pos);
            ucs2[out_pos] = code >> 8;
            out_pos++;
            ucs2[out_pos] = code;
            out_pos++;
        } while (utf8[pos] != 0);
    }
    do {
        ucs2[out_pos++] = 0;
        ucs2[out_pos] = 0;
    } while (0);
}
/* localdecomp:end func_L39_00595760 */

/* localdecomp:start func_L39_005957F0 */
extern void mp_memset(void *, s32, s32);
extern void charset_to_ucs2(u8 *, u8 *);
extern void ucs2_to_utf8(u8 *, u8 *);

/*
 * Converts text from the game's character set to UTF-8. Converts the code page string a0 to UTF-8
 * in a1, through a 0x800-byte scratch buffer of 16-bit characters.
 */
void charset_to_utf8(void *src, void *dst) {
    u8 ucs2_buf[0x800];
    mp_memset(ucs2_buf, 0, 0x800);
    charset_to_ucs2(src, ucs2_buf);
    ucs2_to_utf8(ucs2_buf, dst);
}
/* localdecomp:end func_L39_005957F0 */

/* localdecomp:start func_L39_00595848 */
extern void utf8_to_ucs2(u8 *, u8 *);
extern void ucs2_to_charset(void *, void *);

/*
 * Converts text from UTF-8 to the game's character set. Converts the UTF-8 string a0 to the code
 * page in a1, through a 0x800-byte scratch buffer of 16-bit characters.
 */
void utf8_to_charset(void *src, void *dst) {
    u8 ucs2_buf[0x800];
    mp_memset(ucs2_buf, 0, 0x800);
    utf8_to_ucs2(src, ucs2_buf);
    ucs2_to_charset(ucs2_buf, dst);
}
/* localdecomp:end func_L39_00595848 */

/* localdecomp:start func_L39_005958A0 */
/*
 * Converts the first a2 bytes at a1 (code page text) to UTF-8 in a0: copies them to a scratch
 * buffer (`text_to_utf8_scratch`), ends it with a 0 and runs charset_to_utf8.
 */
extern u8 text_to_utf8_scratch[];
extern void mp_strncpy(void *, s32, s32);
extern void charset_to_utf8(void *, void *);

/* Converts at most `len` bytes of text to UTF-8. */
void text_to_utf8_n(s32 dst, s32 src, s32 len) {
    s32 len_copy;
    len_copy = len;
    mp_strncpy(text_to_utf8_scratch, src, len);
    text_to_utf8_scratch[len_copy] = 0;
    charset_to_utf8(text_to_utf8_scratch, dst);
}
/* localdecomp:end func_L39_005958A0 */

/* localdecomp:start func_L39_005958F8 */
/*
 * The reverse: converts the first a2 bytes of the UTF-8 text at a1 to the code page in a0, through
 * a scratch buffer (`text_from_utf8_scratch`) and utf8_to_charset.
 */
extern u8 text_from_utf8_scratch[];
extern void utf8_to_charset(void *, void *);

/* Converts at most `len` bytes of UTF-8 to the game's character set. */
void text_from_utf8_n(s32 dst, s32 src, s32 len) {
    mp_strncpy(text_from_utf8_scratch, src, len);
    text_from_utf8_scratch[len] = 0;
    utf8_to_charset(text_from_utf8_scratch, dst);
}
/* localdecomp:end func_L39_005958F8 */
