#include "common.h"

/* localdecomp:start func_L39_00544580 */
#include "vu0.h"

typedef struct S_00544580 S_00544580;
struct S_00544580 {
    u8 pad0[0x290];
    f32 f290;
    f32 f294;
    f32 f298;
    u8 pad1[0x384 - 0x29C];
    struct T_00544580 *f384;
};
struct T_00544580 {
    u8 pad0[0x2D8];
    s32 f2D8;
    s32 f2DC;
    u8 pad1[0x300 - 0x2E0];
    u8 f300;
};
typedef struct T_00544580 T_00544580;

typedef struct {
    u8 pad0[0x68];
    S_00544580 *f68;
} A_00544580;

extern s32 func_L39_00543AA8(void *);

s32 func_L39_00544580(A_00544580 *a) {
    S_00544580 *o = a->f68;
    s32 r;

    o->f290 -= o->f290 * 0.060000002f;
    if (fabs_asm(o->f290) < 0.001f) {
        o->f290 = 0;
    }
    o->f294 -= o->f294 * 0.060000002f;
    if (fabs_asm(o->f294) < 0.001f) {
        o->f294 = 0;
    }
    if (o->f384 != 0 && o->f384->f2DC != 0) {
        o->f298 -= o->f298 * 0.060000002f;
        if (fabs_asm(o->f298) < 0.001f) {
            o->f298 = 0;
        }
    } else {
        o->f298 -= 0.00392f;
        if (o->f384 != 0 && o->f384->f2DC == 0 && o->f384->f2D8 == 0) {
            o->f298 -= 0.00392f;
        }
    }
    r = func_L39_00543AA8(a);
    if (r != 0 && o->f298 == 0.0f) {
        o->f384->f300 = 0;
    } else {
        o->f384->f300 = 1;
    }
    return r;
}
/* localdecomp:end func_L39_00544580 */

/* localdecomp:start func_L39_005446C0 */
#include "vu0.h"

typedef int u128_005446C0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x100];
    f32 f100;
    f32 f104;
    u8 pad108[0x1A0 - 0x108];
    s32 f1A0;
} Pad_005446C0;
typedef struct {
    u8 pad0[0x110];
    f32 f110;
    f32 f114;
    u8 pad118[0x2D0 - 0x118];
    s32 f2D0;
    u8 pad2D4[0x320 - 0x2D4];
    s16 f320;
    u8 pad322[0x1A14 - 0x322];
    u8 f1A14;
    u8 pad1A15[0x2534 - 0x1A15];
    Pad_005446C0 *f2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 f2544;
} P_005446C0;
typedef struct {
    u8 pad0[0x270];
    u128_005446C0 q270;
    u8 pad280[0x2D8 - 0x280];
    P_005446C0 *f2D8;
    u8 pad2DC[0x2F8 - 0x2DC];
    s32 f2F8;
    u8 pad2FC[0x310 - 0x2FC];
    f32 f310;
} T_005446C0;
typedef struct {
    u8 pad0[0x290];
    vu0_v4 v290;
    f32 f2A0;
    f32 f2A4;
    f32 f2A8;
    u8 pad2AC[4];
    f32 f2B0;
    f32 f2B4;
    u8 pad2B8[0x350 - 0x2B8];
    f32 f350;
    u8 pad354[0x384 - 0x354];
    T_005446C0 *f384;
    u8 pad388[0x390 - 0x388];
    f32 f390;
    f32 f394;
    f32 f398;
    f32 f39C;
    u8 pad3A0[0x3BC - 0x3A0];
    s32 f3BC;
} O_005446C0;
typedef struct {
    u8 pad0[0x68];
    O_005446C0 *f68;
    u8 pad6C[0xC0 - 0x6C];
    u8 mC0[0x30];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} A_005446C0;
typedef struct {
    u8 pad[0xA4];
    u8 fA4[4];
} G_005446C0;

extern Pad_005446C0 *D_001D5A54_sda;
__asm__(".extern D_001D5A54_sda, 4");
extern s32 D_L39_0024BB90;
extern G_005446C0 D_001A5810_005446C0;
extern s32 D_001A58D0[][8];
extern s32 D_001A5930[][8];

