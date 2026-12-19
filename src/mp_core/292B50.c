#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00292B50 */
extern s32 D_00241488_00292B50;
extern s32 D_0024148C_00292B50;
extern s32 D_002414B0_00292B50;
extern s32 D_00241484_00292B50;
extern u8 D_0022C8B0[];
extern s32 func_00292740();
extern void func_00290610(u8 **, s32, s32, s32, s32, s32, s32);
__asm__(".extern D_00241488_00292B50, 16");
__asm__(".extern D_0024148C_00292B50, 16");
__asm__(".extern D_002414B0_00292B50, 16");
__asm__(".extern D_00241484_00292B50, 16");
extern s32 func_00292108();
extern s32 func_002923E8();
void func_00292B50(void) {
    u8 *p;
    p = D_0022C8B0;
    func_00292108(&p, D_00241488_00292B50, D_0024148C_00292B50, D_00241488_00292B50 >> 6, 0, 0, (D_00241488_00292B50 + 1) << 4, (D_0024148C_00292B50 + 1) << 4);
    func_002923E8(&p, 1);
    func_00292740(&p, D_00241488_00292B50, D_0024148C_00292B50, D_00241488_00292B50 >> 6, 0, 0, (D_00241488_00292B50 + 1) << 4, (D_0024148C_00292B50 + 1) << 4, 0xFF82FF);
    func_00290610(&p, D_002414B0_00292B50, 0x100, 0x100, 0, 1, 0x80);
    D_00241484_00292B50 = (s32)p - (s32)D_0022C8B0;
}
/* localdecomp:end func_00292B50 */

/* localdecomp:start func_00292C40 */
__asm__(".extern D_002414BC, 4");
__asm__(".extern D_002414B8, 4");
extern s32 func_00290470();
extern void func_00292A10(void);
extern void func_00292B50(void);
extern s32 D_002414BC;
extern s32 D_002414B8;
extern s32 D_002414B0;
extern s32 D_001FC454[];
extern s32 D_00241474;
void func_00292C40(void) {
    s32 spv[4];
    spv[0] = 0x37C000;
    D_002414BC = func_00290470(spv, 0x40000);
    D_002414B0 = func_00290470(spv, 0x40000);
    D_002414B8 = D_001FC454[0];
    func_00292A10();
    func_00292B50();
    D_00241474 |= 2;
}
/* localdecomp:end func_00292C40 */
