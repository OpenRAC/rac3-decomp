#include "common.h"

/* localdecomp:start func_L39_00518C30 */
/*
 * inet_aton: Parses a dotted IPv4 address string into *addr in network byte order. It accepts
 * the BSD forms a.b.c.d, a.b.c, a.b and a, where the last part fills the remaining bytes; each
 * part is read with strtoul_r (func_L39_00518A78), so it may be hex or octal. Returns 1 on
 * success and 0 for a bad string or a part out of range. The value is byte swapped with htonl
 * (func_L39_00518A38) before it is stored; *addr is untouched when addr is 0.
 */
extern u32 func_L39_00518A78(const char *nptr, char **endptr, s32 base, s32 *parse_err);
extern u32 func_L39_00518A38(u32 x);

s32 func_L39_00518C30(const char *cp, u32 *addr) {
    u32 value;
    u32 parts[4];
    u32 *part_ptr = parts;
    char *end_ptr;
    s32 parse_err;
    s32 dot_count = 0;
    s32 finished = 0;
    char ch;
    u8 uch;

    do {
        parse_err = 0;
        value = func_L39_00518A78(cp, &end_ptr, 0, &parse_err);
        if (parse_err == 34 || end_ptr == cp) {
            return 0;
        }
        cp = end_ptr;
        *part_ptr = value;
        ch = uch = *cp;
        if (ch == 0) {
            finished = 1;
        } else if (ch == '.') {
            if (dot_count == 3) {
                return 0;
            }
            cp++;
            part_ptr++;
            dot_count++;
        } else {
            if ((u32)(uch - 9) >= 5 && uch != ' ') {
                return 0;
            }
            finished = 1;
        }
    } while (!finished);

    switch (dot_count) {
    case 0:
        break;
    case 1:
        if (value > 0xFFFFFF || parts[0] > 0xFF) {
            return 0;
        }
        value |= parts[0] << 24;
        break;
    case 2:
        if (value > 0xFFFF || parts[0] > 0xFF || parts[1] > 0xFF) {
            return 0;
        }
        value |= (parts[0] << 24) | (parts[1] << 16);
        break;
    case 3:
        if (value > 0xFF || parts[0] > 0xFF || parts[1] > 0xFF || parts[2] > 0xFF) {
            return 0;
        }
        value |= (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8);
        break;
    }
    if (addr) {
        *addr = func_L39_00518A38(value);
    }
    return 1;
}
/* localdecomp:end func_L39_00518C30 */

LINKER_REMNANT("asm/levels", func_L39_00518E38);

LINKER_REMNANT("asm/levels", func_L39_00518E40);

/* localdecomp:start func_L39_00518E48 */
/*
 * inet_ntoa: Formats the IPv4 address given as arg0 (s32, network byte order) as dotted text
 * and returns a pointer to a static 18-byte buffer (D_L39_00453DB8), as BSD inet_ntoa does. The
 * buffer is first filled from a template (D_L39_00479AA0), then inet_ntop (func_L39_00518EA8)
 * writes the text with family 2 (AF_INET) and size 0x12.
 */
typedef struct S_00518E48 {
    long text_lo;
    long text_mid;
    u16 text_end;
} S_00518E48;

extern S_00518E48 D_L39_00479AA0;
extern S_00518E48 D_L39_00453DB8;
extern void *func_L39_00518EA8(s32, s32 *, S_00518E48 *, s32);

S_00518E48 *func_L39_00518E48(s32 addr) {
    s32 addr_copy = addr;
    D_L39_00453DB8.text_lo = D_L39_00479AA0.text_lo;
    D_L39_00453DB8.text_mid = D_L39_00479AA0.text_mid;
    D_L39_00453DB8.text_end = D_L39_00479AA0.text_end;
    func_L39_00518EA8(2, &addr_copy, &D_L39_00453DB8, 0x12);
    return &D_L39_00453DB8;
}
/* localdecomp:end func_L39_00518E48 */

/* localdecomp:start func_L39_00518EA8 */
/*
 * inet_ntop: Converts a binary address to text. Only family a0 == 2 (AF_INET) is supported and
 * goes to inet_ntop4 (func_L39_00518F20); any other family sets errno to 0x6A (EAFNOSUPPORT)
 * and returns 0. src is the address bytes, dst the output buffer and size its size.
 */
struct S_00518E48;
extern void *func_L39_00518F20(u8 *, void *, u32);
extern s32 *func_L39_005192F8(void);
extern s32 func_L39_00518FD0(void);
extern s32 *func_0011A6E0(void);
/* Converts a binary address to text. Only family 2 (AF_INET) is supported and goes to inet_ntop4
   (func_L39_00518F20); any other family sets errno to 0x6A (EAFNOSUPPORT) and returns 0.
   Parameters: family the address family, src the address bytes, dst the output buffer, size its
   size. */
void *func_L39_00518EA8(s32 family, s32 *src, struct S_00518E48 *dst, s32 size) {
    s32 *errno_global;
    if (family == 2) {
        return func_L39_00518F20((u8 *)src, dst, size);
    }
    *func_L39_005192F8() = 0x6A;
    if (func_L39_00518FD0() != 0) {
        errno_global = func_0011A6E0();
        *errno_global = *func_L39_005192F8();
    }
    return 0;
}
/* localdecomp:end func_L39_00518EA8 */

/* localdecomp:start func_L39_00518F20 */
/*
 * inet_ntop4: Writes the four bytes at a0 into dst (a1) as dotted decimal text through snprintf
 * (func_00128BA8, 16 bytes, format string D_00479AB8) and returns dst. If the text does not fit
 * in size (a2) it sets errno to 0x1C (ENOSPC) and returns 0.
 */
extern s32 D_00479AB8[];
s32 func_00128BA8(void *, s32, void *, s32, s32, s32, s32);
s32 *func_L39_005192F8(void);
s32 func_L39_00518FD0(void);
s32 *func_0011A6E0(void);
s32 func_001206F4(void *, void *);

/* Writes the four bytes at src into dst as dotted decimal text through snprintf (func_00128BA8,
   format string D_00479AB8) and returns dst. If the text does not fit in size it sets errno to
   0x1C (ENOSPC) and returns 0. */
void *func_L39_00518F20(u8 *src, void *dst, u32 size) {
    u8 text[16];
    s32 *errno_global;
    if (size < func_00128BA8(text, 16, D_00479AB8, src[0], src[1], src[2], src[3])) {
        *func_L39_005192F8() = 0x1C;
        if (func_L39_00518FD0() != 0) {
            errno_global = func_0011A6E0();
            *errno_global = *func_L39_005192F8();
        }
        return 0;
    }
    func_001206F4(dst, text);
    return dst;
}
/* localdecomp:end func_L39_00518F20 */

LINKER_REMNANT("asm/levels", func_L39_00518FC8);

