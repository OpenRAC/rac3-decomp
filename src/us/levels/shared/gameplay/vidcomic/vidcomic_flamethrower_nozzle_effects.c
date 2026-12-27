#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L30_00350E00 */
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_ash_flake_us(void *, void *, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_packed_frames_us(void *, void *, void *, s32, s32, u8, u8, u8, f32, s32, s32);
extern vu0_v4 D_L30_001E2110_00350E00[];
extern f32 vidcomic_flame_trail_puff_rise_speed_us;
extern f32 vidcomic_flame_trail_puff_y_offset_us;
extern f32 D_L30_001DDA40;
extern f32 D_L30_001DDA1C_00350E00;
extern s32 vidcomic_flame_flake_life_min_us;
extern s32 vidcomic_flame_flake_life_max_us;
extern f32 vidcomic_flame_nozzle_spray_speed_scale_us;
extern f32 vidcomic_flame_nozzle_spray_side_speed_us;
extern u8 vidcomic_flame_nozzle_spray_enabled_us;
extern s32 vidcomic_flame_nozzle_spray_life_us;
extern f32 D_L30_001DDA44;
extern u8 D_L30_001DDA54;

__asm__(".extern D_L30_001DD9AC, 4");
__asm__(".extern D_L30_001DD9B0, 4");
__asm__(".extern D_L30_001DDA40, 4");
__asm__(".extern D_L30_001DDA1C_00350E00, 4");
__asm__(".extern D_L30_001DD99C, 4");
__asm__(".extern D_L30_001DD998, 4");
__asm__(".extern D_L30_001DDA48, 4");
__asm__(".extern D_L30_001DDA4C, 4");
__asm__(".extern D_L30_001DD9B8, 1");
__asm__(".extern D_L30_001DDA50, 4");
__asm__(".extern D_L30_001DDA44, 4");
__asm__(".extern D_L30_001DDA54, 1");

/* Emits the puffs and sparks at the flamethrower's nozzle from a spawn position and a flame
   velocity, offset to a random side. */
void vidcomic_flamethrower_nozzle_effects_us(void *a0, void *a1, void *a2) {
    vu0_v4 c;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 e;
    vu0_v4 d;
    f32 s;
    struct Particle *p;
    s32 col;
    u8 lo;

    vec_scale_us(&a, a2, rand_range_us(2.0f, 3.0f));
    a.z += vidcomic_flame_trail_puff_rise_speed_us;
    vec_scale_us(&b, &D_L30_001E2110_00350E00[1], -0.3f);
    vec_add_ab(&c, &b, a1);
    c.y += vidcomic_flame_trail_puff_y_offset_us;
    vec_scale_us(&b, &D_L30_001E2110_00350E00[1], D_L30_001DDA40);
    vec_add_ba(&a, &b, &a);
    vec_jitter_us(&a, D_L30_001DDA1C_00350E00);
    particle_spawn_ash_flake_us(&c, &a, rand_int_us(vidcomic_flame_flake_life_min_us, vidcomic_flame_flake_life_max_us));
    vec_scale_us(&d, &D_L30_001E2110_00350E00[1], -0.2f);
    vec_add_ba(&c, &d, a1);
    b = *(vu0_v4 *)a2;
    vec_scale_us(&e, a2, vidcomic_flame_nozzle_spray_speed_scale_us);
    vec_scale_us(&d, &D_L30_001E2110_00350E00[0], rand_range_us(1.2f, 2.0f));
    vec_add_ba(&e, &d, &e);
    vec_scale_us(&d, &D_L30_001E2110_00350E00[1], 0.15f);
    vec_add_ab(&b, &d, &b);
    if (rand_below_us(2)) {
        s = 103.0f;
        vec_scale_us(&d, &D_L30_001E2110_00350E00[0], vidcomic_flame_nozzle_spray_side_speed_us);
        vec_add_ab(&b, &d, &b);
    } else {
        s = 110.0f;
        vec_scale_us(&d, &D_L30_001E2110_00350E00[0], -vidcomic_flame_nozzle_spray_side_speed_us);
        vec_add_ab(&b, &d, &b);
    }
    if (vidcomic_flame_nozzle_spray_enabled_us) {
        col = rand_below_us(2) ? 0x48 : 0x44;
        lo = (s32)(rand_range_us(0.05f, 0.15f) * 128.0f);
        p = particle_spawn_packed_frames_us(&c, &b, &e, col, vidcomic_flame_nozzle_spray_life_us, lo,
                          (s32)(rand_range_us(0.7f, 1.3f) * 128.0f), (s32)s,
                          D_L30_001DDA44 * 0.0166666675f, D_L30_001DDA54, 1);
        if (p != 0) {
            p->blend = rand_below_us(2) ? 0x44 : 0x48;
        }
    }
}
/* localdecomp:end func_L30_00350E00 */
