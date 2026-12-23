#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_003500C8. */
/* localdecomp:start func_L01_0034F5F0 */
typedef struct { f32 f[4]; } F4_3500C8;
typedef struct { f32 f[2]; } F2_3500C8;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[3]; u8 b23; u8 p24[0x10]; u16 h34; u8 p36[0x62]; s32 w98;
} FadeTargetMoby;
typedef struct {
    u8 p0[0x31]; u8 b31;
} M31_3500C8;
typedef struct {
    f32 f0; s32 w4; FadeTargetMoby *w8; u8 bC; u8 bD; s8 bE; u8 bF;
} MobyFadeEffectVars;
extern F4_3500C8 D_L01_001DD490;
extern F2_3500C8 D_L01_001DD4A0[];
extern F2_3500C8 D_L01_001DD4A8[];
extern F4_3500C8 D_L01_001DD4B0_0034F5F0;
extern s32 func_0037E1D8(s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_00388830(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 particle_spawn_drift(void *, void *, s32, s32, f32, s32, s32, s32, s32);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_set_colour_packed(void *, s32);
extern void func_00388BD0(void *, void *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_003BD360(u8 *);

void func_L01_0034F5F0(u8 *a0) {
    F4_3500C8 A;
    F2_3500C8 B;
    F2_3500C8 C;
    F4_3500C8 Dd;
    vu0_v4 v40;
    vu0_v4 v50;
    MobyFadeEffectVars *s;
    f32 f20;
    f32 t;
    s32 c;
    s32 i;
    s32 idx;
    s32 o4;
    s32 o8;
    s32 j4;

    s = *(MobyFadeEffectVars **)(a0 + 0x68);
    switch (a0[0x20]) {
    case 0:
        f20 = 0.1f;
        func_0039FE80(func_0037E1D8(2), 0, a0);
        s->w8->h34 &= ~0x41;
        s->w8->h34 |= *(u16 *)(*(u8 **)((u8 *)s->w8 + 0x24) + 0x44) & 0x1000;
        s->w8->w98 = *(s32 *)(*(u8 **)((u8 *)s->w8 + 0x24) + 0x10);
        s->w8->h34 |= 0x100;
        func_00388830((u8 *)s->w8 + 0xC0, (u8 *)s->w8 + 0xC0, f20);
        func_00388830((u8 *)s->w8 + 0xD0, (u8 *)s->w8 + 0xD0, f20);
        A = D_L01_001DD490;
        B = D_L01_001DD4A0[0];
        C = D_L01_001DD4A8[0];
        Dd = D_L01_001DD4B0_0034F5F0;
        if (s->bD != 0) {
            s->f0 = 1.0f;
        } else {
            *(s32 *)&s->f0 = 0;
        }
        if (s->bC == 0) {
            for (i = 0; i < 30; i++) {
                idx = i & 1;
                o4 = idx * 4;
                o8 = idx * 8;
                vec_random_direction_length(&v40, 0.0f, *(f32 *)((u8 *)&C + o4) * (f32)s->bE);
                vec_add_ab(&v40, &v40, &s->w8->pos);
                t = func_0037E250(0.0f, (f32)s->bE + (f32)s->bE);
                v40.z = v40.z + t;
                j4 = (idx * 2 + 1) * 4;
                c = func_003894A0(*(s32 *)((u8 *)&A + o8), *(s32 *)((u8 *)&A + j4), func_0037E250(0.0f, 1.0f));
                f20 = *(f32 *)((u8 *)&B + o4);
                f20 = f20 * (f32)s->bE;
                qzero(&v50);
                v50.z = func_0037E250(*(f32 *)((u8 *)&Dd + o8), *(f32 *)((u8 *)&Dd + j4)) * (f32)s->bE * 0.016666668f;
                particle_spawn_drift(&v40, &v50, c, 0x3C, f20, func_0037E1D8(0xFF) & 0xFF, 0, s->bF, 0);
            }
        }
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        s->w8->b23 = (s32)(s->f0 * 127.0f);
        moby_set_colour_packed(s->w8, func_003894A0(0xF0FF2000, s->w4, s->f0));
        func_00388BD0((u8 *)s->w8 + 0xC0, (u8 *)s->w8 + 0xF0);
        func_00388830((u8 *)s->w8 + 0xC0, (u8 *)s->w8 + 0xC0, s->f0);
        func_00388830((u8 *)s->w8 + 0xD0, (u8 *)s->w8 + 0xD0, s->f0);
        if (s->bD == 0) {
            func_003BEBF8(&s->f0, 1.0f, 0.033333335f);
            if (s->f0 == 1.0f) {
                s->w8->h34 &= ~0x100;
                s->w8->h34 &= ~2;
                moby_set_colour_packed(s->w8, s->w4);
                func_003BD360(a0);
            }
        } else {
            func_003BEBF8(&s->f0, 0.0f, 0.083333336f);
            if (s->f0 == 0.0f) {
                s->w8->h34 &= ~0x100;
                s->w8->h34 &= ~2;
                moby_set_colour_packed(s->w8, s->w4);
                s->w8->h34 |= 1;
                ((M31_3500C8 *)s->w8)->b31 = 0;
                func_003BD360(a0);
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_0034F5F0 */
