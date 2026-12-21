#include "common.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067A788 */
/*
 * ascii_to_charset_inplace: Converts the 0-terminated byte string arg0 in place: widens it to
 * big-endian 16-bit characters in a local buffer (high byte 0, up to 0x200 bytes) and converts
 * those back to the game's code page with ucs2_to_charset (func_L39_00595628) into arg0.
 */
extern void func_L39_00595628(u8 *, u8 *);

void func_L39_0067A788(u8 *str) {
    u8 buf[0x200];
    u8 *dst = buf;
    u8 *src = str;
    while (*src != 0) {
        *dst++ = 0;
        *dst++ = *src++;
    }
    *dst++ = 0;
    *dst++ = 0;
    func_L39_00595628(buf, str);
}
/* localdecomp:end func_L39_0067A788 */

/* localdecomp:start func_L39_0067A7E0 */
/*
 * Copies two strings that function func_L01_00451FB8 gives for the entries found by
 * func_L01_004127C0 at D_001A5E72 and at D_001A5E72 + 0xC0 into buffers just before and after
 * that address (func_001206F4 is the string copy), with func_L01_003EC898(0) before and
 * func_L01_00447450(0) and func_001260A0 after. The purpose is not confirmed.
 */
typedef struct S_0067A7E0 {
    u8 pad[0x10];
    s32 ***f10;
} S_0067A7E0;

extern u8 D_001A5E72[];
s32 func_L01_003EC898(s32);
S_0067A7E0 *func_L01_004127C0(u8 *);
s32 func_L01_00451FB8(s32);
void func_L01_00447450(s32);
s32 func_001206F4(void *, s32);
void func_001260A0(void);

void func_L39_0067A7E0(void) {
    S_0067A7E0 *entry;
    u8 *name_base;

    func_L01_003EC898(0);
    name_base = D_001A5E72;
    entry = func_L01_004127C0(name_base);
    if (entry != 0) {
        func_001206F4(name_base - 0x20, func_L01_00451FB8(**entry->f10));
        func_001206F4(name_base + 0x100, (s32)(name_base - 0x20));
    }
    entry = func_L01_004127C0(name_base + 0xC0);
    if (entry != 0) {
        func_001206F4(name_base + 0xA0, func_L01_00451FB8(**entry->f10));
    }
    func_L01_00447450(0);
    func_001260A0();
}
/* localdecomp:end func_L39_0067A7E0 */
