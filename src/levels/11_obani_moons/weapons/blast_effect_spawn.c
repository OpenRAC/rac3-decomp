#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"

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
} BlastEffectSpawnVars;
typedef struct { u8 pad0[0x20]; f32 f20; u8 pad24[4]; s32 f28; s32 f2C; } BlastCameraShakeView;
extern vu0_v4 camera_position;
extern BlastCameraShakeView game_cameras;
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void gravity_direction(void *, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
extern void blast_effect_burst(u8 *, void *);

/* Spawns a blast effect moby (class 0x11E5) at pos, oriented towards the camera, and emits its
   first burst of particles. The counts set how many of each particle kind are spawned and size
   scales them. Returns the moby, or 0 if none could be spawned. */
u8 *blast_effect_spawn(vu0_v4 *pos, s32 shake_camera, s32 sprite_pair_count, s32 fast_sprite_count, s32 slow_sprite_count, s32 smoke_count, s32 glare_count, s32 a7, f32 size, s32 draw_dome, s32 a9, s32 color)
{
    vu0_v4 d;
    vu0_v4 m[1];
    vu0_v4 p;
    vu0_v4 e;
    u8 *moby;
    f32 zf;
    BlastEffectSpawnVars *pvars;
    BlastCameraShakeView *pl;

    moby = moby_spawn(0x11E5, 0x80);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x20] = 0;
        pl = &game_cameras;
        *(vu0_v4 *)(moby + 0x10) = *pos;
        pvars = *(BlastEffectSpawnVars **)(moby + 0x68);
        *(f32 *)(moby + 0x1C) = 1.0f;
        vec_sub_ba(&d, pl, moby + 0x10);
        vec_set_length(&d, &d, 1.0f);
        gravity_direction(moby + 0x10, m, 1);
        *(vu0_v4 *)(moby + 0xC0) = d;
        vec3_cross(moby + 0xD0, moby + 0xC0, m);
        vec_set_length(moby + 0xD0, moby + 0xD0, 1.0f);
        vec3_cross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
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
        if (sphere_frustum_classify(&p, 128.0f) == 1) {
            pvars->f4 = 8;
            pvars->f10 = 0.125f;
            if (shake_camera != 0 && vec_distance(pos, &camera_position) < 48.0f) {
                pl->f28 = 0x21;
                pl->f20 = 0.075f;
                pl->f2C = 0;
            }
            if (pvars->f18 != 0) {
                vec_sub_ab(&e, moby + 0x10, &camera_position);
                vec_set_length(&e, &e, 1.0f);
                if (1.5707964f - fast_asin(vec3_dot(&e, (u8 *)&camera_position + 0x20)) < 0.4537856f) {
                    pvars->f18 = 1;
                } else {
                    pvars->f18 = 0;
                }
            }
        } else {
            pvars->f4 = 0;
            pvars->f18 = 0;
        }
        blast_effect_burst(moby, m);
    }
    return moby;
}
/* localdecomp:end func_L11_0034F0F0 */
