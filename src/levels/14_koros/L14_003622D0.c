#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L14_003622D0 */
typedef struct {
    u8 pad[0x30];
    s32 f30;
    s32 f34;
} S_3622D0;
extern S_3622D0 D_L14_001E6480;
__asm__(".extern D_L14_001DD8CC, 4");
__asm__(".extern D_L14_001DD8D0, 4");
__asm__(".extern D_L14_001DD8D4, 4");
__asm__(".extern D_L14_001DD8D8, 4");
extern s32 D_L14_001DD8CC;
extern s32 D_L14_001DD8D0;
extern f32 D_L14_001DD8D4;
extern f32 D_L14_001DD8D8;
extern s32 func_L01_004BA800(void);
extern u8 *func_L10_00406780(s32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern void func_0038D308(void *, void *);
extern void func_L14_00361A50(u8 *, u8 *);
extern void func_L01_004450F0(void *, s32, s32);
s32 func_L14_003622D0(u8 *a0, u8 *a1) {
    vu0_v4 v;
    u8 *o;
    f32 f;
    if (func_L01_004BA800() != 0) {
        if (D_L14_001E6480.f30 == 1) {
            if (D_L14_001E6480.f34 == (D_L14_001DD8CC * 5 + 2) / 6) {
                o = func_L10_00406780(0x1C93);
                if (o == 0) {
                    goto state1;
                }
                vec_sub_ab(&v, o + 0x10, a0 + 0x10);
                v.x += D_L14_001DD8D4;
                v.z += D_L14_001DD8D8;
                *(f32 *)(a1 + 0x18) = func_0038D160(func_0038CED8(&v), v.z);
                f = func_0038D160(v.x, v.y);
                *(f32 *)(a1 + 0x1C) = f;
                *(f32 *)(a0 + 0xF8) = f;
                func_0038D308(a0 + 0xC0, a0 + 0xF0);
                *(s32 *)(a1 + 0x24) = 0;
                *(f32 *)(a1 + 0x1F4) = *(f32 *)(a1 + 0x18);
                *(s32 *)(a1 + 0x20) = 0;
                *(f32 *)(a1 + 0x214) = *(f32 *)(a1 + 0x18);
                goto state1;
            }
            if (D_L14_001E6480.f34 == (D_L14_001DD8D0 * 5 + 2) / 6) {
                o = func_L10_00406780(0x1C93);
                if (o != 0) {
                    vec_sub_ab(&v, o + 0x10, a0 + 0x10);
                    *(f32 *)(a1 + 0x18) = func_0038D160(func_0038CED8(&v), v.z);
                    *(f32 *)(a1 + 0x1C) = func_0038D160(v.x, v.y);
                    func_L01_004450F0(a0, 3, -1);
                return 1;
                }
            }
        } else {
            *(f32 *)(a1 + 0x18) = 0.0f;
            *(f32 *)(a1 + 0x1C) = 0.0f;
            if (a0[0x20] == 2) {
                func_L01_004450F0(a0, 3, -1);
                return 1;
            }
            goto check6;
        }
    }
    if (a0[0x20] == 2) {
        func_L14_00361A50(a0, a1);
        func_L01_004450F0(a0, 3, -1);
                return 1;
    }
check6:
    if (a0[0x20] == 6) {
        goto state1;
    }
    return 0;
state1:
    func_L01_004450F0(a0, 1, -1);
    return 1;
}
/* localdecomp:end func_L14_003622D0 */

/* localdecomp:start func_L14_003624B0 */
extern s32 func_L01_004561B8(u8 *a0);
extern s32 func_00382498(s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_L14_001DD828;
extern s32 D_L14_001DD82C;

s32 func_L14_003624B0(u8 *a0, u8 *a1) {
    if (func_L01_004561B8(a0)) {
        *(s32 *)(a1 + 0x14) = func_00382498(D_L14_001DD828, D_L14_001DD82C);
    }
    if (func_0038CAD0(a1 + 0x14)) {
        func_L01_004450F0(a0, 2, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_003624B0 */

/* localdecomp:start func_L14_00362520 */
extern s32 D_001DD830;
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L14_00361B30(u8 *, u8 *);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);

s32 func_L14_00362520(u8 *a0, u8 *a1) {
    if (func_L01_004561B8(a0) != 0) {
        *(s32 *)(a1 + 0x14) = D_001DD830;
    }
    func_L14_00361B30(a0, a1);
    if (func_0038CAD0(a1 + 0x14) != 0) {
        func_L01_004450F0(a0, 4, -1);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L14_00362520 */

/* localdecomp:start func_L14_00362590 */
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L14_00361B30(u8 *, u8 *);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 D_001DD834;

s32 func_L14_00362590(u8 *a0, u8 *a1) {
    if (func_L01_004561B8(a0)) {
        *(s32 *)(a1 + 0x14) = D_001DD834;
    }
    if (func_L14_00361B30(a0, a1)) {
        if (func_0038CAD0(a1 + 0x14)) {
            func_L01_004450F0(a0, 5, -1);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L14_00362590 */

/* localdecomp:start func_L14_00362608 */
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD83C, 4");
__asm__(".extern D_L14_001DD850, 4");
__asm__(".extern D_L14_001DD854, 4");
__asm__(".extern D_L14_001DD858, 4");
__asm__(".extern D_L14_001DD8E0, 4");
extern s32 D_L14_001DD838;
extern f32 D_L14_001DD83C;
extern f32 D_L14_001DD850;
extern f32 D_L14_001DD854;
extern f32 D_L14_001DD858;
extern s32 D_L14_001DD8E0;
extern s32 func_L01_004561B8(u8 *);
extern void func_L14_00361DC0(void *, u8 *);
extern void func_L01_004AADE8(s32, s32, void *, s32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
s32 func_L14_00362608(u8 *a0, u8 *a1) {
    s32 n;
    f32 t;
    f32 a;
    f32 s;
    if (func_L01_004561B8(a0) != 0) {
        *(s32 *)(a1 + 0x14) = D_L14_001DD838;
        func_L14_00361DC0(a0, a1);
        func_L01_004AADE8(0x12, 0, a0, 0);
        func_L01_004AADE8(0x11, 0, a0, 0);
        func_L01_004AADE8(0x14, 0, a0, 0);
        func_L01_004AADE8(0x13, 0, a0, D_L14_001DD8E0);
    }
    n = *(s32 *)(a1 + 0x14) - 1;
    t = 1.0f - (f32)n / (f32)D_L14_001DD838;
    *(s32 *)(a1 + 0x14) = n;
    if (0.5f < t) {
        t = (t - 0.5f) * D_L14_001DD83C + 0.5f;
    }
    a = t * 3.1415927f;
    s = func_0038D0B0(a);
    if (0.0f < s) {
        if (t < 0.5f) {
            s = 1.0f - s * s;
            *(f32 *)(a1 + 0x200) = -D_L14_001DD850 + s * D_L14_001DD850;
        } else {
            *(f32 *)(a1 + 0x200) = s * -D_L14_001DD850;
        }
    } else {
        *(f32 *)(a1 + 0x200) = 0.0f;
    }
    s = func_0038D0B0(func_0038DAB8(a, -(D_L14_001DD858 * 0.017453292f)));
    if (0.0f < s) {
        if (t < 0.5f) {
            s = 1.0f - s * s;
            *(f32 *)(a1 + 0x220) = -D_L14_001DD854 + s * D_L14_001DD854;
        } else {
            *(f32 *)(a1 + 0x220) = s * -D_L14_001DD854;
        }
    } else {
        if (0.5f < t) {
            *(f32 *)(a1 + 0x200) = 0.0f;
            *(f32 *)(a1 + 0x220) = 0.0f;
            func_L01_004450F0(a0, 6, -1);
            return 1;
        }
        *(f32 *)(a1 + 0x220) = 0.0f;
    }
    return 0;
}
/* localdecomp:end func_L14_00362608 */

/* localdecomp:start func_L14_00362868 */
typedef s32 (*S_362868_fn)(u8 *, u8 *);
typedef struct {
    S_362868_fn f[7];
} S_362868_tab;
__asm__(".extern D_L14_001DD8E8, 8");
extern S_362868_fn D_L14_001DD8E8[2];
extern S_362868_tab D_L14_001DD8F8;
s32 func_L14_00362868(u8 *a0, u8 *a1) {
    S_362868_tab tab;
    s32 n;
    s32 r;
    tab = D_L14_001DD8F8;
    n = 0;
    r = 0;
    do {
        if (D_L14_001DD8E8[a0[0x95]] != 0) {
            while (n < 5) {
                r = D_L14_001DD8E8[a0[0x95]](a0, a1);
                switch (r) {
                case 4:
                    return 1;
                case 5:
                    return 0;
                case 2:
                    n++;
                    continue;
                }
                break;
            }
            if (r == 3) {
                n++;
                continue;
            }
        }
        if (tab.f[a0[0x20]] == 0) {
            break;
        }
            if (n < 5) {
                do {
                r = tab.f[a0[0x20]](a0, a1);
                switch (r) {
                case 4:
                    return 1;
                case 5:
                    return 0;
                case 2:
                    n++;
                    continue;
                }
                break;
                } while (n < 5);
            }
        if (r != 3) {
            break;
        }
        n++;
    } while (n < 5);
    return 1;
}
/* localdecomp:end func_L14_00362868 */

/* localdecomp:start func_L14_00362A50 */
extern f32 D_L14_00286520[];
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_0038CE20(f32 *, void *, f32);
void func_L14_00362A50(f32 a, f32 b, s32 u0, s32 u1, f32 *p6, f32 *p7, f32 *p8, f32 *p9) {
    f32 v0[4];
    f32 v1[4];
    s32 i;
    f32 *o = D_L14_00286520;
    for (i = 3; i >= 0; i--) {
        func_0038CDF8(v0, p7, p8, p9[0]);
        func_0038CE20(v1, p6, (a + (b - a) * p9[0]) * ((p9[1] - 0.5f) * 2.0f));
        p9 += 2;
        o[0] = v0[0] + v1[0];
        o[1] = v0[1] + v1[1];
        o[2] = v0[2] + v1[2];
        o += 3;
    }
}
/* localdecomp:end func_L14_00362A50 */

/* localdecomp:start func_L14_00362B68 */
__asm__(".extern D_L14_001DD988, 4");
extern f32 D_L14_001DD988;

extern f32 D_L14_001E1220[] __attribute__((section(".sdata")));
extern f32 D_L14_001E1224[] __attribute__((section(".sdata")));
void func_L14_00362B68(f32 t, s32 a0, s32 a1, f32 *p, f32 *q) {
    f32 base;
    s32 i;
    base = *p + t * (1.0f / D_L14_001DD988);
    for (i = 0; i < 4; i++) {
        D_L14_001E1220[i * 2] = base + (*p - base) * q[i * 2];
        D_L14_001E1224[i * 2] = q[i * 2 + 1];
    }
    *p = base - (f32)(s32)base;
}
/* localdecomp:end func_L14_00362B68 */

/* localdecomp:start func_L14_00362BF8 */
extern int D_L14_001E1200[] __attribute__((section(".sdata")));
void func_L14_00362BF8(int a, int b, int v)
{
    int i;
    for (i = 3; i >= 0; i--)
        D_L14_001E1200[i] = v;
}
/* localdecomp:end func_L14_00362BF8 */

/* localdecomp:start func_L14_00362C28 */
extern f32 D_L14_00286520[];
extern int D_L14_001E1200[] __attribute__((section(".sdata")));
extern f32 D_L14_001E1220[] __attribute__((section(".sdata")));
extern void func_003A9440(s32, unsigned long);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern void func_L14_00362B68(f32, s32, s32, f32 *, f32 *);
void func_L14_00362C28(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, f32 t) {
    func_003A9440(0x42, 0x800000006AUL);
    func_L14_00362B68(t, a0, a1, (f32 *)a2, (f32 *)a4);
    func_003D3A24(4, D_L14_00286520, D_L14_001E1200, D_L14_001E1220, 1);
    func_003A9440(0x42, 0x8000000058UL);
    func_L14_00362B68(t, a0, a1, (f32 *)a3, (f32 *)a5);
    func_003D3A24(4, D_L14_00286520, D_L14_001E1200, D_L14_001E1220, 1);
}
/* localdecomp:end func_L14_00362C28 */

/* localdecomp:start func_L14_00362D30 */
__asm__(".extern D_L14_001DD838, 4");
__asm__(".extern D_L14_001DD988, 4");
__asm__(".extern D_L14_001DD918, 4");
__asm__(".extern D_L14_001DD938, 4");
__asm__(".extern D_L14_001DD958, 4");
__asm__(".extern D_L14_001DD9A8, 4");
__asm__(".extern D_L14_001DD9AC, 4");
__asm__(".extern D_L14_001DD9B0, 4");
__asm__(".extern D_L14_001DD9B4, 4");
__asm__(".extern D_L14_001DD9B8, 4");
__asm__(".extern D_L14_001DD9BC, 4");
__asm__(".extern D_L14_001DD978, 4");
__asm__(".extern D_L14_001DD97C, 4");
__asm__(".extern D_L14_001DD9C0, 4");
__asm__(".extern D_L14_001DD9C4, 4");
__asm__(".extern D_L14_001DD9C8, 4");
__asm__(".extern D_L14_001DD9CC, 4");
__asm__(".extern D_L14_001DD9D0, 4");
__asm__(".extern D_L14_001DD9D4, 4");
__asm__(".extern D_L14_001DD9D8, 4");
__asm__(".extern D_L14_001DD9DC, 4");
__asm__(".extern D_L14_001DD9E0, 4");
__asm__(".extern D_L14_001DD9E4, 4");
__asm__(".extern D_L14_001DD9A0, 4");
__asm__(".extern D_L14_001DD9A4, 4");
__asm__(".extern D_L14_001DD990, 4");
__asm__(".extern D_L14_001DD994, 4");
__asm__(".extern D_L14_001DD998, 4");
__asm__(".extern D_L14_001DD984, 4");
__asm__(".extern D_L14_001DD98C, 4");
extern f32 D_L14_001DD9A8;
extern f32 D_L14_001DD9AC;
extern f32 D_L14_001DD9B0;
extern f32 D_L14_001DD9B4;
extern f32 D_L14_001DD9B8;
extern f32 D_L14_001DD9BC;
extern f32 D_L14_001DD978;
extern f32 D_L14_001DD97C;
extern s32 D_L14_001DD9C0;
extern f32 D_L14_001DD9C4;
extern f32 D_L14_001DD9C8;
extern f32 D_L14_001DD9CC;
extern f32 D_L14_001DD9D0;
extern s32 D_L14_001DD9D4;
extern s32 D_L14_001DD9D8;
extern s32 D_L14_001DD9DC;
extern s32 D_L14_001DD9E0;
extern f32 D_L14_001DD9E4;
extern s32 D_L14_001DD9A0;
extern s32 D_L14_001DD9A4;
extern f32 D_L14_001DD990;
extern f32 D_L14_001DD994;
extern f32 D_L14_001DD998;
extern f32 D_L14_001DD984;
extern f32 D_L14_001DD98C;
extern f32 D_L14_001DD918;
extern f32 D_L14_001DD938;
extern f32 D_L14_001DD958;
extern vu0_v4 D_L14_001E20C0;

void func_L14_00362D30(u8 *self) {
    extern void func_L14_00361D00(u8 *, u8 *, void *, void *);
    extern f32 func_0038CF00(void *, void *);
    extern void func_0038CE90(void *, void *, void *);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_00466588(void *, void *, s32, s32, s32, s32, f32);
    extern unsigned long func_00389598(s32);
    extern void func_0038C750(void);
    extern void func_L14_00362A50_00362D30(s32 u0, s32 u1, f32 *p6, f32 *p7, f32 *p8, f32 a, f32 b, f32 *p9);
    extern void func_L14_00362BF8(int a, int b, int v);
    extern void func_L14_00362C28_00362D30(s32 a0, s32 a1, f32 t, s32 a2, s32 a3, s32 a4, s32 a5);
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    vu0_v4 v90;
    f32 u0, u1, u2, u3, u4, u5;
    u8 *o = *(u8 **)(self + 0x68);
    f32 t;
    f32 a;
    f32 b;
    f32 dist;
    f32 c;
    f32 step;
    f32 fa;
    f32 fb;
    f32 fc;
    f32 fd;
    s32 n;
    s32 i;

    if (self[0x20] != 5) {
        return;
    }
    t = 1.0f - (f32)*(s32 *)(o + 0x14) / (f32)D_L14_001DD838;
    t = t * 0.75f;
    if (1.0f < t) {
        return;
    }
    c = 0.0f;
    func_L14_00361D00(self, o, &v0, &v10);
    dist = func_0038CF00(&v0, o + 0x230);
    vec_sub_ba(&v20, &D_L14_001E20C0, &v0);
    func_0038CE90(&v30, &v20, &v10);
    func_0038CF68(&v30, &v30, 1.0f);
    if (t < D_L14_001DD9A8) {
        t = t * (1.0f / D_L14_001DD9A8);
        a = D_L14_001DD9AC + (D_L14_001DD9B0 - D_L14_001DD9AC) * t;
        b = a * D_L14_001DD97C;
        a = a * D_L14_001DD978;
    } else {
        t = (t - D_L14_001DD9A8) / (1.0f - D_L14_001DD9A8);
        a = D_L14_001DD9B4 + (D_L14_001DD9B8 - D_L14_001DD9B4) * t;
        b = a * D_L14_001DD97C;
        a = a * D_L14_001DD978;
        if (D_L14_001DD9BC < t) {
            t = (t - D_L14_001DD9BC) / (1.0f - D_L14_001DD9BC);
            vec_sub_ab(&v70, o + 0x230, &v0);
            if (D_L14_001DD9C4 < dist) {
                func_0038CF68(&v70, &v70, D_L14_001DD9C4);
                n = D_L14_001DD9C0;
            } else {
                n = (s32)((f32)D_L14_001DD9C0 * (dist / D_L14_001DD9C4));
            }
            func_0038CE20((f32 *)&v70, &v70, 1.0f / (f32)(D_L14_001DD9C0 + 1));
            func_0038CE20((f32 *)&v60, &v70, t);
            vec_add_ab(&v60, &v60, &v0);
            for (i = 0; i < n; i++) {
                func_0038CE20((f32 *)&v80, &v10, func_003824E0(1.0f - D_L14_001DD9C8, D_L14_001DD9C8 + 1.0f));
                vec_add_ab(&v80, &v80, &v60);
                func_0038CE20((f32 *)&v90, &v10, func_003824E0(D_L14_001DD9CC, D_L14_001DD9D0) * 0.020000001f);
                func_L01_00466588(&v80, &v90, D_L14_001DD9D4, D_L14_001DD9D8,
                                  func_00382498(D_L14_001DD9DC, D_L14_001DD9E0), 1, D_L14_001DD9E4 * 210000.0f);
                vec_add_ab(&v60, &v60, &v70);
            }
        }
    }
    func_L14_00362BF8((s32)self, (s32)o, D_L14_001DD9A0);
    fa = *(f32 *)(o + 0x38) + D_L14_001DD990;
    fb = *(f32 *)(o + 0x3C) + D_L14_001DD994;
    fc = *(f32 *)(o + 0x40) + D_L14_001DD990 * D_L14_001DD998;
    fd = *(f32 *)(o + 0x44) + D_L14_001DD994 * D_L14_001DD998;
    fa = fa - (f32)(s32)fa;
    fb = fb - (f32)(s32)fb;
    fc = fc - (f32)(s32)fc;
    fd = fd - (f32)(s32)fd;
    *(f32 *)(o + 0x38) = fa;
    u1 = fa;
    *(f32 *)(o + 0x3C) = fb;
    u0 = fb;
    *(f32 *)(o + 0x40) = fc;
    u3 = fc;
    u5 = fc;
    *(f32 *)(o + 0x44) = fd;
    u2 = fd;
    u4 = fd;
    func_003A9440(8, 0);
    func_003A9440(0x14, 0xFF9000000260UL);
    func_003A9440(0x47, 0x513F1);
    func_003A9440(6, func_00389598(*(s32 *)(o + 0x34) + 0x64));
    func_0038C750();
    *(vu0_q *)&v40 = *(vu0_q *)&v0;
    func_0038CE20((f32 *)&v50, &v10, D_L14_001DD984);
    vec_add_ab(&v50, &v50, &v0);
    t = D_L14_001DD984;
    func_L14_00362BF8((s32)self, (s32)o, D_L14_001DD9A0);
    func_L14_00362A50_00362D30((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, b, a, &D_L14_001DD938);
    func_L14_00362C28_00362D30((s32)self, (s32)o, t, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD918, (s32)&D_L14_001DD938);
    func_L14_00362BF8((s32)self, (s32)o, D_L14_001DD9A4);
    func_L14_00362A50_00362D30((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, b, a, &D_L14_001DD958);
    func_L14_00362C28_00362D30((s32)self, (s32)o, t, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
    func_L14_00362A50_00362D30((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, -b, -a, &D_L14_001DD958);
    func_L14_00362C28_00362D30((s32)self, (s32)o, t, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
    c = c + D_L14_001DD984;

    while (c < dist - 0.1f) {
        f32 next;
        step = dist - c;
        if (D_L14_001DD988 * D_L14_001DD98C < step) {
            step = D_L14_001DD988 * D_L14_001DD98C;
        }
        func_0038CE20((f32 *)&v40, &v10, c);
        next = c + step;
        vec_add_ab(&v40, &v40, &v0);
        func_0038CE20((f32 *)&v50, &v10, next);
        vec_add_ab(&v50, &v50, &v0);
        func_L14_00362BF8((s32)self, (s32)o, D_L14_001DD9A0);
        func_L14_00362A50_00362D30((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, a, a, &D_L14_001DD938);
        func_L14_00362C28_00362D30((s32)self, (s32)o, step, (s32)&u0, (s32)&u1, (s32)&D_L14_001DD918, (s32)&D_L14_001DD938);
        func_L14_00362BF8((s32)self, (s32)o, D_L14_001DD9A4);
        func_L14_00362A50_00362D30((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, a, a, &D_L14_001DD958);
        func_L14_00362C28_00362D30((s32)self, (s32)o, step, (s32)&u2, (s32)&u3, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
        func_L14_00362A50_00362D30((s32)self, (s32)o, (f32 *)&v30, (f32 *)&v40, (f32 *)&v50, -a, -a, &D_L14_001DD958);
        func_L14_00362C28_00362D30((s32)self, (s32)o, step, (s32)&u4, (s32)&u5, (s32)&D_L14_001DD918, (s32)&D_L14_001DD958);
        c = next;
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L14_00362D30 */
