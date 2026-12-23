/* NTSC-U counterpart of func_L01_00368B30 (src/levels/shared/L01_00363E68.c). */
#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

extern s128 D_L01_001E1CB0[1] __attribute__((section(".sdata")));

/* localdecomp:start func_L01_00367D38 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_368B30;
typedef struct {
    V4_368B30 pos[4];
    u32 rgba[4];
    f32 uv[4][2];
    unsigned long count;
    unsigned long tex;
    unsigned long tex0;
    unsigned long alpha;
} Quad_368B30;
typedef struct { u8 pad0[0x150]; s16 x150; s16 x152; } S_001CFEC0_368B30;
extern s128 D_001A4C60;
extern S_001CFEC0_368B30 D_001CFEC0;
extern s32 D_L01_001DFBC0_00367D38;
extern f32 D_L01_001E1CA8_00367D38;
extern V4_368B30 D_L01_001E1CC0_00367D38 __attribute__((section(".sdata")));
extern V4_368B30 D_L01_001E1CD0_00367D38 __attribute__((section(".sdata")));
extern f32 D_L01_001E1CE4;
extern f32 D_L01_001E1CE8;
extern s32 D_L01_001E1D40;
extern s32 D_L01_001E1D60;
extern s32 D_L01_001E1D70_00367D38;
extern s32 D_L01_001E1D80;
extern f32 D_L01_002B38F0[];
extern V4_368B30 D_L01_001E2AC0_00367D38;

void func_L01_00367D38(u8 *obj) {
    extern void func_L01_004C41E8(void *, void *);
    extern f32 func_L01_0040CFE8(f32, f32);
    extern f32 func_00388978(f32);
    extern s32 func_003894A0(s32, s32, f32);
    extern void func_00388758(void *, void *, void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_003886E8(s128 *, s128 *, f32);
    extern void func_003D41E0(void *, s32, f32, s32, s32, s32);
    extern void func_L01_00409448(void *, void *);
    extern void func_003A3EF0(s32, unsigned long);
    extern f32 func_0037E2A8(void);
    extern void func_003D3FA0(void *, s32, u32, s32, f32, f32, f32);
    extern void func_003867F8(s32, s32, s32, s32, long);
    extern void func_003BFC18(void *, void *, s32);
    extern void func_003D3E40(void *, s32, s32, s32);
    extern void func_003CD830(void *, s32, s32);
    V4_368B30 p0;
    V4_368B30 pts[4];
    V4_368B30 b;
    V4_368B30 a;
    Quad_368B30 q;
    V4_368B30 d;
    V4_368B30 e;
    V4_368B30 f;
    V4_368B30 g;
    V4_368B30 h;
    V4_368B30 k;
    f32 pulse;
    f32 phase;
    f32 t;
    s32 color;
    s32 n;
    s32 c0;
    s32 c1;

    func_L01_004C41E8(&D_001A4C60, &p0);
    n = D_L01_001E1CE8;
    pulse = func_L01_0040CFE8((f32)D_L01_001DFBC0_00367D38, 180.0f) / 180.0f;
    pulse = (func_00388978(pulse * 6.2831855f) + 1.0f) * 0.5f;
    color = func_003894A0(0x38B43264, 0x38801028, pulse);
    phase = func_L01_0040CFE8((f32)D_L01_001DFBC0_00367D38, 22.5f) / 22.5f;
    if (D_L01_001E1CE4 > 0.0f) {
        color -= (s32)(D_L01_001E1CE4 * 24.0f) << 24;
    }
    pts[2] = D_L01_001E1CD0_00367D38;
    func_00388758(&pts[1], &p0, &D_L01_001E1CD0_00367D38);
    func_00388830(&pts[1], &pts[1], 1.0f);
    func_00388758(&pts[0], &D_L01_001E1CD0_00367D38, &pts[1]);
    pts[3] = *(V4_368B30 *)D_L01_001E1CB0;
    func_003886E8(&pts[0], &pts[0], D_L01_001E1CA8_00367D38);
    func_003886E8(&pts[1], &pts[1], D_L01_001E1CA8_00367D38);
    func_003886E8(&pts[2], &pts[2], D_L01_001E1CA8_00367D38);
    func_003D41E0(&pts[0], 0x30, phase, color, n, 1);
    if (obj[0x20] != 4) {
        c0 = 0xB43264;
        c1 = 0x801028;
        if (D_L01_001E1CE4 > 0.0f) {
            color = (0x7F - (s32)(D_L01_001E1CE4 * 32.0f)) << 24;
            c0 = color + c0;
            c1 = color + c1;
        } else {
            c0 = 0x7FB43264;
            c1 = 0x7F801028;
        }
        color = func_003894A0(c0, c1, pulse);
        phase = func_L01_0040CFE8((f32)D_L01_001DFBC0_00367D38, 16.7999992f) / 16.7999992f;
        vec_neg(&pts[2], &pts[2]);
        vec_neg(&pts[1], &pts[1]);
        func_003886E8(&pts[3], &D_L01_001E1CD0_00367D38, 0.7f);
        vec_add_ab(&pts[3], &pts[3], &D_L01_001E1CC0_00367D38);
        func_00388830(&pts[0], &pts[0], 0.5f);
        func_00388830(&pts[1], &pts[1], 0.5f);
        func_00388830(&pts[2], &pts[2], 0.5f);
        func_003D41E0(&pts[0], 0x30, phase, color, 4, 1);
    }
    func_L01_00409448(&D_L01_001E1D60, D_L01_002B38F0);
    if (D_L01_001E1D80 == 1) {
        func_003A3EF0(0x47, 0x53001);
        func_003D3FA0(&D_L01_001E1D70_00367D38, 0x39, 0xFFFF2040, 1, 2.0f * D_L01_002B38F0[5], D_L01_002B38F0[5], func_0037E2A8());
        func_003D3FA0(&D_L01_001E1D70_00367D38, 0x39, 0x4FFF2040, 1, D_L01_002B38F0[5] * 2.5f, D_L01_002B38F0[5], func_0037E2A8());
        func_003D3FA0(&D_L01_001E1D70_00367D38, 0x31, 0x60FF4060, 1, D_L01_002B38F0[5] * 3.0f, D_L01_002B38F0[5], func_0037E2A8());
    }
    func_L01_003679D0((s32)obj, (vu0_v4 *)D_L01_001E1CB0);
    if (D_L01_001E1D40 != 0) {
        if (D_L01_001E1D40 >= 0x1D) {
            func_003A3EF0(0x42, 0x48);
            func_003867F8(0, D_001CFEC0.x152, 0, D_001CFEC0.x150, (s32)0x80808080);
        }
        func_003886E8(&a, &D_L01_001E1CD0_00367D38, 0.75f);
        vec_add_ab(&a, &a, &D_L01_001E1CC0_00367D38);
        func_003BFC18(&a, &b, 1);
        t = (f32)D_L01_001E1D40 / 30.0f;
        func_003D3E40(&q, 0xB, 4, 0x80);
        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;
        q.rgba[0] = q.rgba[1] = q.rgba[2] = q.rgba[3] = ((s32)(t * 255.0f) << 24) | 0xFFFFFF;
        vec_sub_ba(&d, &a, &D_L01_001E2AC0_00367D38);
        func_00388830(&e, &d, 0.1f);
        vec_add_ba(&f, &D_L01_001E2AC0_00367D38, &e);
        func_00388758(&g, &d, &b);
        func_00388830(&g, &g, 0.08f);
        func_00388758(&h, &g, &d);
        func_00388830(&h, &h, 0.08f);
        vec_add_ba(&k, &f, &h);
        vec_add_ab(&q.pos[0], &k, &g);
        vec_sub_ab(&q.pos[1], &k, &g);
        vec_sub_ab(&k, &f, &h);
        vec_add_ba(&q.pos[2], &k, &g);
        vec_sub_ab(&q.pos[3], &k, &g);
        func_003CD830(&q, 0, 0);
    }
}
/* localdecomp:end func_L01_00367D38 */
