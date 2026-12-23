#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BF2F8.c, which this file was cut from */
extern void vec_scale(void *, void *, f32);

/* localdecomp:start func_L09_003BFC90 */
typedef struct { u8 pad0[2]; u8 b2; u8 b3; } BossStepDustParticle;
typedef struct { u8 pad[0x5C]; u8 *p5C; } BossStepDustTextures;
typedef struct { u8 pad[0x20]; f32 f20; u8 pad24[4]; s32 i28; s32 i2C; } BossStepCameraShake;
extern s32 anim_frame_reached(void *, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 boss_step_shake_strength;
__asm__(".extern D_L09_001DE6F0, 4");
extern s32 boss_step_shake_ticks;
__asm__(".extern D_L09_001DE6F4, 4");
extern s32 boss_walk_dust_count;
__asm__(".extern D_L09_001DE6F8, 4");
extern s32 boss_run_dust_count;
__asm__(".extern D_L09_001DE6FC, 4");
extern f32 boss_walk_dust_size_min;
__asm__(".extern D_L09_001DE700, 4");
extern f32 boss_run_dust_size_min;
__asm__(".extern D_L09_001DE704, 4");
extern f32 boss_walk_dust_size_max;
__asm__(".extern D_L09_001DE708, 4");
extern f32 boss_run_dust_size_max;
__asm__(".extern D_L09_001DE70C, 4");
extern f32 boss_walk_dust_speed_min;
__asm__(".extern D_L09_001DE710, 4");
extern f32 boss_walk_dust_speed_max;
__asm__(".extern D_L09_001DE718, 4");
extern s32 boss_step_dust_color;
__asm__(".extern D_L09_001DE720, 4");
extern BossStepDustTextures particle_texture_lists_tyhrranosis;
extern BossStepCameraShake camera_transform_tyhrranosis;

/* When the animation passes either of the two footfall frames, throws particles from joint 0x34
   or 0x35 (probably dust under a foot). The flag picks the second set of tunables and adds a
   camera shake. */
void boss_footstep_dust(u8 *boss, s32 heavy, f32 first_frame, f32 second_frame) {
    f32 velocity[4];
    f32 position[4];
    s32 first_foot = 0;
    s32 footfall;
    s32 count, i, n;
    f32 lo, hi, sx, sy, a, b, size;
    BossStepDustParticle *s;

    if (anim_frame_reached(boss, (first_frame * 5.0f + 2.0f) / 6.0f)) {
        footfall = 1;
        first_foot = 1;
    } else {
        footfall = anim_frame_reached(boss, (second_frame * 5.0f + 2.0f) / 6.0f) != 0;
    }
    if (footfall) {
        count = heavy ? boss_run_dust_count : boss_walk_dust_count;
        lo = heavy ? boss_run_dust_size_min : boss_walk_dust_size_min;
        hi = heavy ? boss_run_dust_size_max : boss_walk_dust_size_max;
        sx = heavy ? boss_run_dust_size_min : boss_walk_dust_speed_min;
        sy = heavy ? boss_run_dust_size_max : boss_walk_dust_speed_max;
        for (i = 0; i < count; i++) {
            size = rand_range(lo, hi) * 210000.0f;
            a = sx * 0.020000001f;
            b = sy * 0.020000001f;
            velocity[0] = rand_range_signed(a, b);
            velocity[1] = rand_range_signed(a, b);
            velocity[2] = rand_range(0.25f, 0.8f) * 0.020000001f;
            moby_point_position(boss, first_foot ? 0x34 : 0x35, position);
            position[0] += rand_range_signed(0.0f, 0.6f);
            position[1] += rand_range_signed(0.0f, 0.6f);
            position[2] += rand_range_signed(0.0f, 0.2f);
            n = (rand_int(0x23, 0x78) * 5 + 2) / 6;
            s = (BossStepDustParticle *)particle_spawn_flame(position, velocity, n, boss_step_dust_color, rand_below(2) ? 1 : -1, 50, 0, size, size, 0.0f, 0);
            if (s) {
                s->b2 = *particle_texture_lists_tyhrranosis.p5C;
                s->b3 = 0x44;
            }
        }
        if (heavy) {
            camera_transform_tyhrranosis.f20 = boss_step_shake_strength;
            camera_transform_tyhrranosis.i2C = 0;
            camera_transform_tyhrranosis.i28 = (boss_step_shake_ticks * 5 + 2) / 6;
        }
    }
}
/* localdecomp:end func_L09_003BFC90 */
