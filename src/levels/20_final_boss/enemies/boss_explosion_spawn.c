#include "common.h"

/* localdecomp:start func_L20_003EE6E8 */
/* from rac2-decomp's func_0032C700 */
#include "vu0.h"
typedef struct { vu0_v4 pos; u8 pad10[0x10]; f32 f20; u8 pad24[4]; s32 w28; s32 w2C; u8 pad30[0x350]; vu0_v4 v380; u8 pad390[0xD0]; } C_003EE6E8;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
    s16 h1C;
    s16 h1E;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s16 h30;
    s16 h32;
    u8 pad34[2];
    s16 h36;
    s32 w38;
    s16 h3C;
    s16 h3E;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5C;
    s32 w60;
    s32 w64;
    f32 f68;
    f32 f6C;
} V_003EE6E8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31;
    s16 h32;
    u8 pad34[0x68 - 0x34];
    V_003EE6E8 *vars;
    u8 pad6C[0xC0 - 0x6C];
    vu0_v4 m[3];
} M_003EE6E8;
extern s32 D_001D52F0;
extern C_003EE6E8 D_L20_001E2E80_003EE6E8[];
extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_L01_0044C870(u8 *, s32, u8 *, void *);
extern s32 func_L01_00459590(void *, s32, f32);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_L20_003EF550(u8 *, void *, void *, f32);

/* Spawns the boss explosion (class 0x1D46) at `pos` with its particle counts, size, damage and
   colors, shakes the camera if asked and near, and sets off the first burst. Returns the moby,
   or 0 if none was free. */
void *func_L20_003EE6E8(vu0_q *pos, s32 shake_camera, s32 sprite_bursts, s32 sprite_count_b, s32 sprite_count_c, s32 smoke_count, s16 glare_count, s16 debris_count,
                        f32 scale, f32 effect_scale, f32 damage, f32 damage_radius,
                        s16 screen_flash, s16 h1C, s16 ring, s16 glow, s16 h16, s16 h3C, s32 damage_flags, s32 carrier,
                        s32 unused_0, s32 unused_1, s32 unused_2, s32 unused_3, s32 unused_4, s32 unused_5,
                        s32 w58, s32 w5C, s32 w60, s16 h36)
{
    vu0_v4 to_camera;
    vu0_v4 up;
    vu0_v4 zero;
    vu0_v4 sphere;
    vu0_v4 diff;
    M_003EE6E8 *moby = (M_003EE6E8 *)func_003C24B0(0x1D46, 0x80);
    V_003EE6E8 *pvars;
    f32 view_angle;

    if (moby != 0) {
        moby->b30 = 0xFF;
        moby->state = 0;
        moby->h32 = 0xFF;
        pvars = moby->vars;
        *(vu0_q *)&moby->pos = *pos;
        moby->pos.w = 1.0f;
        vec_sub_ba(&to_camera, &D_L20_001E2E80_003EE6E8[D_001D52F0].pos, &moby->pos);
        func_0038CF68(&to_camera, &to_camera, 1.0f);
        func_003C5180(&moby->pos, &up, 1);
        *(vu0_q *)&moby->m[0] = *(vu0_q *)&to_camera;
        func_0038CE90(&moby->m[1], &moby->m[0], &up);
        func_0038CF68(&moby->m[1], &moby->m[1], 1.0f);
        func_0038CE90(&moby->m[2], &moby->m[1], &moby->m[0]);
        moby->m[0].w = moby->m[1].w = moby->m[2].w = 0.0f;
        pvars->w20 = sprite_bursts;
        pvars->w24 = sprite_count_b;
        pvars->w28 = sprite_count_c;
        pvars->w2C = smoke_count;
        pvars->h32 = glare_count;
        pvars->h1C = h1C;
        pvars->fC = scale;
        pvars->h30 = debris_count;
        pvars->h12 = pvars->h10 = 50;
        pvars->f0 = scale * 2.0f;
        pvars->f4 = scale * 4.0f;
        pvars->w38 = carrier;
        pvars->w40 = 0xDF;
        pvars->w44 = 0;
        pvars->w4C = 0;
        pvars->w50 = 0xDF;
        pvars->h1A = ring;
        pvars->h1E = glow;
        pvars->h18 = screen_flash;
        pvars->h16 = h16;
        pvars->h3C = h3C;
        pvars->w54 = 0xDF;
        pvars->w48 = 0xFF;
        pvars->h3E = 7;
        pvars->w58 = w58;
        pvars->w5C = w5C;
        pvars->w60 = w60;
        pvars->f6C = damage;
        pvars->f68 = damage_radius;
        pvars->w64 = damage_flags;
        pvars->h36 = h36;
        qzero(&zero);
        if (carrier != 0) {
            func_L01_0044C870((u8 *)moby, carrier, (u8 *)&moby->pos, &zero);
        }
        *(vu0_q *)&sphere = *(vu0_q *)&moby->pos;
        sphere.w = scale * 3.0f;
        if (func_L01_00459590(&sphere, 0, 128.0f) == 1) {
            pvars->h14 = 8;
            pvars->f8 = 0.125f;
            if (shake_camera != 0 && func_L01_0040E548(pos, &D_L20_001E2E80_003EE6E8[D_001D52F0]) < 2304.0f) {
                D_L20_001E2E80_003EE6E8[0].w28 = 0x21;
                D_L20_001E2E80_003EE6E8[0].f20 = 0.075f;
                D_L20_001E2E80_003EE6E8[0].w2C = 0;
            }
            if (pvars->h18 != 0) {
                vec_sub_ab(&diff, &moby->pos, &D_L20_001E2E80_003EE6E8[D_001D52F0].pos);
                func_0038CF68(&diff, &diff, 1.0f);
                view_angle = 1.5707964f - func_0038D0C8(func_0038CE68(&diff, &D_L20_001E2E80_003EE6E8[D_001D52F0].v380));
                pvars->h18 = 0;
                if (view_angle < 0.45378560f) {
                    pvars->h18 = 1;
                }
            }
        } else {
            pvars->h14 = 0;
            pvars->h18 = 0;
        }
        func_L20_003EF550((u8 *)moby, &up, &zero, effect_scale);
    }
    return moby;
}
/* localdecomp:end func_L20_003EE6E8 */
