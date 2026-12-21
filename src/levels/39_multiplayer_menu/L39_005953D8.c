#include "common.h"

/* localdecomp:start func_L39_005953D8 */
/*
 * charset_to_ucs2_char: Converts one character code of the game's code page to its 16-bit
 * Unicode value. Codes below 0x80, or any code when no table is loaded (D_001D714C == 0), are
 * returned as they are; otherwise the value is looked up at index v - 33 in the table
 * (D_001D7150) and byte swapped when the table is little-endian (D_001D714D).
 */
extern u8 D_001D714C_sda;
extern u8 D_001D714D_sda;
extern u8 *D_001D7150_sda;

s32 func_L39_005953D8(s32 code) {
    s32 value = code;
    if (value >= 0x80 && D_001D714C_sda != 0) {
        value = (s16)((u16 *)D_001D7150_sda)[value - 33];
        if (D_001D714D_sda != 0) {
            value = ((value & 0xFF) << 8) | ((value >> 8) & 0xFF);
        }
    }
    return (s16)value;
}
/* localdecomp:end func_L39_005953D8 */

/* localdecomp:start func_L39_00595430 */
/*
 * ucs2_to_charset_char: The reverse of charset_to_ucs2_char: finds the code page code for a
 * 16-bit Unicode character c. Without a table it returns the low byte. It tries the direct
 * range first, then walks the table entries from the limit (the smaller of the table size and
 * D_001D715C), numbering the entries of 0x80 and above, skipping the numbers 0, 0x25 and 0x5C,
 * and returns the number plus D_001D7158 when the entry matches. Returns 0x20 (space) if there
 * is no match.
 */
extern u8 D_001D714C_sda;
extern s32 D_001D7148_sda;
extern s32 D_001D715C_sda;
extern s32 D_001D7154_sda;
extern s32 D_001D7158_sda;
extern s32 func_L39_005953D8(s32 v);