s32 func_L39_005446C0(A_005446C0 *a) {
    extern void func_0038D5B0(void *, void *);
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038D328(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CED8(void *);
    extern f32 func_0038DAB8(f32, f32);
    extern s32 func_L39_00543AA8(void *);
    extern f32 func_L01_00448728(f32 *pos, f32 target, f32 *vel, f32 a, f32 b, f32 c, s32 mode);
    O_005446C0 *o = a->f68;
    Pad_005446C0 *pad = D_001D5A54_sda;
    T_005446C0 *g;
    T_005446C0 *g2;
    P_005446C0 *pl;
    P_005446C0 *p2;
    P_005446C0 *p3;
    vu0_v4 *vec;
    vu0_v4 m0[4];
    vu0_v4 lv40;
    vu0_v4 lv50;
    vu0_v4 lv60;
    vu0_v4 m70[4];
    vu0_v4 q80;
    vu0_v4 tmp;
    s32 res;
    s32 idx;
    s32 b;
    s32 btn;
    f32 f20;
    f32 f21;
    f32 f22;
    f32 f23;
    f32 f5;
    f32 t1;
    f32 t0;
    f32 sgn;
    f32 cur;
    f32 x;
    f32 x2;
    f32 p0;
    f32 p1;
    f32 pitch;
    f32 d;
    f32 hi = 20.0f;
    f32 lo = 15.0f;

    g = o->f384;
    if (g != 0) {
        pl = g->f2D8;
        if (pl != 0) {
            if (pl->f1A14 != 0) {
                D_L39_0024BB90 = 2;
                g->f2F8 |= 0x800;
            }
            pad = o->f384->f2D8->f2534;
        }
    }
    vec = &o->v290;
    if (o->f3BC != 0) {
        func_0038D5B0(m0, a->mC0);
        func_0038D028(&lv40, vec, m0);
    }

    t1 = o->f2A8 * 0.9f;
    f20 = o->v290.z;
    f20 *= 0.95f;
    o->f2A8 = t1;
    func_0038CE20(vec, vec, 0.98f);
    o->v290.z = f20;

    p2 = o->f384->f2D8;
    idx = p2->f2544;
    t0 = p2->f110;
    b = D_001A5810_005446C0.fA4[idx];
    if (o->f3BC != 0) {
        t0 = -t0;
    }
    f22 = t0;
    f23 = -1.0f;
    if (D_001A58D0[b][idx] != 0) {
        f23 = 1.0f;
    }
    sgn = 1.0f;
    if (D_001A5930[b][idx] != 0) {
        sgn = -1.0f;
    }
    p2->f2D0 = 0;
    if (b == 0) {
        sgn = 1.0f;
    }
    btn = pad->f1A0;
    p3 = o->f384->f2D8;
    f5 = -pad->f100 * sgn;
    f21 = p3->f114;
    f20 = 0.0f;
    if (btn & 4) {
        f20 = 1.0f;
    }
    if (btn & 1) {
        f20 -= 1.0f;
    }
    if (btn & 0x40) {
        f20 += 1.0f;
    }
    if (btn & 0x80) {
        f20 -= 1.0f;
    }
    if (1.0f < f20) {
        f20 = 1.0f;
    }
    if (f20 < -1.0f) {
        f20 = -1.0f;
    }
    if (o->f384 != 0 && p3 != 0 && p3->f320 > 0) {
        f5 = 0.0f;
        f20 = 0.0f;
        f21 = 0.0f;
        f22 = 0.0f;
    }

    d = (f20 + 1.0f) * 0.5f * 0.087266475f + 0.052359879f - o->f390;
    if (0.0034906587f < d) {
        d = 0.0034906587f;
    } else if (d < -0.0034906587f) {
        d = -0.0034906587f;
    }
    o->f390 = o->f390 + d;
    f22 *= 0.008f;
    f5 *= 0.0029321532f;
    f21 *= 0.014f;
    if (0.0f < f20) {
        f20 *= 0.014f;
    } else {
        f20 *= 0.014f;
    }
    x = func_0038DAB8(o->f2A8, f5);
    o->f2A8 = x;
    if (0.20943952f < x) {
        o->f2A8 = 0.20943952f;
    } else if (x < -0.20943952f) {
        o->f2A8 = -0.20943952f;
    }
    if (o->f3BC != 0) {
        a->fF8 = func_0038DAB8(a->fF8, o->f2A8);
    }
    lv60.x = f21;
    lv60.y = f22;
    lv60.z = f20;
    qzero(&q80);
    q80.z = a->fF8;
    func_0038D328(m70, &q80);
    f22 = 0.48000002f;
    func_0038D028(&lv60, &lv60, m70);
    {
        vu0_q qa, qb, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(o->v290));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(lv60));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(o->v290) : "j"(qr));
        *(vu0_q *)&tmp = qr;
    }
    f21 = func_0038CED8(vec);
    if (f22 < f21) {
        f20 = f22 / f21;
        o->v290.x *= f20;
        o->v290.y *= f20;
        f21 = f22;
    }
    o->f384->f310 = f21;
    x2 = o->v290.z;
    if (0.28000003f < x2) {
        o->v290.z = 0.28000003f;
    } else if (x2 < -0.28000003f) {
        o->v290.z = -0.28000003f;
    }
    o->f384->q270 = *(u128_005446C0 *)&o->v290;
    res = func_L39_00543AA8(a);

    if (o->f3BC != 0) {
        f5 = (o->f394 - o->f39C) * -0.8f;
    } else {
        f5 = (o->f39C - o->f394) * -0.8f;
    }
    func_L01_00448728(&o->f2B0, f5, &o->f2A0, 0.01008f, 0.28800002f, 0.024434611f, 0);
    if (0.3f < o->f2B0) {
        o->f2B0 = 0.3f;
    }
    if (o->f2B0 < -0.3f) {
        o->f2B0 = -0.3f;
    }
    if (o->f3BC != 0) {
        a->fF0 = o->f2B0;
    }

    pitch = pad->f104;
    g2 = o->f384;
    if (g2 != 0 && g2->f2D8 != 0 && g2->f2D8->f320 > 0) {
        pitch = 0.0f;
    }
    o->f350 = o->f350 + pitch * -0.012f * f23;
    if (hi * 0.017453292f < o->f350) {
        o->f350 = hi * 0.017453292f;
    }
    if (o->f350 < -lo * 0.017453292f) {
        o->f350 = -lo * 0.017453292f;
    }
    if (o->f3BC != 0) {
        a->fF4 = o->f350;
        if (o->f3BC != 0) {
            func_0038D028(&lv50, vec, m0);
        }
    }
    f5 = (lv50.x - lv40.x) * 45.0f;
    f21 = 0.008f;
    if (fabs_asm(f5) <= 0.001f) {
        f21 = 0.000800000038f;
    }
    func_L01_00448728(&o->f2B4, f5, &o->f2A4, f21 * 1.44f, 0.28800002f, 0.034906588f, 0);
    if (0.55f < o->f2B4) {
        o->f2B4 = 0.55f;
    }
    if (o->f2B4 < -0.5f) {
        o->f2B4 = -0.5f;
    }
    if (o->f3BC != 0) {
        a->fF4 = func_0038DAB8(a->fF4, o->f2B4);
    }
    return res;
}
/* localdecomp:end func_L39_005446C0 */

