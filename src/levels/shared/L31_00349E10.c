#include "common.h"

/* localdecomp:start func_L31_00349E10 */
#include "vu0.h"
#include "vu0.h"
typedef struct {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[4];
    f32 f18;
    u8 pad1C[0x38];
    f32 f54;
} V_00349E10;
typedef struct {
    u8 pad0[0x10];
    f32 x10;
    f32 y14;
    f32 z18;
    u8 pad1C[0x4C];
    V_00349E10 *w68;
} O_00349E10;
typedef struct {
    O_00349E10 *owner;
    s32 w4;
    s16 h8;
    u16 hA;
    u8 padC[2];
    u16 hE;
    f32 f10;
    f32 f14;
} P_00349E10;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    f32 v10[4];
} M_00349E10;
__asm__(".extern D_L31_001DD0F8, 4");
__asm__(".extern D_L31_001DD0FC, 4");
__asm__(".extern D_L31_001DD100, 4");
__asm__(".extern D_L31_001DD104, 4");
__asm__(".extern D_L31_001DD108, 4");
__asm__(".extern D_L31_001DD10C, 4");
__asm__(".extern D_L31_001DD110, 4");
__asm__(".extern D_L31_001DD114, 4");
extern f32 D_L31_001DD0F8;
extern f32 D_L31_001DD0FC;
extern f32 D_L31_001DD100;
extern f32 D_L31_001DD104;
extern f32 D_L31_001DD108;
extern f32 D_L31_001DD10C;
extern s32 D_L31_001DD110;
extern s32 D_L31_001DD114;
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern void func_L31_00349D18(void *, f32 *, f32 *, f32);

void func_L31_00349E10(M_00349E10 *m, P_00349E10 *p) {
    O_00349E10 *o;
    V_00349E10 *ov;
    f32 v[4] __attribute__((aligned(16)));
    f32 w1[4] __attribute__((aligned(16)));
    f32 w2[4] __attribute__((aligned(16)));
    f32 zero;
    f32 one;
    f32 ang;
    f32 rad;
    f32 t;
    f32 dx;
    f32 dz;
    f32 lo;
    f32 hi;
    s32 n;

    if (p == 0) {
        return;
    }
    o = p->owner;
    n = p->w4;
    ov = o->w68;
    if (o == 0) {
        return;
    }
    if (n == 0) {
        return;
    }
    if (p->hA & 1) {
        zero = 0.0f;
        one = 1.0f;
        ang = func_0038DB48(func_003824E0(zero, 6.2831855f));
        rad = D_L31_001DD0F8 * func_003824E0(zero, one);
        *(vu0_q *)m->v10 = *(vu0_q *)&o->x10;
        v[0] = func_0038D098(ang) * rad;
        v[2] = func_0038D0B0(ang) * rad;
        v[1] = zero;
        vec_add_ab(m->v10, m->v10, v);
        func_L31_00349D18(o, w1, w2, ov->f54);
        dx = o->x10 - w1[0];
        p->f10 = dx * D_L31_001DD104;
        dz = o->z18 - w1[2];
        p->f14 = dz * D_L31_001DD104;
        t = D_L31_001DD108 * rad;
        t = t / D_L31_001DD0F8;
        one = one - t;
        p->h8 = (s32)((f32)p->h8 * one);
        m->hA = (s32)((f32)m->hA * one);
        rad = rad / D_L31_001DD0F8;
        m->w4 = func_0038DBD8(D_L31_001DD110, D_L31_001DD114, sqrt_asm(rad));
    }
    m->v10[0] += p->f10;
    m->v10[2] += p->f14;
    m->w4 = (m->w4 & 0xFFFFFF) | ((s32)((f32)m->hA * 128.0f / (f32)p->h8) << 24);
    lo = (f32)(p->hE & 0xFF);
    hi = lo + D_L31_001DD10C * (f32)p->h8 * (f32)(p->hE >> 8) * 0.00390625f;
    m->b8 = (s32)func_003C4088(lo, hi, func_L03_0034B148(m->hA, p->h8, 0.0f)) % 256;
    m->fC = func_003C4088(D_L31_001DD100, D_L31_001DD0FC, (f32)m->hA / (f32)p->h8);
}
/* localdecomp:end func_L31_00349E10 */
