#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00518C30 */
/*
 * inet_aton: Parses a dotted IPv4 address string into *addr in network byte order. It accepts
 * the BSD forms a.b.c.d, a.b.c, a.b and a, where the last part fills the remaining bytes; each
 * part is read with strtoul_r (`dnas_strtoul_r`), so it may be hex or octal. Returns 1 on
 * success and 0 for a bad string or a part out of range. The value is byte swapped with htonl
 * (`byte_swap_u32`) before it is stored; *addr is untouched when addr is 0.
 */
extern u32 dnas_strtoul_r(const char *nptr, char **endptr, s32 base, s32 *parse_err);
extern u32 byte_swap_u32(u32 x);

s32 inet_aton(const char *cp, u32 *addr) {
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
        value = dnas_strtoul_r(cp, &end_ptr, 0, &parse_err);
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
        *addr = byte_swap_u32(value);
    }
    return 1;
}
/* localdecomp:end func_L39_00518C30 */

LINKER_REMNANT("asm/levels", func_L39_00518E38);

LINKER_REMNANT("asm/levels", func_L39_00518E40);

/* localdecomp:start func_L39_00518E48 */
/*
 * inet_ntoa: Formats the IPv4 address given as arg0 (s32, network byte order) as dotted text
 * and returns a pointer to a static 18-byte buffer (`inet_ntoa_buffer`), as BSD inet_ntoa does. The
 * buffer is first filled from a template (`inet_ntoa_template`), then inet_ntop (`inet_ntop`)
 * writes the text with family 2 (AF_INET) and size 0x12.
 */
typedef struct InetNtoaText {
    long text_lo;
    long text_mid;
    u16 text_end;
} InetNtoaText;

extern InetNtoaText inet_ntoa_template;
extern InetNtoaText inet_ntoa_buffer;
extern void *inet_ntop(s32, s32 *, InetNtoaText *, s32);

InetNtoaText *inet_ntoa(s32 addr) {
    s32 addr_copy = addr;
    inet_ntoa_buffer.text_lo = inet_ntoa_template.text_lo;
    inet_ntoa_buffer.text_mid = inet_ntoa_template.text_mid;
    inet_ntoa_buffer.text_end = inet_ntoa_template.text_end;
    inet_ntop(2, &addr_copy, &inet_ntoa_buffer, 0x12);
    return &inet_ntoa_buffer;
}
/* localdecomp:end func_L39_00518E48 */

/* localdecomp:start func_L39_00518EA8 */
/*
 * inet_ntop: Converts a binary address to text. Only family a0 == 2 (AF_INET) is supported and
 * goes to inet_ntop4 (`inet_ntop4`); any other family sets errno to 0x6A (EAFNOSUPPORT)
 * and returns 0. src is the address bytes, dst the output buffer and size its size.
 */
struct InetNtoaText;
extern void *inet_ntop4(u8 *, void *, u32);
extern s32 *net_errno_ptr(void);
extern s32 func_L39_00518FD0(void);
extern s32 *libc_context_slot(void);
/* Converts a binary address to text. Only family 2 (AF_INET) is supported and goes to inet_ntop4
   (`inet_ntop4`); any other family sets errno to 0x6A (EAFNOSUPPORT) and returns 0.
   Parameters: family the address family, src the address bytes, dst the output buffer, size its
   size. */
void *inet_ntop(s32 family, s32 *src, struct InetNtoaText *dst, s32 size) {
    s32 *errno_global;
    if (family == 2) {
        return inet_ntop4((u8 *)src, dst, size);
    }
    *net_errno_ptr() = 0x6A;
    if (func_L39_00518FD0() != 0) {
        errno_global = libc_context_slot();
        *errno_global = *net_errno_ptr();
    }
    return 0;
}
/* localdecomp:end func_L39_00518EA8 */

/* localdecomp:start func_L39_00518F20 */
/*
 * inet_ntop4: Writes the four bytes at a0 into dst (a1) as dotted decimal text through snprintf
 * (`debug_snprintf`, 16 bytes, format string `inet_ntop4_format`) and returns dst. If the text does not fit
 * in size (a2) it sets errno to 0x1C (ENOSPC) and returns 0.
 */
extern s32 inet_ntop4_format[];
s32 debug_snprintf(void *, s32, void *, s32, s32, s32, s32);
s32 *net_errno_ptr(void);
s32 func_L39_00518FD0(void);
s32 *libc_context_slot(void);
s32 mp_strcpy(void *, void *);

/* Writes the four bytes at src into dst as dotted decimal text through snprintf (`debug_snprintf`,
   format string `inet_ntop4_format`) and returns dst. If the text does not fit in size it sets errno to
   0x1C (ENOSPC) and returns 0. */
void *inet_ntop4(u8 *src, void *dst, u32 size) {
    u8 text[16];
    s32 *errno_global;
    if (size < debug_snprintf(text, 16, inet_ntop4_format, src[0], src[1], src[2], src[3])) {
        *net_errno_ptr() = 0x1C;
        if (func_L39_00518FD0() != 0) {
            errno_global = libc_context_slot();
            *errno_global = *net_errno_ptr();
        }
        return 0;
    }
    mp_strcpy(dst, text);
    return dst;
}
/* localdecomp:end func_L39_00518F20 */

LINKER_REMNANT("asm/levels", func_L39_00518FC8);

