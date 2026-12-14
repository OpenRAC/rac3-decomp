#include "common.h"

/* declared by functions of L40_00424920.c, which this file was cut from */
extern u8 *func_L39_0066DD30(s32, s32, s32);

/* localdecomp:start func_L40_00424F88 */
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
void func_L40_00424F88(s32 a0, s32 a1) {
    s32 x;
    s32 r = func_L39_0066DCC8(a0, 0, 0, 250);
    x = a1;
    func_L39_00662AA0(r, &x, 4);
}
/* localdecomp:end func_L40_00424F88 */

/* localdecomp:start func_L40_00424FD0 */
extern void func_L39_00662AA0(s32 a0, void *a1, s32 a2);
extern s32 func_L39_0066DCC8(s32 a0, s32 a1, s32 a2, s32 a3);
extern u8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
extern void func_L39_006626E8(u8 *a0);

void func_L40_00424FD0(s32 id, s32 value) {
    u8 *p;

    ((void (*)(u8 *a0, s32 a1, s32 a2))func_L39_00662AA0)(((u8 * (*)(s32 a0, s32 a1, s32 a2, s32 a3))func_L39_0066DCC8)(id, 1, 0, 250), value, 8);
    p = func_L39_0066DD30(id, 2, 0);
    if (p != 0 && p[85] != 0) {
        func_L39_006626E8(p);
    }
}
/* localdecomp:end func_L40_00424FD0 */

/* localdecomp:start func_L40_00425050 */
extern u8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
s32 func_L40_00425050(s32 a0) {
    return ((s32 (*)(s32, s32, s32))func_L39_0066DD30)(a0, 0, 0) != 0;
}
/* localdecomp:end func_L40_00425050 */

/* localdecomp:start func_L40_00425078 */
extern u8 *func_L39_0066DD30(s32 a0, s32 a1, s32 a2);
s32 func_L40_00425078(s32 a0) {
    return ((s32 (*)(s32, s32, s32))func_L39_0066DD30)(a0, 1, 0) != 0;
}
/* localdecomp:end func_L40_00425078 */

