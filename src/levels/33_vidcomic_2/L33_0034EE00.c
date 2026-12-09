#include "common.h"

/* localdecomp:start func_L33_0034EE00 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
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
} P_0034EE00;

typedef struct {
    u8 *m;
    s32 w4;
    s16 h8;
    u16 hA;
    u8 b0C;
    u8 pad0D;
    u16 hE;
    f32 f10;
    f32 f14;
    s32 w18;
    s32 w1C;
} Q_0034EE00;

extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L33_00344F88(void *, s32);
extern void func_L33_003453C8(void *, void *);
extern void func_L30_0034CB68(void *, void *, s32, s32, void *, s32, f32, f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 D_L33_001DD688;
__asm__(".extern D_L33_001DD688, 4");
extern f32 D_L33_001DD690;
__asm__(".extern D_L33_001DD690, 4");
extern f32 D_L33_001DD68C;
__asm__(".extern D_L33_001DD68C, 4");
extern f32 D_L33_001DD6AC;
__asm__(".extern D_L33_001DD6AC, 4");
extern f32 D_L33_001DD6BC_0034EE00;
__asm__(".extern D_L33_001DD6BC_0034EE00, 4");
extern f32 D_L33_001DD6B8;
__asm__(".extern D_L33_001DD6B8, 4");
extern f32 D_L33_001DD6A4;
__asm__(".extern D_L33_001DD6A4, 4");
extern f32 D_L33_001DD6C0_0034EE00;
__asm__(".extern D_L33_001DD6C0_0034EE00, 4");
extern f32 D_L33_001DD580;
__asm__(".extern D_L33_001DD580, 4");
extern f32 D_L33_001DD584;
__asm__(".extern D_L33_001DD584, 4");
extern s32 D_L33_001DD660_0034EE00[2];
__asm__(".extern D_L33_001DD660_0034EE00, 8");
extern s32 D_L33_001DD670_0034EE00[2];
__asm__(".extern D_L33_001DD670_0034EE00, 8");
extern s32 D_L33_001DD640_0034EE00[2];
__asm__(".extern D_L33_001DD640_0034EE00, 8");
extern s32 D_L33_001DD650_0034EE00[2];
__asm__(".extern D_L33_001DD650_0034EE00, 8");
extern f32 D_L33_001DD598;
__asm__(".extern D_L33_001DD598, 4");
extern f32 D_L33_001DD5E0_0034EE00;
__asm__(".extern D_L33_001DD5E0_0034EE00, 4");
extern f32 D_L33_001DD5E4_0034EE00;
__asm__(".extern D_L33_001DD5E4_0034EE00, 16");
extern f32 D_L33_001DD5E8_0034EE00;
__asm__(".extern D_L33_001DD5E8_0034EE00, 16");
extern s32 D_L33_001DD634;
__asm__(".extern D_L33_001DD634, 4");
extern f32 D_L33_001DD70C;
__asm__(".extern D_L33_001DD70C, 4");
extern f32 D_L33_001DD694;
__asm__(".extern D_L33_001DD694, 4");
typedef struct {
    u8 pad0[0x18];
    s32 w18;
    u8 pad1C[8];
    f32 f24;
} G_0034EE00;

extern G_0034EE00 D_L33_001E9600;

void func_L33_0034EE00(u8 *a0, u8 *a1) {
    P_0034EE00 *p = (P_0034EE00 *)a0;
    Q_0034EE00 *q = (Q_0034EE00 *)a1;
    vu0_v4 tmp;
    vu0_v4 v;
    vu0_v4 w;
    u8 *m;
    u8 *pv;
    s32 on;
    f32 lo;
    f32 hi2;
    f32 c;

    if (q == 0) return;
    m = q->m;
    pv = *(u8 **)(m + 0x68);
    on = q->w4;
    if (m == 0) return;
    if (on == 0) return;

    lo = (f32)(q->hE & 0xFF);
    hi2 = D_L33_001DD688 * (f32)q->h8 * (f32)(q->hE >> 8) * 0.00390625f;
    c = func_003C4088(D_L33_001DD690, D_L33_001DD68C, (f32)q->b0C * 0.00390625f);

    if (q->hA & 1) {
        f32 ang1;
        f32 spd;
        f32 ang2;

        ang1 = func_0038DAB8(*(f32 *)(pv + 0xA0), func_003824E0(-D_L33_001DD6AC, D_L33_001DD6AC));
        spd = func_003824E0(D_L33_001DD6BC_0034EE00, D_L33_001DD6B8);
        ang2 = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        func_003C2F58(m, 1, &p->pos);
        v.x = func_0038D098(ang2) * D_L33_001DD6A4;
        v.z = func_0038D0B0(ang2) * D_L33_001DD6A4;
        v.y = 0.0f;
        vec_add_ab(&p->pos, &p->pos, &v);
        p->pos.y += D_L33_001DD6C0_0034EE00;
        q->f10 = spd * func_0038D098(ang1);
        if (fabs_asm(func_0038DB00(D_L33_001DD580, *(f32 *)(m + 0xF8))) < fabs_asm(func_0038DB00(D_L33_001DD584, *(f32 *)(m + 0xF8)))) {
            q->f10 = -q->f10;
        }
        q->f14 = spd * func_0038D0B0(ang1);
        q->w18 = func_L30_0034DBA0(D_L33_001DD670_0034EE00[*(s32 *)(pv + 0xA4)], D_L33_001DD660_0034EE00[*(s32 *)(pv + 0xA4)]);
        *(s32 *)((u8 *)q + 0x1C) = func_L30_0034DBA0(D_L33_001DD650_0034EE00[*(s32 *)(pv + 0xA4)], D_L33_001DD640_0034EE00[*(s32 *)(pv + 0xA4)]);
        p->hA = q->h8 = q->h8 + (s32)(D_L33_001DD598 / spd);
    }

    *(u128_t *)&tmp = *(u128_t *)&p->pos;
    tmp.x += q->f10;
    tmp.z += q->f14;
    if (func_003D3CB0(&p->pos, &tmp, 1, m, 0) != 0 && D_L33_001E9600.w18 != 0) {
        f32 z = tmp.z;
        f32 t = q->f10 * 0.74f;

        tmp.x = p->pos.x + t;
        tmp.z = (p->pos.y <= D_L33_001E9600.f24) ? z - t : z + t;
        func_L33_00344F88(&v, q->w1C);
        v.x += D_L33_001DD5E0_0034EE00;
        v.y += D_L33_001DD5E4_0034EE00;
        v.z += D_L33_001DD5E8_0034EE00;
        func_L33_003453C8(&q->w1C, &v);
        vec_sub_ab(&w, &tmp, &p->pos);
        if (D_L33_001DD634 < ((u8 *)p)[7]) {
            func_L30_0034CB68(q->m, &w, 1, -1, &p->pos, 0, (f32)pv[0x24], D_L33_001DD70C);
        }
    }
    *(u128_t *)&p->pos = *(u128_t *)&tmp;
    p->fC = func_003C4088(D_L33_001DD694, c, func_L03_0034B148(p->hA, q->h8, 0.0f));
    p->w4 = func_0038DBD8(q->w18, q->w1C, func_L03_0034B148(p->hA, q->h8, 0.0f));
    p->b8 = (s32)func_003C4088(lo, lo + hi2, func_L03_0034B148(p->hA, q->h8, 0.0f)) % 256;
}
/* localdecomp:end func_L33_0034EE00 */

