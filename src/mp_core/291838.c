#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00291838(void);
extern void func_00291F50(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00291838 */
#include "vu0.h"
extern void func_00290530(long **, s32, s32, s32, s32, s32, s32, s32, s32);
__asm__(".extern D_00242680, 1");
__asm__(".extern D_00242668, 4");
__asm__(".extern D_0024266C, 4");
__asm__(".extern D_00242670, 4");
__asm__(".extern D_00242674, 4");
extern s32 D_00229410[];
extern s32 D_00241488, D_0024148C, D_00241490_00291838, D_00241498_00291838, D_0024149C_00291838, D_002414A4_00291838, D_002414A8, D_00241478;
extern u8 D_00242680;
extern s32 D_00242668, D_0024266C, D_00242670, D_00242674;
extern void func_00290490(long **, s32, s32, s32, s32, s32);
extern void func_00290D00(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_00290938(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_002912A0(s32, s32, s32);
extern void func_002912C8(s32, s32, s32);
extern void func_002912F0(s32, s32, s32);
extern void func_00291330(long **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_00291838(void) {
    long *d = (long *)D_00229410;
    long *p;
    s32 lw, lh, v;
    d[0] = 0x5000000000000001UL;
    d[1] = 0xEEEEEEEEEEEEEEEEUL;
    d[2] = 0;
    d[3] = 0x3F;
    d[4] = 0xA0000000A0UL;
    d[5] = 0x19;
    d[6] = 0x100000000UL;
    d[7] = 0x4F;
    d[8] = 0x60;
    d[9] = 0x15;
    d[10] = 5;
    d[11] = 9;
    d[12] = 0x3000000000000001UL;
    d[13] = 0xEEEEEEEEEEEEEEEEUL;
    d[14] = (D_0024149C_00291838 >> 13) | 0x40000;
    d[15] = 0x4D;
    d[16] = 0xFF000000FF0000UL;
    d[17] = 0x41;
    d[18] = 0x3040C;
    d[19] = 0x48;
    d[20] = 0x2400000000000001UL;
    d[21] = 1;
    d[22] = 0;
    d[23] = 0x306;
    p = d + 24;
    func_00290490(&p, 0xA0, 0xA0, 0x10A0, 0x10A0, 0);
    *p++ = 0x5000000000000001UL;
    *p++ = 0xEEEEEEEEEEEEEEEEUL;
    v = D_00241488;
    if (v & (v - 1)) {
        lw = 0x1F - plzcw_asm(v);
    } else {
        lw = 0x1E - plzcw_asm(v);
    }
    v = D_0024148C;
    if (v & (v - 1)) {
        lh = 0x1F - plzcw_asm(v);
    } else {
        lh = 0x1E - plzcw_asm(v);
    }
    *p++ = ((long)D_00241498_00291838 >> 8) | (((long)D_00241488 >> 6) << 14) | ((long)lw << 26) | ((long)lh << 30) | 0x400000000UL;
    *p++ = 7;
    *p++ = (D_0024149C_00291838 >> 13) | 0x40000;
    *p++ = 0x4D;
    *p++ = 0xFF000000FF0000UL;
    *p++ = 0x41;
    *p++ = 0x3040D;
    *p++ = 0x48;
    *p++ = 0x8000000088UL;
    *p++ = 0x43;
    *p++ = 0x2400000000000001UL;
    *p++ = 1;
    *p++ = D_00242668 | ((long)D_0024266C << 8) | ((long)D_00242670 << 16) | ((long)D_00242674 << 24);
    *p++ = 0x316;
    func_00290530(&p, 0x98, 0x98, 0, 0, 0x1098, 0x1098, D_00241488 << 4, D_0024148C << 4);
    *p++ = 0x1000000000008001UL;
    *p++ = 0xEEEEEEEEEEEEEEEEUL;
    *p++ = 0;
    *p++ = 0x3F;
    *p++ = 0x1000000000000001UL;
    *p++ = 0xEEEEEEEEEEEEEEEEUL;
    *p++ = 0x30802;
    *p++ = 0x48;
    if (D_00242680 == 1) {
        func_002912A0((s32)&p, D_0024149C_00291838, D_002414A8);
        func_002912A0((s32)&p, D_0024149C_00291838, D_002414A8);
    }
    func_00290D00((u8 **)&p, D_0024149C_00291838, 0x100, 0x100, D_002414A8, 0x80, 0x80);
    func_002912C8((s32)&p, D_002414A8, D_002414A4_00291838);
    if (D_00242680 == 1) {
        func_002912C8((s32)&p, D_002414A8, D_002414A4_00291838);
    }
    func_00290D00((u8 **)&p, D_002414A4_00291838, 0x80, 0x80, D_002414A8, 0x40, 0x40);
    func_002912F0((s32)&p, D_002414A8, D_002414A4_00291838);
    func_002912F0((s32)&p, D_002414A8, D_002414A4_00291838);
    func_002912F0((s32)&p, D_002414A8, D_002414A4_00291838);
    func_00290938(&p, D_002414A4_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    func_00290938(&p, D_00241490_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0, 0, 0);
    func_00291330(&p, D_002414A8, 0x40, 0x40, 1, 6, 6, D_002414A4_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    func_00291330(&p, D_002414A4_00291838, 0x40, 0x40, 1, 6, 6, D_00241490_00291838, 0x40, 0x40, 1, 0xA0, 0xA0, 0x4A0, 0x4A0, 0, 0,
                  0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
    D_00241478 = (u8 *)p - (u8 *)d;
}
/* localdecomp:end func_00291838 */

/* localdecomp:start func_00291F50 */
__asm__(".extern D_00242678, 4");
extern s32 D_00241490_00291F50, D_002414A8, D_002414A4_00291F50, D_00242678, D_0024147C;
extern u8 D_0022B410[];
extern void func_00290D00(u8 **, s32, s32, s32, s32, s32, s32);
extern void func_002912A0();
extern void func_00290610(u8 **, s32, s32, s32, s32, s32, s32);
void func_00291F50(void) {
    u8 *p = D_0022B410;
    func_00290D00(&p, D_00241490_00291F50, 0x40, 0x40, D_002414A8, 0x80, 0x80);
    func_00290D00(&p, D_002414A8, 0x80, 0x80, D_002414A4_00291F50, 0x100, 0x100);
    func_002912A0((s32)&p, D_002414A4_00291F50, D_002414A8);
    func_00290610(&p, D_002414A4_00291F50, 0x100, 0x100, 1, 0, D_00242678);
    D_0024147C = p - D_0022B410;
}
/* localdecomp:end func_00291F50 */

/* localdecomp:start func_00292010 */
extern s32 D_00241478;
extern u32 *D_002446A8;
__asm__(".extern D_00242664, 4");
extern s32 D_00242664;
extern s32 D_00229410[];
void func_00292010(void) {
    D_00242664 = 0x6000;
    D_002446A8[0] = (D_00241478 >> 4) | 0x30000000;
    D_002446A8[1] = (u32)D_00229410;
    D_002446A8[2] = 0;
    D_002446A8[3] = (D_00241478 >> 4) | 0x50000000;
    D_002446A8 += 4;
}
/* localdecomp:end func_00292010 */

/* localdecomp:start func_00292090 */
__asm__(".extern D_00242664, 4");
__asm__(".extern D_00242664, 4");
extern u32 *D_002446A8;
extern s32 D_0024147C;
extern u8 D_0022B410[];
extern s32 D_00242664;
void func_00292090(void) {
    D_002446A8[0] = (D_0024147C >> 4) | 0x30000000;
    D_002446A8[1] = (u32)D_0022B410;
    D_002446A8[2] = 0;
    D_002446A8[3] = (D_0024147C >> 4) | 0x50000000;
    D_00242664 = 0;
    D_002446A8 += 4;
}
/* localdecomp:end func_00292090 */