/* localdecomp:start func_L40_004250A0 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

extern u8 D_L40_00357260[];
extern u8 D_L40_00242930[] __attribute__((section(".sdata")));
extern u8 *D_L40_0024845C;

extern void func_L39_00662B18(void *, void *, s32);
extern s32 func_L40_00424D98(s32);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 *func_00382348(void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_L39_005F33E0(s32, s32, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00452310(void *, s32, void *, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32);
extern void func_L39_005F2FF8(void *, s32);
extern void func_L40_004897A8(void *, s32);

static inline void acc8(u8 *b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        ((struct { u8 _p[0x58]; f32 a[8]; } *)D_L40_00357260)->a[i] += b[i];
    }
}

void func_L40_004250A0(u8 *m, u32 *msg) {
    u8 *pv = *(u8 **)(m + 0x68);
    u8 *s = pv + 0x220;
    u8 *p;
    u8 *x;
    u8 *pos;
    u8 *e;
    u8 *e2;
    u8 *e3;
    s32 idx;
    u32 nv;
    vu0_v4 v;
    vu0_v4 sph;
    f32 dt;

    *(s32 *)(pv + 0x2A0) = 0;
    switch (msg[0] & 0xF) {
    case 0:
        if (*(s32 *)(s + 8) != 0) {
            return;
        }
        nv = msg[1] + (msg[0] >> 13);
        if (*(s32 *)(s + 4) >= (s32)nv) {
            return;
        }
        *(s32 *)(s + 4) = nv;
        func_L39_00662B18(msg, s, 4);
        if (*(u32 *)(pv + 0x220) != -1) {
            if ((*(s32 *)(pv + 0x230) = func_L40_00424D98(*(s32 *)(pv + 0x220))) != 0) {
                if (m[0x20] == 1 || m[0x20] == 4) {
                    func_L01_004450F0(m, 2, -1);
                }
                p = *(u8 **)(pv + 0x230);
                *(u128_t *)(pv + 0x200) = *(u128_t *)(p + 0x10);
                x = func_00382348(p);
                if (x != 0) {
                    func_0038CE20(&v, *(u8 **)(pv + 0x230) + 0xE0, *(f32 *)(x + 0x10) * -0.5f);
                    vec_add_ab(pv + 0x200, pv + 0x200, &v);
                }
                *(u128_t *)(pv + 0x210) = *(u128_t *)(pv + 0x200);
                return;
            }
            if (m[0x20] == 1) {
                return;
            }
            func_L01_004450F0(m, 4, -1);
            return;
        } else {
            *(s32 *)(pv + 0x230) = 0;
            if (m[0x20] == 1) {
                return;
            }
            func_L01_004450F0(m, 4, -1);
            return;
        }
    case 1:
        func_L39_00662B18(msg, &v, 8);
        acc8((u8 *)&v);
        if (m[0x20] != 5) {
            pos = m + 0x10;
            sph = *(vu0_v4 *)pos;
            sph.w = 3.5f;
            if (func_L39_005BE900(&sph, 0, m[0x30]) != -1) {
                func_L39_005F33E0(1, 0, m);
                func_L01_003303B8(pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.0f, 0.0f, 0.0f, 2.0f,
                                  1, 1, 1, 0, 1, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                func_L01_00452310(m, 0x1FF, D_L40_00242930, 1, 0x23, -1.0f, 3.0f, 7.0f, 6.0f, 12.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0);
            }
            func_L01_004450F0(m, 5, -1);
        }
        *(s32 *)(s + 8) = 1;
        *(s32 *)(s + 0xC) = msg[1];
        *(u32 *)(s + 0) = -1;
        *(f32 *)(pv + 0x30) = 0.0f;
        *(s32 *)(pv + 0x230) = 0;
        *(s32 *)(m + 0x98) = 0;
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & ~0x1000;
        func_L39_005F2FF8(m, 1);
        idx = *(s32 *)(pv + 0x284);
        if (idx >= 0) {
            e = D_L40_0024845C;
            e += idx << 8;
            *(s32 *)(e + 0x98) = 0;
            *(u16 *)(e + 0x34) = (*(u16 *)(e + 0x34) | 0x41) & ~0x1000;
            func_L39_005F2FF8(e, 1);
            func_L40_004897A8(e, *(s32 *)(pv + 0x290));
        }
        idx = *(s32 *)(pv + 0x288);
        if (idx >= 0) {
            e2 = D_L40_0024845C;
            e2 += idx << 8;
            *(s32 *)(e2 + 0x98) = 0;
            *(u16 *)(e2 + 0x34) = (*(u16 *)(e2 + 0x34) | 0x41) & ~0x1000;
            func_L39_005F2FF8(e2, 1);
            func_L40_004897A8(e2, *(s32 *)(pv + 0x294));
        }
        idx = *(s32 *)(pv + 0x28C);
        if (idx >= 0) {
            e3 = D_L40_0024845C;
            e3 += idx << 8;
            *(s32 *)(e3 + 0x98) = 0;
            *(u16 *)(e3 + 0x34) = (*(u16 *)(e3 + 0x34) | 0x41) & ~0x1000;
            func_L39_005F2FF8(e3, 1);
            func_L40_004897A8(e3, *(s32 *)(pv + 0x298));
        }
        break;
    case 2:
        func_L39_00662B18(msg, &dt, 4);
        func_L39_00662B18(msg, &v, 8);
        acc8((u8 *)&v);
        if (*(s32 *)(s + 8) == 0) {
            if ((s32)msg[1] > *(s32 *)(s + 0xC)) {
                f32 hp = *(f32 *)(pv + 0x30);
                f32 cap = (f32)*(s16 *)(pv + 0x34);
                f32 left = hp - dt;
                f32 res;
                if (0.0f < left) {
                    res = left;
                } else {
                    res = 0.0f;
                }
                *(f32 *)(pv + 0x30) = res;
                /* Dead store (hp is not read again), and the only use of cap, the s16 at vars + 0x34
                 * (func_L40_00424E68 compares the damage it sends with 0.05 of it). flow deletes `hp = cap`;
                 * the emptied branch, its compare and cap's lh/cvt stay until after allocation. In global-alloc
                 * cap holds $f2 and the compare keeps hp live past the result, so hp takes $f3 and res $f4:
                 * retail's lwc1 $f3 / swc1 $f4 with $f2 unused. flow2 deletes the branch, the compare and the
                 * loads, so none of them is in the output. Retail's empty $f2 needs a float value that is
                 * allocated and then deleted after reload, which no live form gives. Retail does not show which
                 * value the original compared: any float read before the clamp and compared with the old health
                 * gives the same code; this one is a field the class has. Precedents:
                 * rac2 src/levels/11_joba/L11_004456A0-g8.c and src/game/00326A10-g8.c (a value read only for a
                 * dead test: "its load and compare go at flow2, after allocation", leaving a register unused);
                 * rac3 func_L05_0032A4D8 and func_L01_003AC000 (dead clamps whose branch and compare go after
                 * allocation; in func_L01_003AC000 the compare keeps a value live so global.c picks another
                 * register). */
                /* FAKEMATCH: dead clamp (hp is not read again); the branch keeps hp live so global-alloc gives retail's $f3/$f4 */
                if (hp > cap) {
                    hp = cap;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_004250A0 */
