/* NTSC-U counterpart of func_L10_003580D8 (src/levels/10_zeldrin_starport/L10_00358008.c). */
#include "common.h"

extern u8 *D_L10_001DF400[] __attribute__((section(".sdata")));
#include "vu0.h"

/* localdecomp:start func_L10_00356EA0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3580D8;
typedef struct { u8 pad0[0x80]; u8 f80[8]; f32 f88; u8 pad8C[0x2D0]; u8 *f35C; s32 f360; u8 pad364[0xA]; s16 f36E; } G_3580D8;
extern G_3580D8 D_001A4BE0;
extern u8 D_001A30B0[];
extern u8 D_L10_001E1C40[];
extern s32 func_L10_00356DD0(u8 *);
extern s32 func_L01_00452F60(void *);
extern s32 func_L01_00452EC8(void *);
extern s32 func_L01_00442998(s32, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern f32 func_00388960(f32);
extern void func_L05_0044D948(void *, void *, void *, s32, f32);
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_003BF838(void *, void *, void *, void *);
extern void func_L01_00441FB8(void *, s32, s32);

void func_L10_00356EA0(u8 *m) {
    u8 *v;
    V4_3580D8 op;
    V4_3580D8 orot;
    V4_3580D8 d;
    s32 t;
    u8 *e;
    s32 k;
    s32 r;
    u8 ok;

    op = *(V4_3580D8 *)(m + 0x10);
    orot = *(V4_3580D8 *)(m + 0xF0);
    v = *(u8 **)(m + 0x68);
    if (D_001A4BE0.f35C == m && D_001A4BE0.f360 >= 2 && D_001A4BE0.f36E <= 0) {
        v[0x9F]++;
    } else if (D_001A4BE0.f35C != m && v[0x9F] != 0) {
        v[0x9F]--;
    }
    if (v[0x9F] > 10) {
        v[0x9F] = 10;
    }
    switch (m[0x20]) {
    case 0:
        if (v == 0) {
            func_L01_00441FB8(m, 6, -1);
            return;
        }
        if (*(s32 *)(v + 0x90) == -1) {
            *(u16 *)(m + 0x34) |= 2;
            func_L01_00441FB8(m, 6, -1);
            return;
        }
        v[0xA8] = 0;
        *(s32 *)(v + 0x6C) |= 1;
        *(V4_3580D8 *)(v + 0x70) = *(V4_3580D8 *)(m + 0x10);
        *(V4_3580D8 *)(v + 0x80) = *(V4_3580D8 *)(m + 0xF0);
        v[0x9E] = 0;
        if (v[0x9C] != 0) {
            *(V4_3580D8 *)(m + 0x10) = *(V4_3580D8 *)(D_L10_001DF400[0] + 0x30 + (*(s32 *)(v + 0x90) << 7));
            *(V4_3580D8 *)(m + 0xF0) = *(V4_3580D8 *)(D_L10_001DF400[0] + 0x70 + (*(s32 *)(v + 0x90) << 7));
            *(f32 *)(v + 0x8C) = 1.0f;
            func_L01_00441FB8(m, 3, -1);
        } else {
            *(f32 *)(v + 0x8C) = 0.0f;
            func_L01_00441FB8(m, 1, -1);
        }
        break;
    case 1:
        ok = func_L10_00356DD0(m) == 0;
        if (v[0x9E] == 0 && (func_L01_00452F60(m) != 0 || ok != 0 || v[0x9F] >= 10)) {
            v[0x9E] = 1;
            func_L01_00441FB8(m, 2, -1);
            break;
        }
        if (func_L01_00452F60(m) == 0 && v[0x9F] == 0) {
            v[0x9E] = 0;
        }
        break;
    case 2:
        if (func_L01_00452EC8(m) != 0) {
            if (v[0xAA] != 0) {
                *(s32 *)(v + 0xAC) = func_0039FE80(v[0xA9], 4, m);
            } else {
                func_0039FE80(v[0xA9], 0, m);
            }
        }
        *(f32 *)(v + 0x8C) += 1.0f / *(f32 *)(v + 0x94);
        if (1.0f < *(f32 *)(v + 0x8C)) {
            *(f32 *)(v + 0x8C) = 1.0f;
        }
        func_L05_0044D948(m, v + 0x70, v + 0x80, *(s32 *)(v + 0x90), (1.0f - func_00388960(*(f32 *)(v + 0x8C) * 3.1415927f)) * 0.5f);
        if (1.0f <= *(f32 *)(v + 0x8C)) {
            if (v[0xAA] != 0) {
                k = *(s32 *)(v + 0xAC);
                if (k != -1) {
                    e = D_001A30B0 + (k << 7);
                    if (*(u8 **)(e + 0xDC) == m && e[0xD0] != 0) {
                        func_0039FB08(k);
                    }
                }
                *(s32 *)(v + 0xAC) = -1;
            }
            *(f32 *)(v + 0x8C) = 1.0f;
            if (v[0x9D] != 0) {
                func_L01_00441FB8(m, 5, -1);
            } else {
                func_L01_00441FB8(m, 3, -1);
            }
        }
        break;
    case 3:
        r = func_L10_00356DD0(m);
        if (r == 1) {
            t = 1;
        } else {
            t = 0;
        }
        if ((v[0xA8] == 1 || func_L01_00442998(*(s32 *)(v + 0xA4), -1, 0) == 0) && v[0x9E] == 0 &&
            (func_L01_00452F60(m) != 0 || t != 0 || v[0x9F] >= 10)) {
            v[0x9E] = 1;
            v[0xA8] = 1;
            func_L01_00441FB8(m, 4, -1);
            break;
        }
        if (func_L01_00452F60(m) == 0 && v[0x9F] == 0) {
            v[0x9E] = 0;
        }
        break;
    case 4:
        if (func_L01_00452EC8(m) != 0) {
            if (v[0xAA] != 0) {
                *(s32 *)(v + 0xAC) = func_0039FE80(v[0xA9], 4, m);
            } else {
                func_0039FE80(v[0xA9], 0, m);
            }
        }
        t = 0;
        if (*(s32 *)(v + 0x98) != -1 && D_001A4BE0.f88 < *(f32 *)(m + 0x18)) {
            if (func_0037E0F0(D_001A4BE0.f80, *(s32 *)(v + 0x98), 0) != 0 || func_0037E0F0(D_L10_001E1C40, *(s32 *)(v + 0x98), 0) != 0) {
                t = 1;
            }
        }
        if (t == 0) {
            *(f32 *)(v + 0x8C) -= 1.0f / *(f32 *)(v + 0x94);
            if (*(f32 *)(v + 0x8C) < 0.0f) {
                *(f32 *)(v + 0x8C) = 0.0f;
            }
            func_L05_0044D948(m, v + 0x70, v + 0x80, *(s32 *)(v + 0x90), (1.0f - func_00388960(*(f32 *)(v + 0x8C) * 3.1415927f)) * 0.5f);
        }
        if (*(f32 *)(v + 0x8C) <= 0.0f) {
            if (v[0xAA] != 0) {
                k = *(s32 *)(v + 0xAC);
                if (k != -1) {
                    e = D_001A30B0 + (k << 7);
                    if (*(u8 **)(e + 0xDC) == m && e[0xD0] != 0) {
                        func_0039FB08(k);
                    }
                }
                *(s32 *)(v + 0xAC) = -1;
            }
            *(f32 *)(v + 0x8C) = 0.0f;
            if (v[0x9D] != 0) {
                func_L01_00441FB8(m, 5, -1);
            } else {
                func_L01_00441FB8(m, 1, -1);
            }
        }
        break;
    case 5:
        *(u16 *)(m + 0x34) |= 2;
        break;
    }
    if (m[0x20] < 5) {
        vec_sub_ba(&d, m + 0x10, &op);
        func_003BF838(v + 0x30, &d, &orot, m + 0xF0);
    }
}
/* localdecomp:end func_L10_00356EA0 */