s32 func_L39_00595430(s16 c) {
    s32 found;
    s32 limit;
    s32 entry_count;
    s32 code_no;
    s32 direct_index;
    s32 table_index;
    s32 entry;

    if (D_001D714C_sda == 0) {
        return c & 0xFF;
    }
    found = -1;
    entry_count = D_001D7148_sda;
    limit = D_001D715C_sda;
    if (entry_count < limit) {
        limit = entry_count;
    }
    code_no = D_001D7154_sda;
    for (direct_index = 0; found < 0 && direct_index < limit; direct_index++) {
        if (direct_index == c - 32) {
            found = c;
        }
    }
    for (table_index = limit; found < 0 && table_index < D_001D7148_sda; table_index++) {
        entry = func_L39_005953D8(table_index);
        if (entry >= 0x80) {
            switch ((u8)code_no) {
            case 0:
            case 0x25:
            case 0x5C:
                code_no++;
                break;
            }
            if (entry == c) {
                found = code_no + D_001D7158_sda;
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
/*
 * charset_to_ucs2: Converts the 0-terminated code page string src to a 0-terminated string of
 * 16-bit big-endian Unicode characters in dst. Reads each character with func_0038E0A8 (which
 * may take more than one byte) and maps it with charset_to_ucs2_char.
 */
extern void func_L39_00595020(void);
extern s32 func_0038E0A8(u8 *p, s32 off, s32 *out);
extern s32 func_L39_005953D8(s32 v);

void func_L39_00595570(u8 *src, u8 *dst) {
    s32 code = 0;
    s32 src_pos = 0;
    s32 dst_pos = 0;
    s32 ucs2;

    func_L39_00595020();
    if (src[0] != 0) {
        do {
            src_pos += func_0038E0A8(src, src_pos, &code);
            src_pos++;
            ucs2 = func_L39_005953D8(code);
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
 * ucs2_to_charset: Converts the big-endian 16-bit Unicode string a0 (ended by a 0 code) to code
 * page bytes in a1, with a0's characters mapped by ucs2_to_charset_char. A result with bit
 * 0x8000 set takes two bytes, otherwise one. Ends the output with a 0 byte.
 */
extern void func_L39_00595020(void);
extern s32 func_L39_00595430(s16 ucs2);

void func_L39_00595628(void *in, void *out) {
    u8 *src = in;
    u8 *dst = out;
    s32 out_pos = 0;
    s32 ucs2;
    s32 code;

    func_L39_00595020();
    while (src[0] | src[1]) {
        ucs2 = (src[0] << 8) | src[1];
        code = func_L39_00595430(ucs2);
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
/*
 * ucs2_to_utf8: Converts a 0-terminated big-endian 16-bit Unicode string to a UTF-8 string in
 * dst, one character at a time with ucs2_to_utf8_char.
 */
extern void func_L39_00595098(u8 *, u8 *);
extern s32 func_00120884(u8 *);

void func_L39_005956D0(u8 *src, u8 *dst) {
    s32 out_pos = 0;
    u8 *cur;

    if (src[0] | src[1]) {
        cur = src;
        do {
            func_L39_00595098(cur, dst + out_pos);
            cur += 2;
            out_pos += func_00120884(dst + out_pos);
        } while (cur[0] | cur[1]);
    }
    dst[out_pos] = 0;
}
/* localdecomp:end func_L39_005956D0 */

/* localdecomp:start func_L39_00595760 */
/*
 * utf8_to_ucs2: Converts a UTF-8 string s to a 0-terminated string of big-endian 16-bit
 * characters in d, reading one UTF-8 character at a time with func_L39_00595248 (which advances
 * pos).
 */
extern s32 func_L39_00595248(u8 *utf8, s32 *pos);

void func_L39_00595760(u8 *utf8, u8 *ucs2) {
    s32 pos = 0;
    s32 out_pos = 0;
    s32 code;

    if (*utf8 != 0) {
        do {
            code = func_L39_00595248(utf8, &pos);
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
/*
 * charset_to_utf8: Converts the code page string a0 to UTF-8 in a1, through a 0x800-byte
 * scratch buffer of 16-bit characters.
 */
extern void func_0011D534(void *, s32, s32);
extern void func_L39_00595570(u8 *, u8 *);
extern void func_L39_005956D0(u8 *, u8 *);

void func_L39_005957F0(void *src, void *dst) {
    u8 ucs2_buf[0x800];
    func_0011D534(ucs2_buf, 0, 0x800);
    func_L39_00595570(src, ucs2_buf);
    func_L39_005956D0(ucs2_buf, dst);
}
/* localdecomp:end func_L39_005957F0 */

/* localdecomp:start func_L39_00595848 */
/*
 * utf8_to_charset: Converts the UTF-8 string a0 to the code page in a1, through a 0x800-byte
 * scratch buffer of 16-bit characters.
 */
extern void func_0011D534(void *, s32, s32);
extern void func_L39_00595760(u8 *, u8 *);
extern void func_L39_00595628(void *, void *);

void func_L39_00595848(void *src, void *dst) {
    u8 ucs2_buf[0x800];
    func_0011D534(ucs2_buf, 0, 0x800);
    func_L39_00595760(src, ucs2_buf);
    func_L39_00595628(ucs2_buf, dst);
}
/* localdecomp:end func_L39_00595848 */

/* localdecomp:start func_L39_005958A0 */
/*
 * text_to_utf8_n: Converts the first a2 bytes at a1 (code page text) to UTF-8 in a0: copies
 * them to a scratch buffer (D_L39_00481D00), ends it with a 0 and runs charset_to_utf8.
 */
extern u8 D_L39_00481D00[];
extern void func_00120D28(void *, s32, s32);
extern void func_L39_005957F0(void *, void *);

void func_L39_005958A0(s32 dst, s32 src, s32 len) {
    s32 len_copy;
    len_copy = len;
    func_00120D28(D_L39_00481D00, src, len);
    D_L39_00481D00[len_copy] = 0;
    func_L39_005957F0(D_L39_00481D00, dst);
}
/* localdecomp:end func_L39_005958A0 */

/* localdecomp:start func_L39_005958F8 */
/*
 * text_from_utf8_n: The reverse: converts the first a2 bytes of the UTF-8 text at a1 to the
 * code page in a0, through a scratch buffer (D_L39_00482100) and utf8_to_charset.
 */
extern u8 D_L39_00482100[];
extern void func_00120D28(void *, s32, s32);
extern void func_L39_00595848(void *, void *);

void func_L39_005958F8(s32 dst, s32 src, s32 len) {
    func_00120D28(D_L39_00482100, src, len);
    D_L39_00482100[len] = 0;
    func_L39_00595848(D_L39_00482100, dst);
}
/* localdecomp:end func_L39_005958F8 */
