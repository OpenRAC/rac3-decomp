#include "common.h"
#include "vu0.h"

typedef struct {
    u8 p0[0xE];
    u8 b14;
} T_44F090;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
} E_0044F2E8;
typedef int s128_44FB80 __attribute__((mode(TI)));
typedef union {
    s128_44FB80 q;
    f32 f[4];
} Vec_0044FB80;

/* localdecomp:start func_L01_00451A68 */
typedef struct {
    f32 v[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 axis[4];
    f32 m[4][4];
    f32 e[4];
} Q_451A68;

extern vu0_v4 D_L01_001E29C0;
extern u8 D_L01_001D7C50[8];
__asm__(".extern D_L01_001D7C50, 8");
extern long func_00389598(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, s32, s32);

void func_L01_00451A68(s32 n, vu0_q *pts, s32 *cols, f32 sa, f32 sb) {
    Q_451A68 q;
    s32 i;
    s32 k;
    s32 color;
    s32 c;
    f32 *t;
    f32 *p;

    *(vu0_q *)q.axis = 0;
    q.axis[2] = 1.0f;
    q.axis[3] = 1.0f;
    q.x78 = func_00389598(11);
    color = cols[0];
    q.x88 = 0x8000000048L;
    q.x80 = 0xFF9000000260L;
    q.x70 = 5;
    q.x50 = 0;
    q.x54 = 0;
    q.x58 = 0;
    q.x5C = 1.0f;
    q.x60 = 1.0f;
    q.x64 = 0;
    q.x68 = 1.0f;
    q.x6C = 1.0f;
    q.c4C = color;
    q.c48 = color;
    q.c44 = color;
    q.c40 = color;
    for (i = 0; i < n; i++) {
        *(vu0_q *)q.m[3] = pts[i];
        vec_sub_ab(q.m[0], &D_L01_001E29C0, q.m[3]);
        func_0038CF68(q.m[0], q.m[0], 1.0f);
        func_0038CE90(q.m[1], q.m[0], q.axis);
        func_0038CF68(q.m[1], q.m[1], 1.0f);
        func_0038CE90(q.m[2], q.m[1], q.m[0]);
        func_0038CE20(q.e, q.m[0], sb);
        vec_add_ab(q.m[3], q.m[3], q.e);
        c = cols[i];
        if (c != color) {
            q.c4C = c;
            q.c48 = c;
            q.c44 = c;
            q.c40 = c;
            color = c;
        }
        t = (f32 *)D_L01_001D7C50;
        p = q.v[0];
        for (k = 3; k >= 0; k--) {
            func_0038CE20(p, t, sa);
            t += 4;
            func_0038D028(p, p, q.m[0]);
            p += 4;
        }
        func_003D2DA0(&q, 0, 0);
    }
}
/* localdecomp:end func_L01_00451A68 */

/* localdecomp:start func_L01_00451C98 */
/* m2c3 */
f32 func_L01_00451C98_00451C98(s32 arg0, s32 arg1) __asm__("func_L01_00451C98");
f32 func_L01_00451C98_00451C98(s32 arg0, s32 arg1) {
    return ((2.0f * (f32) (arg0 % arg1) * 3.1415927f) / (f32) arg1) - 3.1415927f;
}
/* localdecomp:end func_L01_00451C98 */

/* localdecomp:start func_L01_00451CD8 */
extern f32 func_L01_00451C98(void *, void *);
extern f32 func_0038D0B0(f32);
extern void func_0038DBD8(void *, void *, f32);

void func_L01_00451CD8(void *a0, void *a1, void *dst, void *arg) {
    f32 t = func_0038D0B0(func_L01_00451C98(a0, a1));
    func_0038DBD8(dst, arg, t * 0.5f + 0.5f);
}
/* localdecomp:end func_L01_00451CD8 */

LINKER_REMNANT("asm/levels", func_L01_00451D30);

/* localdecomp:start func_L01_00451D38 */
extern void func_0038DBD8(void *, void *, f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);

void func_L01_00451D38(f32 *a, s32 b, s32 c, f32 step) {
    f32 t;

    t = func_0038D0B0(*a) * 0.5f + 0.5f;
    *a = func_0038DAB8(*a, step);
    ((void (*)(s32, s32, f32))func_0038DBD8)(b, c, t);
}
/* localdecomp:end func_L01_00451D38 */

/* localdecomp:start func_L01_00451DB8 */
extern void func_L01_00451D38(f32 *a, s32 b, s32 c, f32 step);

void func_L01_00451DB8(u8 *o, s32 a, s32 b, s32 c) {
    *(s32 *)(o + 120) = ((s32 (*)(s32 a, s32 b, s32 c))func_L01_00451D38)(a, b, c);
}
/* localdecomp:end func_L01_00451DB8 */

LINKER_REMNANT("asm/levels", func_L01_00451DF0);

/* localdecomp:start func_L01_00451DF8 */
extern u8 D_001D5473 __attribute__((section(".sdata")));
extern void func_L01_0044E850(void *a0, void *a1, int a2, float f12, float f13);

/* from rac2-decomp's func_002B0990 */
void func_L01_00451DF8(void *a0, float *a1, float f12, int a2, int a3)
{
    if (D_001D5473 != 0) {
        a1[28] = f12;
    } else {
        a1[28] = 1.0f;
    }
    if (a3 != 0) {
        if (a1[28] != a1[8]) {
            func_L01_0044E850(a0, a1, a2, 0.0432f, 0.43200004f);
        }
    }
}
/* localdecomp:end func_L01_00451DF8 */

LINKER_REMNANT("asm/levels", func_L01_00451E70);

/* localdecomp:start func_L01_00451E78 */
extern u8 D_001A4C60[];
extern u32 D_001D545C;
extern s32 D_L01_002BBD60[];
extern u8 D_001426BA[];
extern f32 func_0038CF00(void *, void *);
extern void func_L01_0044D360(void *, s32, s32, s32, s32, s32, f32);

void func_L01_00451E78(u8 *a0, s32 a1, f32 f) {
    u8 *g = D_001A4C60;
    s32 k = 1;
    u32 lvl;
    s32 n;
    if (func_0038CF00(a0 + 16, g) < 7.0f) {
        k = 3;
    }
    lvl = D_001D545C;
    if (lvl >= 60) {
        lvl = 59;
    }
    n = (D_L01_002BBD60[lvl] * a1 - 1) * ((D_001426BA[0] + 1) << g[10312]);
    func_L01_0044D360(a0, n, n, k, -1, 0, f);
}
/* localdecomp:end func_L01_00451E78 */

LINKER_REMNANT("asm/levels", func_L01_00451F58);

/* localdecomp:start func_L01_00451F60 */
extern void func_0038E150(s32);
extern s32 func_00381FF0(s32);
extern void func_L01_00436660(s32, s32, s32);
void func_L01_00451F60(s32 a0, s32 a1, s32 a2) {
    func_0038E150(1);
    func_L01_00436660(func_00381FF0(a0), a1, a2);
}
/* localdecomp:end func_L01_00451F60 */

/* localdecomp:start func_L01_00451FB8 */
extern void func_L01_004365D8_00451FB8();

void func_L01_00451FB8(void) {
    func_L01_004365D8_00451FB8();
}
/* localdecomp:end func_L01_00451FB8 */

LINKER_REMNANT("asm/levels", func_L01_00451FD8);
