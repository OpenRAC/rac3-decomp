#include "common.h"

/* declared by functions of L13_003C5E20.c, which this file was cut from */
extern void func_003C2F58(u8 *a0, s32 a1, u8 *a2);

/* localdecomp:start func_L13_003C5EA8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C5EA8;

extern u8 D_L13_001D66B0[8] __attribute__((section(".sdata")));
extern u8 *D_L13_0021EF74[];
extern u8 *D_L13_001E8E80[];
extern void func_003C2F58(u8 *, s32, u8 *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_00404A10_003C5EA8(void *, void *);
extern void func_L13_003C5E20(u8 *);

static __inline__ void steer_003C5EA8(u8 *s) {
    V4_003C5EA8 a;
    V4_003C5EA8 b;
    *(vu0_q *)&a = *(vu0_q *)s;
    *(vu0_q *)&b = *(vu0_q *)(s + 0x10);
    func_003C4098(s, &a, &b, 0.005f);
    if (0.6f < func_0038CEA8(s)) {
        func_0038CF68(s, s, 0.6f);
    }
    if (*(s32 *)(s + 0x20) == 1) {
        func_0038CF68(s, s, 0.6f);
    }
}

/* Update of a homing projectile. It leaves embers, after 60 frames steers towards the wanted
   velocity, turns to face its motion and moves. It explodes when it hits something or after 100
   frames, and keeps a short history of nose positions for its trail. */
void func_L13_003C5EA8(u8 *moby) {
    V4_003C5EA8 tip_pos;
    u8 *pvars;
    u8 *ember;
    s32 ember_arg;
    s32 hit_something;
    s32 owner_moby;
    f32 ember_size;
    s32 i;
    u8 *trail_point;

    pvars = *(u8 **)(moby + 0x68);
    if (*(u16 *)(moby + 0x96) >= 0x65) {
        func_L01_003303B8(moby + 0x10, 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                          0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
        return;
    }
    func_003C2F58(moby, 0, (u8 *)&tip_pos);
    ember_arg = func_00382468(0x28);
    ember_size = func_003824E0(500.0f, 1500.0f);
    ember = func_L01_0046A610(&tip_pos, D_L13_001D66B0, 0x11, 0x60, 0x101010, ember_arg, 252000.016f, ember_size, 1.0f, 0.0f, 0.0f);
    if (ember != 0) {
        ember[2] = *D_L13_0021EF74[0];
        ember[3] = 0x44;
    }
    if (*(u16 *)(moby + 0x96) >= 0x3D) {
        if (*(s32 *)(pvars + 0x20) != 0) {
            steer_003C5EA8(pvars);
        }
    }
    {
        V4_003C5EA8 a;
        u8 *pos;
        *(vu0_q *)&a = *(vu0_q *)(moby + 0x10);
        pos = moby + 0x10;
        func_0038D890(pvars, pvars, pvars + 0x10, 0.13962635f);
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(pvars), *(f32 *)(pvars + 8));
        *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)pvars, *(f32 *)(pvars + 4));
        *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.13962635f);
        vec_add_ba(moby + 0x10, moby + 0x10, pvars);
        owner_moby = *(s32 *)(moby + 0xB8);
        func_L01_004CB320();
        hit_something = func_003D3CB0(&a, pos, 0, owner_moby, 0);
    }
    if (hit_something != 0) {
        u8 *g = D_L13_001E8E80[0x18 / 4];
        if (g != 0 && *(s16 *)(g + 0xAA) == 0x186D && g[0x20] != 2 && g[0x20] != 5) {
            g[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit_something != 0) {
        u8 *g = D_L13_001E8E80[0x18 / 4];
        if (g == 0 || (u32)(*(u16 *)(g + 0xAA) - 0x199A) >= 3) {
            func_L01_003303B8(&D_L13_001E8E80[0x20 / 4], 0, 6, 6, 6, 6, 10, 0, 1.0f, 0.0f, 0.0f, 2.0f,
                              0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                              0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_003C2880(moby);
            return;
        }
    }
    {
        V4_003C5EA8 b;
        *(vu0_q *)&b = *(vu0_q *)&tip_pos;
        /* Shift the trail history along and put the newest point first. */
        i = 3;
        trail_point = pvars + 0x50;
        for (; i > 0; i--) {
            *(vu0_q *)(trail_point + 0x10) = *(vu0_q *)trail_point;
            trail_point -= 0x10;
        }
        *(vu0_q *)(pvars + 0x30) = *(vu0_q *)&b;
    }
    *(s32 *)(pvars + 0x24) = *(s32 *)(pvars + 0x24) + 1;
    if (*(s32 *)(pvars + 0x24) >= 4) {
        func_L01_00404A10_003C5EA8(func_L13_003C5E20, moby);
    }
    *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
}
/* localdecomp:end func_L13_003C5EA8 */