/* localdecomp:start func_L33_0034F250 */
/* Caller aliases distinguish NTSC-U objects from other callers' same-name data. */
#include "vu0.h"
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    s16 hA;
    f32 fC;
    vu0_v4 pos;
} P_0034F250;

typedef struct {
    u8 *m;
    s32 w4;
    s16 h8;
    u16 hA;
    u8 padC[2];
    u16 hE;
    u8 pad10[8];
    f32 f18;
    f32 f1C;
} Q_0034F250;

extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L33_00344F88(void *, s32);
extern void func_L33_003453C8(void *, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 D_L33_001DD704;
__asm__(".extern D_L33_001DD704, 4");
extern f32 D_L33_001DD700;
__asm__(".extern D_L33_001DD700, 4");
extern f32 D_L33_001DD6F8;
__asm__(".extern D_L33_001DD6F8, 4");
extern s32 D_L33_001DD6C4_0034F250;
__asm__(".extern D_L33_001DD6C4_0034F250, 4");
extern s32 D_L33_001DD6C8;
__asm__(".extern D_L33_001DD6C8, 4");
extern s32 D_L33_001DD760;
__asm__(".extern D_L33_001DD760, 4");
extern f32 D_L33_001DD6E8_0034F250;
__asm__(".extern D_L33_001DD6E8_0034F250, 4");
extern f32 D_L33_001DD6EC;
__asm__(".extern D_L33_001DD6EC, 4");
extern f32 D_L33_001DD6D4;
__asm__(".extern D_L33_001DD6D4, 4");
extern f32 D_L33_001DD708;
__asm__(".extern D_L33_001DD708, 4");
extern f32 D_L33_001DD6D0;
__asm__(".extern D_L33_001DD6D0, 4");
extern f32 D_L33_001DD6CC;
__asm__(".extern D_L33_001DD6CC, 4");
extern f32 D_L33_001DD6E4;
__asm__(".extern D_L33_001DD6E4, 4");

void func_L33_0034F250(u8 *p_, u8 *q_) {
    P_0034F250 *p = (P_0034F250 *)p_;
    Q_0034F250 *q = (Q_0034F250 *)q_;
    vu0_v4 v;
    vu0_v4 a;
    u8 *m;
    u8 *pv;
    s32 n;
    s32 on;
    s32 n2;

    if (q == 0) return;
    m = q->m;
    pv = *(u8 **)(m + 0x68);
    on = q->w4;
    if (m == 0) return;
    if (on == 0) return;

    if (q->hA & 1) {
        f32 ang1;
        f32 ang2;
        f32 s;

        ang1 = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        s = func_003824E0(D_L33_001DD704, D_L33_001DD700);
        ang2 = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        func_003C2F58(m, 1, &p->pos);
        a.x = func_0038D098(ang2) * D_L33_001DD6F8;
        a.z = func_0038D0B0(ang2) * D_L33_001DD6F8;
        a.y = 0.0f;
        vec_add_ab(&p->pos, &p->pos, &a);
        q->f18 = s * func_0038D098(ang1);
        q->f1C = s * func_0038D0B0(ang1);
        p->w4 = func_L30_0034DBA0(D_L33_001DD6C4_0034F250, D_L33_001DD6C8);
        p->fC = func_003C4088(D_L33_001DD6E8_0034F250, D_L33_001DD6EC, (f32)*(s32 *)(pv + 0xA8) / (f32)D_L33_001DD760);
    }

    p->pos.x += q->f18;
    q->f1C += D_L33_001DD6D4;
    p->pos.z += q->f1C;
    n = p->hA;
    p->fC *= 1.0f - D_L33_001DD708 * (1.0f - (f32)n / (f32)(n + 1));
    func_L33_00344F88(&v, p->w4);
    n2 = p->hA;
    v.x *= D_L33_001DD6D0;
    v.y *= D_L33_001DD6CC;
    v.w *= (f32)n2 / (f32)(n2 + 1);
    func_L33_003453C8(&p->w4, &v);
    {
        f32 lo = (f32)(q->hE & 0xFF);
        f32 hi = (f32)(q->hE >> 8);
        f32 hi2 = D_L33_001DD6E4 * (f32)q->h8 * hi * 0.00390625f;
        p->b8 = (s32)func_003C4088(lo, lo + hi2, func_L03_0034B148(p->hA, q->h8, 0.0f)) % 256;
    }
}
/* localdecomp:end func_L33_0034F250 */
