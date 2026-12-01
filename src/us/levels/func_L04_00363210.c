/* NTSC-U counterpart of func_L04_003642B8 (src/levels/shared/L04_00362CE0.c). */
#include "common.h"
#include "vu0.h"
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 func_L04_00360D18(u8 *, u8 *);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern u8 *D_L04_001DFACC;
extern s32 func_0037E208(s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 func_L04_00360D18(u8 *, u8 *);
extern void func_L01_00441FB8(void *, s32, s32);
extern u8 *D_L04_001DFACC;
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 func_L04_00360D18(u8 *, u8 *);
extern u8 *D_L04_001DFACC;
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern u8 *D_L04_001DFACC;
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern s32 func_L04_00360D18(u8 *, u8 *);
extern f32 func_00388800(void *, void *);
extern u8 *D_L04_001DFACC;
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L01_00452EC8();
extern void func_L01_00458A70(void *, f32, f32, f32, f32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 func_L01_00452EC8();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_L01_00458A70(void *, f32, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 func_L01_00452EC8();
extern void func_L01_00458A70(void *, f32, f32, f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern s32 func_L04_00360D18(u8 *, u8 *);
extern void func_003BF360(void *, void *);
extern u8 *D_L04_001DFACC;


/* localdecomp:start func_L04_00363210 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003642B8;
typedef struct {
    V4_003642B8 p;
    V4_003642B8 d;
    V4_003642B8 a;
    V4_003642B8 b;
} Seg_003642B8;

extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
extern f32 D_L04_001DD788;
extern f32 D_L04_001DD78C;
extern f32 D_L04_001DD77C;
extern s32 D_L04_001DD778;
__asm__(".extern D_L04_001DD788, 4");
__asm__(".extern D_L04_001DD78C, 4");
__asm__(".extern D_L04_001DD77C, 4");
__asm__(".extern D_L04_001DD778, 4");
extern u8 *D_L04_001DFACC;
extern u8 *D_L04_001DFF00;
__asm__(".extern D_L04_001DFF00, 16");
__asm__(".extern D_L04_001DFACC, 16");
extern u8 D_L04_001E9640[];

extern s32 func_L01_00452EC8();
extern void func_003BF360(void *, void *);
extern f32 func_00388800(void *, void *);
extern void func_L01_00455EC8(void *, void *, void *);
extern void func_L01_00458A70(void *, f32, f32, f32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern f32 func_003887A0(void *);
extern f32 func_00388A28(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_003BE418(void *, s32, s32);
extern s32 func_L01_00458A08(void *, f32);
extern s32 func_L04_00360D18(u8 *, u8 *);
extern void func_L01_00455C88(void *, void *, s32, s32);
extern void func_L01_00457440(void *, void *);
extern void func_L01_00459F10(void *, void *);

s32 func_L04_00363210(u8 *m) {
    u8 *pv = *(u8 **)(m + 0x68);
    u8 *row;
    u8 *rp;
    u8 *rp2;
    u8 *ent1;
    u8 *ent2;
    u8 *s0;
    s32 i1;
    s32 i2;
    s32 idx;
    s32 flag;
    f32 d0;
    f32 ang;
    f32 r;
    f32 g;
    f32 f1v;
    f32 f0v;
    Seg_003642B8 s;
    V4_003642B8 q;

    if (func_L01_00452EC8(m) != 0) {
        if (*(s32 *)(pv + 0x4E4) != 0) {
            if ((*(u16 *)(m + 0x34) & 0x100) != 0 && D_001D545C != 0x16) {
                func_003BF360(m + 0xC0, m + 0xF0);
                *(u16 *)(m + 0x34) &= 0xFEFF;
            }
        }
        if (m[0x95] == 4 || (D_001D545C == 0x1D && *(s32 *)(pv + 0x4D8) != 0)) {
            idx = *(s32 *)(pv + 0x4D4);
            if (idx != -1) {
                row = D_L04_001DFACC + idx * 0x30;
                if (*(s16 *)(row + 0x32) != 0) {
                    *(vu0_q *)(pv + 0x320) = *(vu0_q *)(D_L04_001DFF00 + (**(s32 **)(row + 0x40) << 7) + 0x30);
                    {
                        for (i1 = 0; i1 < *(s16 *)((rp = D_L04_001DFACC + *(s32 *)(pv + 0x4D4) * 0x30) + 0x32); i1++) {
                            ent1 = D_L04_001DFF00 + (*(s32 *)(*(u8 **)(D_L04_001DFACC + *(s32 *)(pv + 0x4D4) * 0x30 + 0x40) + i1 * 4) << 7);
                            d0 = func_00388800(ent1 + 0x30, pv + 0x220);
                            if (func_00388800(pv + 0x320, pv + 0x220) < d0 || func_00388800(m + 0x10, pv + 0x320) < 2.0f) {
                                if (2.0f < func_00388800(m + 0x10, ent1 + 0x30)) {
                                    *(vu0_q *)(pv + 0x320) = *(vu0_q *)(ent1 + 0x30);
                                }
                            }
                        }
                    }
                }
            }
        } else {
            idx = *(s32 *)(pv + 0x38C);
            if (idx != -1) {
                row = D_L04_001DFACC + idx * 0x30;
                if (*(s16 *)(row + 0x32) != 0) {
                    *(vu0_q *)(pv + 0x320) = *(vu0_q *)(D_L04_001DFF00 + (**(s32 **)(row + 0x40) << 7) + 0x30);
                    {
                        for (i2 = 0; i2 < *(s16 *)((rp2 = D_L04_001DFACC + *(s32 *)(pv + 0x38C) * 0x30) + 0x32); i2++) {
                            ent2 = D_L04_001DFF00 + (*(s32 *)(*(u8 **)(D_L04_001DFACC + *(s32 *)(pv + 0x38C) * 0x30 + 0x40) + i2 * 4) << 7);
                            d0 = func_00388800(ent2 + 0x30, pv + 0x220);
                            if (func_00388800(pv + 0x320, pv + 0x220) < d0 || func_00388800(m + 0x10, pv + 0x320) < 2.0f) {
                                if (2.0f < func_00388800(m + 0x10, ent2 + 0x30)) {
                                    *(vu0_q *)(pv + 0x320) = *(vu0_q *)(ent2 + 0x30);
                                }
                            }
                        }
                    }
                }
            }
        }
        *(vu0_q *)&s.p = *(vu0_q *)(pv + 0x320);
        func_L01_00455EC8(m, &s, pv + 0x410);
        func_L01_00458A70(m, 0.00444444455f, 0.100000009f, 0.00698131742f, 0.209439531f);
        if (m[0x43] != 3) {
            func_003BE4F0(m, 3, 0, (func_0037E208(4, 6)));
        }
    }
    *(vu0_q *)&s.p = *(vu0_q *)(m + 0x10);
    s.d.x = func_00388960(*(f32 *)(m + 0xF8));
    s.d.y = func_00388978(*(f32 *)(m + 0xF8));
    s.d.z = 0.0f;
    vec_add_ab(&s.p, &s.p, &s.d);
    *(vu0_q *)&s.a = *(vu0_q *)&s.p;
    *(vu0_q *)&s.b = *(vu0_q *)&s.p;
    s.a.z = 0.01f;
    s.b.z += 3.0f;
    r = func_003BE7F0(&s, 0x22, 0, 0.5f);
    flag = 0;
    if (r < *(f32 *)(m + 0x18) && *(f32 *)(pv + 0x7C) < fabs_asm(r - *(f32 *)(m + 0x18))) {
        s.d.x = func_00388960(*(f32 *)(m + 0xF8)) * 3.0f;
        s.d.y = func_00388978(*(f32 *)(m + 0xF8)) * 3.0f;
        s.d.z = 0.0f;
        vec_add_ab(&s.p, m + 0x10, &s.d);
        r = func_003BE7F0(&s, 0x22, 0, 6.0f);
        g = *(f32 *)(m + 0x18) - 14.0f;
        *(vu0_q *)&q = *(vu0_q *)D_L04_001E9640;
        ang = func_00388A28(q.z, func_003887A0(&q));
        flag = 2;
        if (g < r && ang < 1.2217305f) {
            flag = 1;
        }
    }
    if (flag != 0) {
        if (D_001D545C != 0x16 && *(s32 *)(pv + 0x4E4) == 0) {
            func_003886E8(pv + 0x110, m + 0xC0, D_L04_001DD788 * 0.0166666675f);
            f1v = D_L04_001DD788 * 0.0166666675f;
            f0v = D_L04_001DD78C * 0.0166666675f;
            *(s32 *)(pv + 0x378) = 0;
            *(s32 *)(pv + 0x100) = 0;
            *(s32 *)(pv + 0xF8) = 0;
            *(s32 *)(pv + 0xFC) = 0;
            qzero(pv + 0xC0);
            *(s32 *)(pv + 0x148) = -1;
            *(f32 *)(pv + 0x120) = f1v;
            *(f32 *)(pv + 0x37C) = 1.0f;
            *(f32 *)(pv + 0x118) = f0v;
            func_L01_00441FB8(m, 0x1B, 8);
            func_003BE418(m, D_L04_001DD778, (s32)D_L04_001DD77C);
            return 1;
        }
    }
    s0 = pv + 0x320;
    if (func_00388800(m + 0x10, s0) <= 0.5f) {
        if (*(s32 *)(pv + 0x308) != 0) {
            func_L01_00458A08(m, *(f32 *)(pv + 0x36C));
        }
        if (func_L04_00360D18(m, pv) != 0) {
            func_L01_00441FB8(m, 0x12, -1);
        } else {
            func_L01_00441FB8(m, 0xD, -1);
        }
        return 1;
    }
    if (*(s32 *)(pv + 0x4E4) == 0) {
        s0 = pv + 0x410;
        func_L01_00455C88(m, s0, 0, 0);
        func_L01_00457440(m, s0);
        if (*(f32 *)(pv + 0x120) < *(f32 *)(pv + 0x98) * 0.8f) {
            *(s32 *)(pv + 0x450) = *(s32 *)(pv + 0x450) + 1;
        }
    } else {
        func_L01_00459F10(m, s0);
    }
    return 0;
}
/* localdecomp:end func_L04_00363210 */
