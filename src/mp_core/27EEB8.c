#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027EEB8 */
typedef int u128_t __attribute__((mode(TI)));
extern s32 D_002446A8;
extern s32 D_00240310_0027EEB8;
extern s32 D_00240314_0027EEB8;
extern u8 D_00242CE0[];
extern u8 D_00242CF0[];
void func_0027EEB8(s32 y0, s32 y1, s32 x0, s32 x1, unsigned long c) {
    u8 *r;
    u8 *p;
    u8 *q;
    u8 *s;
    u8 *t;
    u8 *q0;
    *(s32 *)(D_002446A8 + 0) = 0x10000005;
    *(s32 *)(D_002446A8 + 4) = 0;
    *(s32 *)(D_002446A8 + 8) = 0;
    *(s32 *)(D_002446A8 + 0xC) = 0x50000005;
    r = (u8 *)D_002446A8;
    D_002446A8 = (s32)r + 0x10;
    *(u128_t *)(r + 0x10) = *(u128_t *)D_00242CE0;
    *(s16 *)D_002446A8 = -0x7FFF;
    p = (u8 *)D_002446A8;
    q0 = p + 0x10;
    D_002446A8 = (s32)q0;
    *(long *)(p + 0x10) = 0x144;
    *(unsigned long *)(q0 + 8) = c;
    s = (u8 *)D_002446A8;
    D_002446A8 = (s32)s + 0x10;
    *(u128_t *)(s + 0x10) = *(u128_t *)D_00242CF0;
    *(s16 *)D_002446A8 = -0x7FFC;
    t = (u8 *)D_002446A8;
    q = t + 0x10;
    D_002446A8 = (s32)q;
    *(long *)(t + 0x10) = ((x0 << 4) + D_00240310_0027EEB8 - 8) | ((long)((y0 << 4) + D_00240314_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 8) = ((x1 << 4) + D_00240310_0027EEB8 - 8) | ((long)((y0 << 4) + D_00240314_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 0x10) = ((x0 << 4) + D_00240310_0027EEB8 - 8) | ((long)((y1 << 4) + D_00240314_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    *(long *)(q + 0x18) = ((x1 << 4) + D_00240310_0027EEB8 - 8) | ((long)((y1 << 4) + D_00240314_0027EEB8 - 8) << 16) | 0xFFFFF000000000UL;
    D_002446A8 = D_002446A8 + 0x20;
}
/* localdecomp:end func_0027EEB8 */
