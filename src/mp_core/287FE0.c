#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287FE0 */
typedef struct { u32 b0:11; u32 f11:1; u32 rest:20; } S_396538;
extern s32 D_001A43E0_00287FE0[];
extern s32 D_002403F8_00287FE0;
extern union { s32 i; S_396538 b; } D_002403FC_00287FE0;
void func_00287FE0(void) {
    s32 *p = D_001A43E0_00287FE0;
    if (p[0x15C/4] == 2 && p[0x164/4] < 0) {
        p[0x164/4] = 7;
        p[4] = 0;
p[0x168/4] = 0;
        D_002403F8_00287FE0 = 0xD;
        D_002403FC_00287FE0.b.f11 = 0;
    }
}
/* localdecomp:end func_00287FE0 */

/* localdecomp:start func_00288038 */
typedef struct { u8 p0[8]; s32 f8; s32 fC; u8 p10[8]; s16 h18; u8 p1A[6]; s32 f20; u8 p24[0x15C - 0x24]; s32 f15C; u8 p160[4]; s32 f164; u8 p168[4]; s32 f16C; } S_396590;
extern S_396590 D_001A43E0_00288038[];
extern s32 D_002403F8_00288038;
void func_00288038(void) {
    S_396590 *s = D_001A43E0_00288038;
    if (s->f15C != 2) return;
    if (s->f164 >= 0) return;
    if (s->f16C != 0) {
        D_002403F8_00288038 = 0xE;
        return;
    }
    if (s->f8 != 2) {
        D_002403F8_00288038 = 4;
        return;
    }
    if (s->h18 == -2) {
        if (s->fC + s->f20 < 0x258) {
            D_002403F8_00288038 = 0x15;
            return;
        }
        D_002403F8_00288038 = 0xE;
        return;
    }
    if (s->h18 >= -1) {
        D_002403F8_00288038 = 0x12;
    }
}
/* localdecomp:end func_00288038 */

/* localdecomp:start func_002880D0 */
typedef struct { u8 pad0[0x10]; s32 x10; u8 pad[0x15C-0x14]; s32 x15C; s32 x160; s32 x164; s32 x168; s32 x16C; } S_396628;
extern S_396628 D_001A43E0_002880D0[];
extern s32 D_002403FC_002880D0;
extern s32 D_002403F8_002880D0;
void func_002880D0(void) {
    S_396628 *p = D_001A43E0_002880D0;
    if (p->x15C == 2 && p->x164 < 0) {
        p->x164 = 7;
        p->x10 = 0;
        p->x168 = 0;
        D_002403FC_002880D0 &= ~0x800;
        D_002403F8_002880D0 = 0x20;
    }
}
/* localdecomp:end func_002880D0 */
