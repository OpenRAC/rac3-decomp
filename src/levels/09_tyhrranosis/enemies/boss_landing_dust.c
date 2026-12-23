#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BF2F8.c, which this file was cut from */
extern void vec_scale(void *, void *, f32);

/* localdecomp:start func_L09_003BFA48 */
/* follows `boss_footstep_dust` (the same effect with the parameters fixed) */
typedef struct { u8 pad0[2]; u8 b2; u8 b3; } BossLandingDustParticle;
typedef struct { u8 pad[0x5C]; u8 *p5C; } BossLandingDustTextures;
typedef struct {
    u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 i28; s32 i2C; u8 pad30[0x10]; f32 f40; u8 pad44[4]; s32 i48;
} BossLandingCameraShake;
extern s32 anim_frame_reached(void *, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern BossLandingDustTextures particle_texture_lists_tyhrranosis;
extern BossLandingCameraShake camera_transform_tyhrranosis;

/* When the animation passes frame 13.7, shakes the camera and throws 30 gray flame-type
   particles (probably dust) around the boss. */
void boss_landing_dust(u8 *boss) {
    f32 velocity[4];
    f32 position[4];
    s32 i, n;
    f32 size;
    BossLandingDustParticle *s;

    if (anim_frame_reached(boss, 13.666667f)) {
        camera_transform_tyhrranosis.f20 = 0.2f;
        camera_transform_tyhrranosis.i2C = 0;
        camera_transform_tyhrranosis.i28 = 0x53;
        camera_transform_tyhrranosis.i48 = 0x53;
        camera_transform_tyhrranosis.f40 = 0.1f;
        for (i = 0; i < 30; i++) {
            size = rand_range(5.0f, 10.0f) * 210000.0f;
            velocity[0] = rand_range_signed(0.10000001f, 0.20000002f);
            velocity[1] = rand_range_signed(0.10000001f, 0.20000002f);
            velocity[2] = rand_range(0.25f, 0.8f) * 0.020000001f;
            *(u128_t *)position = *(u128_t *)(boss + 0x10);
            position[0] += rand_range_signed(0.0f, 0.6f);
            position[1] += rand_range_signed(0.0f, 0.6f);
            position[2] += rand_range_signed(0.0f, 0.2f);
            n = (rand_int(0x23, 0x78) * 5 + 2) / 6;
            s = (BossLandingDustParticle *)particle_spawn_flame(position, velocity, n, 0x10909090, rand_below(2) ? 1 : -1, 50, 0, size, size, 0.0f, 0);
            if (s) {
                s->b2 = *particle_texture_lists_tyhrranosis.p5C;
                s->b3 = 0x44;
            }
        }
    }
}
/* localdecomp:end func_L09_003BFA48 */