/* localdecomp:start func_L39_00544DF8 */
typedef int u128_00544DF8 __attribute__((mode(TI)));
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) V_00544DF8;

extern f32 func_0038DB00(f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C4C18(void *, f32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L39_005CF720(void *, void *, void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
__asm__(".extern D_L39_0024AEE0, 8");
extern V_00544DF8 D_L39_0024AEE0[][3] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AF10, 4");
extern f32 D_L39_0024AF10;
__asm__(".extern D_L39_0024AF14, 4");
extern f32 D_L39_0024AF14;
__asm__(".extern D_L39_0024AF18, 4");
extern f32 D_L39_0024AF18;
__asm__(".extern D_L39_0024AF1C, 4");
extern f32 D_L39_0024AF1C;
__asm__(".extern D_L39_0024AF20, 4");
extern f32 D_L39_0024AF20;

void func_L39_00544DF8(u8 *a0) {
    u8 *st = *(u8 **)(a0 + 0x68);
    f32 a;
    f32 b;
    f32 s;
    s32 i;
    s32 k;
    V_00544DF8 vec;
    V_00544DF8 v1;
    V_00544DF8 v2;
    V_00544DF8 v3;
    V_00544DF8 v4;

    a = func_0038DB00(*(f32 *)(a0 + 0xF4), *(f32 *)(st + 0x2C4));
    b = *(f32 *)(st + 0x2C8);
    *(u128_00544DF8 *)&vec = 0;
    s = *(f32 *)(*(u8 **)(st + 0x384) + 0x310) / 0.48000002f;
    if (s > 1.0f) {
        s = 1.0f;
    } else if (s < 0.5f) {
        s = 0.5f;
    }
    k = 0;
    for (i = 0; i < 2; i++) {
        func_003C2F58(a0, i == 0 ? 6 : 7, &v1);
        v1.v[3] = 0.0f;
        *(u128_00544DF8 *)&v2 = *(u128_00544DF8 *)&v1;
        *(u128_00544DF8 *)&v3 = *(u128_00544DF8 *)&v1;
        *(u128_00544DF8 *)&v4 = *(u128_00544DF8 *)&v1;
        func_003C4C18(&v2, D_L39_0024AF10);
        func_003C4C18(&v3, D_L39_0024AF10);
        func_003C4C18(&v4, D_L39_0024AF10);
        func_00382760(&vec, -(func_L39_005B4410(D_L39_0024AF14, D_L39_0024AF18) * 0.020000001f) * s, b, a);
        func_L39_005CF720(a0, &v2, &vec, &D_L39_0024AEE0[k][0], 1);
        func_0038CE20(&vec, &vec, func_L39_005B4410(D_L39_0024AF1C, D_L39_0024AF20));
        func_L39_005CF720(a0, &v3, &vec, &D_L39_0024AEE0[k][1], 1);
        func_0038CE20(&vec, &vec, func_L39_005B4410(D_L39_0024AF1C, D_L39_0024AF20));
        func_L39_005CF720(a0, &v4, &vec, &D_L39_0024AEE0[k][2], 1);
    }
}
/* localdecomp:end func_L39_00544DF8 */

/* localdecomp:start func_L39_00545028 */
typedef int u128_00545028 __attribute__((mode(TI)));
typedef struct { u8 pad[0x100]; f32 f100; } Q_00545028;
typedef struct {
    u8 pad0[0x110];
    f32 f110;
    f32 f114;
    u8 pad118[0x320 - 0x118];
    s16 f320;
    u8 pad322[0x2534 - 0x322];
    Q_00545028 *f2534;
    u8 pad2538[0x2544 - 0x2538];
    s32 f2544;
} P_00545028;
typedef struct { u8 pad0[0x2D8]; P_00545028 *f2D8; } T_00545028;
typedef struct {
    u8 pad0[0xA0];
    u8 mA0[0x40];
    u8 mE0[0x40];
    u8 m120[0x40];
    u8 m160[0x40];
    u128_00545028 m1A0[4];
    u128_00545028 m1E0[4];
    u8 pad220[0x2B4 - 0x220];
    f32 f2B4;
    u8 pad2B8[0x2C0 - 0x2B8];
    f32 f2C0;
    f32 f2C4;
    f32 f2C8;
    u8 pad2CC[0x350 - 0x2CC];
    f32 f350;
    u8 pad354[0x384 - 0x354];
    T_00545028 *f384;
    f32 f388;
    f32 f38C;
    f32 f390;
    f32 f394;
    f32 f398;
    f32 f39C;
    f32 f3A0;
    f32 f3A4;
    f32 f3A8;
    u8 pad3AC[0x3BC - 0x3AC];
    s32 f3BC;
} O_00545028;

typedef struct { u8 pad[0xA4]; u8 fA4[4]; } G_00545028;
extern G_00545028 D_001A5810;
extern s32 D_001A5930[][8];
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L39_00544DF8(u8 *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_0038D750(void *, s32, f32);
extern f32 func_L01_00448728(f32 *pos, f32 target, f32 *vel, f32 a, f32 b, f32 c, s32 mode);
extern void func_003C3FC0(void *, void *);

void func_L39_00545028(u8 *a) {
    O_00545028 *o = *(O_00545028 **)(a + 0x68);
    P_00545028 *p;
    Q_00545028 *q;
    P_00545028 *r;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    f32 f;
    f32 m;
    f32 d;
    f32 sgn;
    s32 b;
    f32 k;
    f32 t;
    f32 v;

    if (o->f384 != 0) {
        p = o->f384->f2D8;
        if (p != 0) {
            q = p->f2534;
        }
        if (o->f384->f2D8 == 0) {
            func_003C4138(&o->f390, 0.05235988f, 0.0034906587f);
        } else {
            f = p->f110;
            m = fabs_asm(f);
            if (o->f384 != 0 && p != 0 && p->f320 > 0) {
                f = 0.0f;
            }
            if (f > 0.0f) {
                y = m * -0.6f;
            } else if (f < 0.0f) {
                x = m * -0.6f;
            }
            z = f * 0.3f;

            f = o->f384->f2D8->f114;
            if (o->f384 != 0 && o->f384->f2D8 != 0 && o->f384->f2D8->f320 > 0) {
                f = 0.0f;
            }
            m = fabs_asm(f);
            if (f > 0.0f) {
                d = m * 0.5f;
                y += d;
                x += d;
            } else if (f < 0.0f) {
                d = m * -0.6f;
                y += d;
                x += d;
            }

            r = o->f384->f2D8;
            b = D_001A5810.fA4[r->f2544];
            sgn = 1.0f;
            if (D_001A5930[b][r->f2544] != 0) {
                sgn = -1.0f;
            }
            if (b == 0) {
                sgn = 1.0f;
            }
            f = q->f100 * sgn;
            if (o->f384 != 0 && o->f384->f2D8 != 0 && o->f384->f2D8->f320 > 0) {
                f = 0.0f;
            }
            m = fabs_asm(f);
            if (f > 0.0f) {
                y += m * -0.6f;
                x += m * 0.5f;
            } else if (f < 0.0f) {
                y += m * 0.5f;
                x += m * -0.6f;
            }
            if (y > 0.5f) {
                y = 0.5f;
            }
            if (y < -0.6f) {
                y = -0.6f;
            }
            if (x > 0.5f) {
                x = 0.5f;
            }
            if (x < -0.6f) {
                x = -0.6f;
            }
            z += f * 0.3f;
            if (z > 0.3f) {
                z = 0.3f;
            }
            if (z < -0.3f) {
                z = -0.3f;
            }
            if (o->f3BC == 0) {
                t = y;
                y = x;
                x = t;
            }
        }
        func_L39_00544DF8(a);
    }
    k = 0.03490659f;
    o->f388 = func_0038DB00(o->f388, o->f390);
    o->f38C = func_0038DAB8(o->f38C, o->f390);
    func_0038D750(o->mA0, 2, o->f388);
    func_0038D750(o->mE0, 2, o->f38C);
    func_003C4138(&o->f394, y, k);
    func_003C4138(&o->f39C, x, k);
    func_0038D750(o->m120, 1, o->f394);
    func_0038D750(o->m160, 1, o->f39C);
    v = func_0038DAB8(o->f350, o->f2B4);
    func_L01_00448728(&o->f2C4, -v, &o->f3A4, 0.028800001f, 0.21600002f, k, 0);
    func_L01_00448728(&o->f2C8, o->f3BC != 0 ? -z : z, &o->f3A8, 0.011520001f, 0.28800002f, k, 0);
    func_003C3FC0(o->m1A0, &o->f2C0);
    o->m1E0[0] = o->m1A0[0];
}
/* localdecomp:end func_L39_00545028 */
