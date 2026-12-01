/* NTSC-U counterpart of func_L01_00336D90 (src/levels/shared/L01_003355B8.c). */
#include "common.h"
extern void func_003BD360(u8 *a0);
extern void func_003BD360(u8 *);
extern void func_L01_00441FB8(u8 *, s32, s32);


/* localdecomp:start func_L01_00336750 */
#include "vu0.h"
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00336D90;
typedef struct {
    u8 p0[0x80];
    f32 f80, f84, f88;
    u8 p8C[0xC];
    f32 f98;
    u8 p9C[0x2528];
    s32 w25C4;
    u8 p25C8[4];
    s32 w25CC;
    u8 p25D0[0x14];
    u8 b25E4;
    u8 p25E5[0x2A7];
    s16 h288C;
} G_00336D90;
typedef struct {
    s32 w0, w4, w8;
    u8 *child;
} Vars_00336D90;
extern G_00336D90 D_001A4BE0;
extern f32 D_001A4C60[];
extern s32 D_001D545C_sda;
extern u8 *D_001D52FC;
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6694;
extern s32 D_L01_001DFBC0_00336750;
extern u16 D_001A8658[];
extern u16 D_001A89B8[];
extern u16 D_001A89A0[];
extern u16 D_001A89AC[];
extern u8 D_00142CB0[];
extern u8 D_00142CB6[];
extern u8 D_00142CB3[];
extern s32 D_L01_002E5F70[];
extern u8 D_L01_00244E98[];
extern s32 D_L01_002D1630[];
extern f32 D_L01_001DCFC8;
__asm__(".extern D_L01_001DCFC8, 4");
extern f32 D_L01_001DCFC0;
__asm__(".extern D_L01_001DCFC0, 4");
extern f32 D_L01_001DCFC4;
__asm__(".extern D_L01_001DCFC4, 4");
extern s32 D_L01_001D6690;
__asm__(".extern D_L01_001D6690, 4");
void func_L01_00336750(u8 *m)
{
    extern s32 func_003894A0(f32, u32, u32);
    extern s32 func_L01_0044EA58(s32, s32, s32, s32);
    extern s32 func_L01_00417EA0(void);
    extern void func_003BD360(u8 *);
    extern u8 *func_003BCFB0(s32, u8 *);
    extern void func_00388830(void *, void *, f32);
    extern void func_L01_00437350(void *, s32, void *);
    extern void func_003C26C8(void *);
    extern f32 func_00388800(void *, void *);
    extern void func_L01_004B73B8(void);
    extern void func_L01_004BD380(s32, s32);
    extern void func_L01_00417F60(s32, s32);
    extern void func_L01_004026A0(void (*)(u8 *), u8 *);
    extern void func_L01_00335F80(u8 *);
    extern void func_00389018(void *, s32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_00389468(f32, f32);
    extern void func_L01_00441FB8(u8 *, s32, s32);
    extern s32 func_L01_0044F2E8(s32, s32, s32, s32, s32, s32, s32);
    extern s32 func_L01_0050FF18(void);
    extern s32 func_0039BEC0_00336750(s32, s32, u8 *, s32, s32);
    u8 *p = *(u8 **)(m + 0x68);
    u8 *child;
    Vars_00336D90 *vars;
    V4_00336D90 tmp;
    f32 f, f1v, f2v, f4v, dist, dz, ang, ft, fx, fa;
    u8 *q;
    G_00336D90 *gp;
    s32 r, i, a, b, c, x, y, y2, code, d673;
    u32 col;

    D_L01_001DCFC8 += 0.05f;
    ft = 0.5f;
    if (3.14f < D_L01_001DCFC8) D_L01_001DCFC8 = -3.14f;
    r = func_003894A0(ft, 0x802299DE, 0);
    col = 0x802299DE;
    if (*(s32 *)(p + 0x94) == 2) {
        r = 0x101;
        col = 0x8080;
    }
    *(s32 *)(m + 0x78) = func_L01_0044EA58(((D_L01_001DFBC0_00336750 & 0x3F)), 0x3f, r, col);
    if (*(u8 **)(p + 0xC) != 0) {
        *(u32 *)(*(u8 **)(p + 0xC) + 0x78) = col | 0x80000000;
    }
    switch (m[0x20]) {
    case 0:
        if (*(s32 *)(p + 0x98) != 0 && func_L01_00417EA0() == 0) {
            func_003BD360(m);
            return;
        }
        m[0x20] = 1;
        vars = (Vars_00336D90 *)p;
        *(s32 *)(p + 0) = 0;
        *(s32 *)(p + 4) = 0;
        vars->child = func_003BCFB0(0x477, (u8 *)0x80);
        d673 = D_L01_001D673C;
        *(u16 *)(vars->child + 0x34) |= 0x12;
        *(u16 *)((*(u8 **)(p + 0xC)) + 0x32) = 0x40;
        *(f32 *)((*(u8 **)(p + 0xC)) + 0x10) = *(f32 *)(m + 0x10);
        *(f32 *)((*(u8 **)(p + 0xC)) + 0x14) = *(f32 *)(m + 0x14);
        *(f32 *)((*(u8 **)(p + 0xC)) + 0x18) = *(f32 *)(m + 0x18) + 1.95f;
        *(u16 *)(m + 0x34) |= 0x10;
        if (d673 != 0) {
            tmp = *(V4_00336D90 *)(m + 0xE0);
            func_00388830(&tmp, &tmp, 1.95f);
            /* Add the scaled offset to the parent's position on VU0. */
            __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(tmp) : "m"(*(V4_00336D90 *)(m + 0x10)), "m"(tmp) : "vf1", "vf2");
            *(V4_00336D90 *)((*(u8 **)(p + 0xC)) + 0x10) = tmp;
            *(V4_00336D90 *)((*(u8 **)(p + 0xC)) + 0xF0) = *(V4_00336D90 *)(m + 0xF0);
        }
        if (*(s32 *)(p + 0x94) == 3) {
            *(f32 *)((*(u8 **)(p + 0xC)) + 0x18) -= 30.0f;
            *(u16 *)(m + 0x34) |= 0x80;
        }
        (*(u8 **)(p + 0xC))[0x63] = 0x20;
        *(f32 *)(p + 0x90) = 0.3f;
        for (i = 0; i < 2; i++) {
            func_L01_00437350(*(u8 **)(p + 0xC), i, p + 0x10 + i * 0x40);
        }
        func_003C26C8(*(u8 **)(p + 0xC));
        return;
    case 1:
        f1v = *(f32 *)(p + 0x90);
        if (0.0f < f1v) *(f32 *)(p + 0x90) = f1v - 0.1f;
        *(s32 *)((*(u8 **)(p + 0xC)) + 0x98) = 0;
        if (*(f32 *)(p + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) |= 1;
        }
        if ((D_L01_001DFBC0_00336750 & 7) == 0) {
            if (func_00388800(m + 0x10, D_001A4C60) <= 16.0f) {
                f = *(f32 *)(m + 0x18);
                if (fabs_asm(f - D_001A4C60[2]) <= 8.0f) {
                    if (!(f + 1.0f < D_001A4C60[2]) || !(func_00388800(m + 0x10, D_001A4C60) < 0.8f)) {
                        m[0x20] = 2;
                        *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) &= 0xFFFE;
                        if (*(s32 *)(p + 0x94) == 2) func_L01_004B73B8();
                        func_L01_004BD380(D_001D545C_sda, *(s32 *)(p + 0x94));
                    }
                }
            }
        }
        if (*(s32 *)(p + 0x94) == 3) return;
        func_L01_004026A0(func_L01_00335F80, m);
        func_00389018(p + 0x20, 2, D_L01_001DCFC0);
        func_00389018(p + 0x60, 2, D_L01_001DCFC4);
        D_L01_001DCFC0 = func_00389380(D_L01_001DCFC0, 0.01f);
        ft = func_00389380(D_L01_001DCFC4, -0.02f);
        child = *(u8 **)(p + 0xC);
        fa = *(f32 *)(p + 0x90);
        q = *(u8 **)(child + 0x24);
        D_L01_001DCFC4 = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        func_003C26C8(*(u8 **)(p + 0xC));
        return;
    case 2:
        dist = func_00388800(m + 0x10, D_001A4C60);
        f2v = *(f32 *)(p + 0x90);
        dz = fabs_asm(*(f32 *)(m + 0x18) - D_001A4C60[2]);
        if (f2v < 1.0f) *(f32 *)(p + 0x90) = f2v + 0.1f;
        *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) &= 0xFFFE;
        (*(u8 **)(p + 0xC))[0x31] = 1;
        if (D_001D545C_sda == 2 && D_001A8658[0] == 0 && func_L01_00417EA0() != 0) {
            func_L01_00417F60(0x1041, 0xB0);
        } else if (D_001D545C_sda == 0xE && D_001A89B8[0] == 0 && D_00142CB0[0] == 0) {
            func_L01_00417F60(0x13C4, 0xF8);
        } else if (D_001D545C_sda == 0x16 && D_001A89A0[0] == 0 && D_00142CB6[0] == 0) {
            func_L01_00417F60(0x13C2, 0xF6);
        } else if (D_001D545C_sda == 0x13 && D_001A89AC[0] == 0 && D_00142CB3[0] == 0) {
            func_L01_00417F60(0x13C3, 0xF7);
        }
        f = func_00388800(m + 0x10, D_001A4C60);
        if (f < 1.08f) {
            *(s32 *)((*(u8 **)(p + 0xC)) + 0x98) = 0;
        } else {
            *(s32 *)((*(u8 **)(p + 0xC)) + 0x98) = *(s32 *)(*(u8 **)((*(u8 **)(p + 0xC)) + 0x24) + 0x10);
        }
        if (*(f32 *)(m + 0x18) + 1.0f < D_001A4BE0.f88) {
            if (func_00388800(m + 0x10, &D_001A4BE0.f80) < 0.8f) func_L01_00441FB8(m, 1, -1);
        }
        if ((D_L01_001DFBC0_00336750 & 7) == 0) {
            if (18.0f < dist || 10.0f < dz) {
                m[0x20] = 1;
                return;
            }
        }
        if (*(s32 *)(p + 0x94) != 3) {
            func_L01_004026A0(func_L01_00335F80, m);
            func_00389018(p + 0x20, 2, D_L01_001DCFC0);
            func_00389018(p + 0x60, 2, D_L01_001DCFC4);
            D_L01_001DCFC0 = func_00389380(D_L01_001DCFC0, 0.01f);
            ft = func_00389380(D_L01_001DCFC4, -0.02f);
            child = *(u8 **)(p + 0xC);
            fa = *(f32 *)(p + 0x90);
            q = *(u8 **)(child + 0x24);
            D_L01_001DCFC4 = ft;
            fa = fa * *(f32 *)(q + 0x24);
            *(f32 *)(child + 0x2C) = fa * 2.0f;
            func_003C26C8(*(u8 **)(p + 0xC));
        }
        a = 1;
        b = 1;
        x = D_001A4BE0.w25CC;
        if (x != 0) {
            y = D_001A4BE0.w25C4;
            if (y != 3) {
                if (y != 4) {
                    if (x != 1) {
                        a = 0;
                        b = 0;
                    }
                }
            }
        }
        y2 = D_001A4BE0.w25C4;
        if (y2 == 0x1C || y2 == 0x31) {
            a = 0;
            b = 0;
        }
        if (D_001A4BE0.b25E4 != 0) {
            a = 0;
            b = 0;
        } else if (D_001A4BE0.h288C != 0) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6694 == 1) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6694 == 2) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6690 == 1) {
            a = 0;
            b = 0;
        } else if (D_L01_001D6690 == 2) {
            a = 0;
            b = 0;
        }
        if (4.0f < dist) {
            a = 0;
            b = 0;
        } else if (2.0f < dz) {
            a = 0;
            b = 0;
        }
        gp = &D_001A4BE0;
        ang = func_00388A28(*(f32 *)(m + 0x10) - gp->f80,
                            *(f32 *)(m + 0x14) - gp->f84);
        ang = func_00389468(gp->f98, ang);
        if (1.5707964f < ang) {
            a = 0;
            b = 0;
        }
        if (D_L01_002E5F70[0] != 0 || D_L01_002E5F70[9] != -1) {
            a = 0;
            b = 0;
        }
        c = 0;
        if (D_L01_00244E98[0] != 0) {
            m[0x20] = 4;
            return;
        }
        if (b != 0) {
            code = 0x856;
            if (*(s32 *)(p + 0x94) == 2) code = 0x8BB;
            else if (*(s32 *)(p + 0x94) == 4) code = 0x8BC;
            c = func_L01_0044F2E8(0, 1, code, 1, 0, 0, 0) != 0;
        }
        if (!(*(s32 *)(D_001D52FC + 0x1A4) & 0x10)) return;
        if (a == 0) return;
        if (c == 0) return;
        m[0x20] = 4;
        D_L01_002D1630[0] = 5;
        D_L01_002D1630[2] = 10;
        return;
    case 4:
        D_L01_002D1630[0] = 5;
        D_L01_002D1630[2] = 10;
        f4v = *(f32 *)(p + 0x90);
        if (0.0f < f4v) *(f32 *)(p + 0x90) = f4v - 0.1f;
        if (*(f32 *)(p + 0x90) <= 0.0f) {
            *(u16 *)((*(u8 **)(p + 0xC)) + 0x34) |= 1;
            if (func_L01_0050FF18() == 0) {
                func_0039BEC0_00336750(5, 1, m, 0, 0);
                m[0x20] = 3;
            } else {
                func_0039BEC0_00336750(5, 1, 0, 0, 0);
                m[0x20] = 2;
            }
            return;
        }
        if (*(s32 *)(p + 0x94) == 3) return;
        func_L01_004026A0(func_L01_00335F80, m);
        func_00389018(p + 0x20, 2, D_L01_001DCFC0);
        func_00389018(p + 0x60, 2, D_L01_001DCFC4);
        D_L01_001DCFC0 = func_00389380(D_L01_001DCFC0, 0.01f);
        ft = func_00389380(D_L01_001DCFC4, -0.02f);
        child = *(u8 **)(p + 0xC);
        fa = *(f32 *)(p + 0x90);
        q = *(u8 **)(child + 0x24);
        D_L01_001DCFC4 = ft;
        fa = fa * *(f32 *)(q + 0x24);
        *(f32 *)(child + 0x2C) = fa * 2.0f;
        func_003C26C8(*(u8 **)(p + 0xC));
        return;
    case 3:
    default:
        return;
    }
}
/* localdecomp:end func_L01_00336750 */
