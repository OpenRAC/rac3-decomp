#include "common.h"

/* localdecomp:start func_L11_0034F0F0 */
#include "vu0.h"
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    u8 pad6[2];
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} V_34F0F0;
typedef struct { u8 pad0[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } P_34F0F0;
extern vu0_v4 D_L11_001E1700;
extern P_34F0F0 D_L11_001E1780;
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE90(void *, void *, void *);
extern s32 func_0038DC20(void *, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_L11_0034F5E0(u8 *, void *);

/* Spawns a blast effect moby (class 0x11E5) at pos, oriented towards the camera, and emits its
   first burst of particles. The counts set how many of each particle kind are spawned and size
   scales them. Returns the moby, or 0 if none could be spawned. */
u8 *func_L11_0034F0F0(vu0_v4 *pos, s32 shake_camera, s32 sprite_pair_count, s32 fast_sprite_count, s32 slow_sprite_count, s32 smoke_count, s32 glare_count, s32 a7, f32 size, s32 draw_dome, s32 a9, s32 color)
{
    vu0_v4 d;
    vu0_v4 m[1];
    vu0_v4 p;
    vu0_v4 e;
    u8 *moby;
    f32 zf;
    V_34F0F0 *pvars;
    P_34F0F0 *pl;

    moby = func_003C24B0(0x11E5, 0x80);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x20] = 0;
        pl = &D_L11_001E1780;
        *(vu0_v4 *)(moby + 0x10) = *pos;
        pvars = *(V_34F0F0 **)(moby + 0x68);
        *(f32 *)(moby + 0x1C) = 1.0f;
        vec_sub_ba(&d, pl, moby + 0x10);
        func_0038CF68(&d, &d, 1.0f);
        func_003C5180(moby + 0x10, m, 1);
        *(vu0_v4 *)(moby + 0xC0) = d;
        func_0038CE90(moby + 0xD0, moby + 0xC0, m);
        func_0038CF68(moby + 0xD0, moby + 0xD0, 1.0f);
        func_0038CE90(moby + 0xE0, moby + 0xD0, moby + 0xC0);
        zf = 0.0f;
        *(f32 *)(moby + 0xEC) = zf;
        *(f32 *)(moby + 0xDC) = zf;
        *(f32 *)(moby + 0xCC) = zf;
        pvars->f20 = sprite_pair_count;
        pvars->f24 = fast_sprite_count;
        pvars->f28 = slow_sprite_count;
        pvars->f2C = smoke_count;
        pvars->f30 = glare_count;
        pvars->f34 = draw_dome;
        pvars->f0 = 0x32;
        pvars->f2 = 0x32;
        pvars->f8 = size + size;
        pvars->fC = size * 4.0f;
        pvars->f1C = a9;
        pvars->f18 = a7;
        pvars->f38 = color;
        pvars->f14 = size;
        p = *(vu0_v4 *)(moby + 0x10);
        p.w = size * 3.0f;
        if (func_0038DC20(&p, 128.0f) == 1) {
            pvars->f4 = 8;
            pvars->f10 = 0.125f;
            if (shake_camera != 0 && func_0038CF00(pos, &D_L11_001E1700) < 48.0f) {
                pl->f28 = 0x21;
                pl->f20 = 0.075f;
                pl->f2C = 0;
            }
            if (pvars->f18 != 0) {
                vec_sub_ab(&e, moby + 0x10, &D_L11_001E1700);
                func_0038CF68(&e, &e, 1.0f);
                if (1.5707964f - func_0038D0C8(func_0038CE68(&e, (u8 *)&D_L11_001E1700 + 0x20)) < 0.4537856f) {
                    pvars->f18 = 1;
                } else {
                    pvars->f18 = 0;
                }
            }
        } else {
            pvars->f4 = 0;
            pvars->f18 = 0;
        }
        func_L11_0034F5E0(moby, m);
    }
    return moby;
}
/* localdecomp:end func_L11_0034F0F0 */
