#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00288778 */
typedef struct { u32 b0:5; u32 f5:1; u32 b6:7; u32 f13:1; u32 rest:18; } S_396D70;
extern s32 D_001A43E8[];
extern s32 D_002403F8_00288778;
extern union { s32 i; S_396D70 b; } D_002403FC_00288778;
void func_00288778(void) {
    if (D_001A43E8[0] != 2) { D_002403F8_00288778 = 4; return; }
    if (D_002403FC_00288778.i & 0x2020) {
        D_002403F8_00288778 = 7;
        D_002403FC_00288778.b.f5 = 0;
        D_002403FC_00288778.b.f13 = 0;
    }
}
/* localdecomp:end func_00288778 */

/* localdecomp:start func_002887D0 */
typedef struct { char pad0[8]; s32 x8; } S_396DC8;
extern S_396DC8 D_001A43E0_002887D0;
extern s32 D_002403F8_002887D0;
extern s32 D_002403FC_002887D0;
void func_002887D0(void) {
    s32 v;
    if (D_001A43E0_002887D0.x8 != 2) { D_002403F8_002887D0 = 4; return; }
    if (D_002403FC_002887D0 & 0x2020) {
        D_002403F8_002887D0 = 0xE;
        D_002403FC_002887D0 &= ~0x20;
        D_002403FC_002887D0 &= ~0x2000;
    }
}
/* localdecomp:end func_002887D0 */

/* localdecomp:start func_00288828 */
extern s32 D_001A43E8[];
extern u32 D_002403FC_00288828;
extern s32 D_002403F8_00288828;
extern void func_00288AC8(void);
void func_00288828(void) {
    s32 v;
    if (D_001A43E8[0] != 2) {
        v = 4;
    } else {
        u32 f = D_002403FC_00288828;
        if (f & 0x20) {
            func_00288AC8();
            v = 0x12;
        } else if (f & 0x2000) {
            v = 0x1D;
        } else {
            return;
        }
    }
    D_002403F8_00288828 = v;
}
/* localdecomp:end func_00288828 */

/* localdecomp:start func_00288888 */
typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x148 - 0x14]; s32 f148; } S_396E80;
typedef struct { u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1, b7:1, b8:1, b9:1, b10:1, b11:1, b12:1, b13:1, b14:1, rest:17; } F_4CEC_396E80;
extern S_396E80 D_001A43E0_00288888[];
__asm__(".extern D_0024236C_00288888, 4");
__asm__(".extern D_00242370_00288888, 4");
__asm__(".extern D_00242364, 4");
__asm__(".extern D_00242368_00288888, 4");
__asm__(".extern D_00242374_00288888, 4");
__asm__(".extern D_002444F0, 1");
extern s32 D_0024236C_00288888;
extern s32 D_00242370_00288888;
extern s32 D_00242364;
extern s32 D_00242368_00288888;
extern s32 D_00242374_00288888;
extern s8 D_002444F0;
extern F_4CEC_396E80 D_002403FC_00288888;
extern s8 D_002444F8;
extern s32 func_00288A60_00288888();
extern void func_00288AC8(void);
s32 func_00288888(s32 a, s32 b) {
    s32 r = func_00288A60_00288888(a);
    if (r) {
        S_396E80 *p = D_001A43E0_00288888;
        D_002403FC_00288888.b4 = 1;
        D_002403FC_00288888.b2 = 0;
        D_002403FC_00288888.b1 = 0;
        D_002403FC_00288888.b6 = 0;
        D_00242374_00288888 = b;
        p->f148 = 0;
        p->f10 = 0;
        D_00242364 = 0;
        D_00242368_00288888 = 0;
        D_0024236C_00288888 = 0;
        D_00242370_00288888 = 0;
        D_002444F8 = 0;
        D_002444F0 = 0;
        func_00288AC8();
    }
    return r;
}
/* localdecomp:end func_00288888 */

/* localdecomp:start func_00288920 */
__asm__(".extern D_00242364, 4");
__asm__(".extern D_002444F0, 1");
__asm__(".extern D_00242364, 4");
__asm__(".extern D_00242368_00288920, 4");
__asm__(".extern D_00242378_00288920, 4");
__asm__(".extern D_0024236C_00288920, 4");
__asm__(".extern D_00242370_00288920, 4");
__asm__(".extern D_00242374_00288920, 4");
__asm__(".extern D_002444F0, 1");
typedef struct { u8 pad[0x10]; s32 x10; u8 padA[0x134]; s32 x148; } S_a;
extern void func_00288AC8(void);
extern s32 D_00242364;
extern s32 D_00242368_00288920;
extern s32 D_00242378_00288920;
extern s32 D_0024236C_00288920;
extern s32 D_00242370_00288920;
extern s32 D_00242374_00288920;
extern s8 D_002444F0;
extern s32 D_002403FC_00288920;
extern s8 D_002444F8;
extern S_a D_001A43E0_00288920[];
void func_00288920(s32 arg0, s32 arg1, s32 arg2) {
    S_a *p = D_001A43E0_00288920;
    s32 x;
    D_00242364 = arg0;
    D_00242368_00288920 = arg2;
    D_00242378_00288920 = arg1;
    p->x148 = 0;
    D_0024236C_00288920 = 0;
    D_00242370_00288920 = 0;
    D_00242374_00288920 = 0;
    D_002444F8 = 0;
    D_002444F0 = 0;
    func_00288AC8();
    p->x10 = 0;
    D_002403FC_00288920 &= ~4; D_002403FC_00288920 |= 2; D_002403FC_00288920 &= ~0x40; D_002403FC_00288920 &= ~0x10; D_002403FC_00288920 &= ~0x4000;
}
/* localdecomp:end func_00288920 */
