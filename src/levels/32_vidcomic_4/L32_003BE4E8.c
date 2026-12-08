#include "common.h"

typedef struct S_003BED60 {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} S_003BED60;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    S_003BED60 *f68;
} S_003BED60_arg;

/* declared by functions of L32_003BE008.c, which this file was cut from */
void func_L32_003BE830();
void func_L32_003BE4E8();

/* localdecomp:start func_L32_003BE4E8 */
extern s32 D_L32_001DF1DC;
__asm__(".extern D_L32_001DF1DC, 4");
void func_003D9508(void *, s32, s32, s32, f32, f32, f32);

void func_L32_003BE4E8(u8 *a0) {
    u8 *p;
    f32 f20;

    p = *(u8 **)(a0 + 0x68);
    if (a0[0x20] == 1) {
        f20 = 1.0f - (f32)*(s32 *)(p + 0x4) / (f32)*(s32 *)(p + 0x8);
    } else {
        f20 = 1.0f;
    }
    func_003D9508(a0 + 0x10, 0x43, D_L32_001DF1DC, 1, f20 * 2.25f, -0.1f, *(f32 *)(p + 0x10));
    func_003D9508(a0 + 0x10, 0x31, 0x7FFFFFFF, 1, f20, 0.0f, -*(f32 *)(p + 0xC));
    func_003D9508(a0 + 0x10, 0x4B, 0x7FFFFFFF, 3, f20 + f20, 0.025f, -*(f32 *)(p + 0x10));
}
/* localdecomp:end func_L32_003BE4E8 */

/* localdecomp:start func_L32_003BE5E0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
} P_003BE5E0;
typedef struct {
    u8 *moby;
    void *v4;
    s16 h8;
    u16 hA;
    u16 hC;
    u16 hE;
    f32 f10;
    f32 f14;
} Q_003BE5E0;
extern f32 D_L32_001DF1A8; __asm__(".extern D_L32_001DF1A8, 4");
extern f32 D_L32_001DF1A4; __asm__(".extern D_L32_001DF1A4, 4");
extern f32 D_L32_001DF1AC; __asm__(".extern D_L32_001DF1AC, 4");
extern f32 D_L32_001DF1C4; __asm__(".extern D_L32_001DF1C4, 4");
extern f32 D_L32_001DF18C; __asm__(".extern D_L32_001DF18C, 4");
extern f32 D_L32_001DF188; __asm__(".extern D_L32_001DF188, 4");
extern s32 D_L32_001DF178; __asm__(".extern D_L32_001DF178, 4");
extern s32 D_L32_001DF17C; __asm__(".extern D_L32_001DF17C, 4");
extern f32 D_L32_001DF1A0; __asm__(".extern D_L32_001DF1A0, 4");
extern f32 D_L32_001DF19C; __asm__(".extern D_L32_001DF19C, 4");
extern f32 D_L32_001DF1B0; __asm__(".extern D_L32_001DF1B0, 4");
extern f32 D_L32_001DF198; __asm__(".extern D_L32_001DF198, 4");
extern f32 func_003824E0(f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);

void func_L32_003BE5E0(P_003BE5E0 *a0, Q_003BE5E0 *a1) {
    u8 *p;
    void *q;
    f32 f21, f20, d, t, t2, f4, alpha;
    u16 v;
    if (a1 == 0) return;
    p = a1->moby;
    q = a1->v4;
    if (p == 0 || q == 0) return;
    if (a1->hA & 1) {
        *(u128_t *)&a0->pos = *(u128_t *)(p + 0x10);
        a1->f10 = func_003824E0(D_L32_001DF1A8, D_L32_001DF1A4);
        a1->f14 = func_003824E0(-D_L32_001DF1AC, D_L32_001DF1AC);
        a0->pos.x += func_003824E0(-D_L32_001DF1C4, D_L32_001DF1C4);
        a0->fC = func_003824E0(D_L32_001DF18C, D_L32_001DF188);
        a0->w4 = func_0038DBD8(D_L32_001DF178, D_L32_001DF17C, func_003824E0(0.0f, 1.0f));
    }
    f4 = func_L03_0034B440((f32)a0->hA, (f32)a1->h8, 1.0f, 1, 0, 0);
    if (*(f32 *)(p + 0x18) < a0->pos.z || a1->f10 > 0.0f) {
        a1->f10 -= D_L32_001DF1A0;
        a0->pos.z += a1->f10;
    }
    t = a1->f14;
    if (t < 0.0f) {
        d = D_L32_001DF19C;
        t2 = t + d;
    } else {
        d = -D_L32_001DF19C;
        t2 = t + d;
    }
    alpha = D_L32_001DF1B0 * (1.0f - f4);
    a1->f14 = t2;
    a0->w4 = (a0->w4 & 0xFFFFFF) | ((s32)alpha << 24);
    a0->pos.x += t2;
    v = a1->hE;
    f21 = D_L32_001DF198 * (f32)a1->h8 * (f32)(v >> 8) * 0.00390625f;
    f20 = (f32)(v & 0xFF);
    a0->b8 = (s32)func_003C4088(f20, f20 + (f20 + f21), func_L03_0034B148(a0->hA, a1->h8, 0.0f)) % 256;
}
/* localdecomp:end func_L32_003BE5E0 */

/* localdecomp:start func_L32_003BE830 */
extern s32 D_L32_001DF1BC; __asm__(".extern D_L32_001DF1BC, 4");
extern s32 D_L32_001DF180; __asm__(".extern D_L32_001DF180, 4");
extern s32 D_L32_001DF184; __asm__(".extern D_L32_001DF184, 4");
extern f32 D_L32_001DF190; __asm__(".extern D_L32_001DF190, 4");
extern s32 D_L32_001DF194; __asm__(".extern D_L32_001DF194, 4");
typedef struct { s16 a, b; f32 c; s32 d, e, f; void *g; } S_003BE830;
extern S_003BE830 D_L32_001E2590 __attribute__((section(".sdata")));
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_L03_0034B218(void *, s32, s32, f32, s32, void *);
extern void func_L32_003BE5E0();

void func_L32_003BE830(void *a)
{
    S_003BED60 *p = ((S_003BED60_arg *)a)->f68;

    p->f0C = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
    p->f10 = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
    p->f3C = -1;
    if (D_L32_001DF1BC == 0) {
        D_L32_001DF1BC = 1;
        func_L03_0034B218(&D_L32_001E2590, D_L32_001DF180, D_L32_001DF184, D_L32_001DF190,
                          D_L32_001DF194, func_L32_003BE5E0);
    }
}
/* localdecomp:end func_L32_003BE830 */
