#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00292108 */
extern s32 D_001FC450[];
void func_00292108(unsigned long **pp, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    *(*pp)++ = 0x7000000000000001UL;
    *(*pp)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*pp)++ = 0;
    *(*pp)++ = 0x3F;
    *(*pp)++ = 0;
    *(*pp)++ = 0x19;
    *(*pp)++ = ((long)(a1 - 1) << 16) | ((long)(a2 - 1) << 48);
    *(*pp)++ = 0x41;
    *(*pp)++ = ((long)D_001FC450[2] >> 13) | ((long)a3 << 16) | 0xFF00000001000000UL;
    *(*pp)++ = 0x4D;
    *(*pp)++ = 0x30802;
    *(*pp)++ = 0x48;
    *(*pp)++ = (D_001FC450[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*pp)++ = 0x4F;
    *(*pp)++ = 0x80000000A4UL;
    *(*pp)++ = 0x43;
    *(*pp)++ = 0x4400000000000001UL;
    *(*pp)++ = 0x5510;
    *(*pp)++ = 0x346;
    *(*pp)++ = 0xFFFFFFFFUL;
    *(*pp)++ = (long)a4 | ((long)a5 << 16);
    *(*pp)++ = (long)a6 | ((long)a7 << 16);
    *(*pp)++ = 0x3000000000000001UL;
    *(*pp)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*pp)++ = 0;
    *(*pp)++ = 0x3F;
    *(*pp)++ = (D_001FC450[2] >> 13) | 0x31000000;
    *(*pp)++ = 0x4F;
    *(*pp)++ = 0;
    *(*pp)++ = 0x3F;
}
/* localdecomp:end func_00292108 */

/* localdecomp:start func_002923E8 */
extern s32 D_001FC450[];
void func_002923E8(unsigned long **pp, s32 a1) {
    s32 i;
    s32 x0, x1;
    long step0, step1; /* steps kept in registers, not folded into the adds */
    *(*pp)++ = 0x8000000000000001UL;
    *(*pp)++ = 0xEEEEEEEEEEEEEEEEUL;
    *(*pp)++ = (D_001FC450[1] >> 13) | 0x2080000 | 0x3FFF00000000UL;
    *(*pp)++ = 0x4D;
    *(*pp)++ = (D_001FC450[2] >> 13) | 0x31000000 | 0x100000000UL;
    *(*pp)++ = 0x4F;
    *(*pp)++ = 0x30000;
    *(*pp)++ = 0x48;
    *(*pp)++ = 0;
    *(*pp)++ = 0x19;
    *(*pp)++ = 0x33F000001FF0000UL;
    *(*pp)++ = 0x41;
    *(*pp)++ = 0;
    *(*pp)++ = 0x3F;
    *(*pp)++ = 0;
    *(*pp)++ = 0x15;
    if (a1) {
        *(*pp)++ = (D_001FC450[2] >> 8) | 0x2B220000 | 0x680000000UL;
        *(*pp)++ = 7;
    } else {
        *(*pp)++ = 7;
        *(*pp)++ = (D_001FC450[2] >> 8) | 0x2B220000 | 0xE80000000UL;
    }
    *(*pp)++ = 0x2400000000000001UL;
    *(*pp)++ = 1;
    if (a1) {
        *(*pp)++ = 0x3F80000040808080UL;
    } else {
        *(*pp)++ = 0x3F80000080808080UL;
    }
    *(*pp)++ = 0x316;
    *(*pp)++ = 0x4400000000008020UL;
    *(*pp)++ = 0x5353;
    x0 = 8;
    x1 = 8;
    step0 = 0x10;
    step1 = 0x10;
    for (i = 0; i < 32; i++) {
        *(*pp)++ = ((x0 << 4) - 0x78) | 0x80000;
        *(*pp)++ = x1 << 4;
        *(*pp)++ = ((x0 << 4) + 8) | 0x34080000;
        *(*pp)++ = ((x1 << 4) + 0x80) | 0x34000000;
        x0 += step0;
        x1 += step1;
    }
}
/* localdecomp:end func_002923E8 */
