#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_00351D10 */
#include "vu0.h"
/* log:
 * - straight transcription, j-form vu0.h helpers, ps2as + .extern hints: 94 diff (if/else with two calls)
 * - k loaded before the if, one call after it: 98-202 diff (sched / default+override)
 * - the call and the vadd that follows written out in both arms: gcc cross-jumps [call, vadd]: MATCH
 *   (needs --flags=-mvu0-use-vf0-vf2 --as ps2as)
 */
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern s32 rand_int(s32, s32);
extern void particle_spawn_ash_flake(void *, void *, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_packed_frames(void *, void *, void *, s32, s32, u8, u8, u8, f32, s32, s32);
extern vu0_v4 D_L30_001E2110[];
extern f32 vidcomic_flame_trail_puff_rise_speed;
extern f32 vidcomic_flame_trail_puff_y_offset;
extern f32 D_L30_001DDA00;
extern f32 vidcomic_flame_flake_jitter;
extern s32 vidcomic_flame_flake_life_min;
extern s32 vidcomic_flame_flake_life_max;
extern f32 vidcomic_flame_nozzle_spray_speed_scale;
extern f32 vidcomic_flame_nozzle_spray_side_speed;
extern u8 vidcomic_flame_nozzle_spray_enabled;
extern s32 vidcomic_flame_nozzle_spray_life;
extern f32 D_L30_001DDA04;
extern u8 D_L30_001DDA14;

__asm__(".extern D_L30_001DD96C, 4");
__asm__(".extern D_L30_001DD970, 4");
__asm__(".extern D_L30_001DDA00, 4");
__asm__(".extern D_L30_001DD9DC, 4");
__asm__(".extern D_L30_001DD95C, 4");
__asm__(".extern D_L30_001DD958, 4");
__asm__(".extern D_L30_001DDA08, 4");
__asm__(".extern D_L30_001DDA0C, 4");
__asm__(".extern D_L30_001DD978, 1");
__asm__(".extern D_L30_001DDA10, 4");
__asm__(".extern D_L30_001DDA04, 4");
__asm__(".extern D_L30_001DDA14, 1");

/* Emits the puffs and sparks at the flamethrower's nozzle from a spawn position and a flame
   velocity, offset to a random side. */
void vidcomic_flamethrower_nozzle_effects(void *moby, void *position, void *velocity) {
    vu0_v4 c;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 e;
    vu0_v4 d;
    f32 s;
    u8 *p;
    s32 blend;
    u8 alpha;

    vec_scale(&a, velocity, rand_range(2.0f, 3.0f));
    a.z += vidcomic_flame_trail_puff_rise_speed;
    vec_scale(&b, &D_L30_001E2110[1], -0.3f);
    vec_add_ab(&c, &b, position);
    c.y += vidcomic_flame_trail_puff_y_offset;
    vec_scale(&b, &D_L30_001E2110[1], D_L30_001DDA00);
    vec_add_ba(&a, &b, &a);
    vec_jitter(&a, vidcomic_flame_flake_jitter);
    particle_spawn_ash_flake(&c, &a, rand_int(vidcomic_flame_flake_life_min, vidcomic_flame_flake_life_max));
    vec_scale(&d, &D_L30_001E2110[1], -0.2f);
    vec_add_ba(&c, &d, position);
    b = *(vu0_v4 *)velocity;
    vec_scale(&e, velocity, vidcomic_flame_nozzle_spray_speed_scale);
    vec_scale(&d, &D_L30_001E2110[0], rand_range(1.2f, 2.0f));
    vec_add_ba(&e, &d, &e);
    vec_scale(&d, &D_L30_001E2110[1], 0.15f);
    vec_add_ab(&b, &d, &b);
    if (rand_below(2)) {
        s = 103.0f;
        vec_scale(&d, &D_L30_001E2110[0], vidcomic_flame_nozzle_spray_side_speed);
        vec_add_ab(&b, &d, &b);
    } else {
        s = 110.0f;
        vec_scale(&d, &D_L30_001E2110[0], -vidcomic_flame_nozzle_spray_side_speed);
        vec_add_ab(&b, &d, &b);
    }
    if (vidcomic_flame_nozzle_spray_enabled) {
        blend = rand_below(2) ? 0x48 : 0x44;
        alpha = (s32)(rand_range(0.05f, 0.15f) * 128.0f);
        p = particle_spawn_packed_frames(&c, &b, &e, blend, (vidcomic_flame_nozzle_spray_life * 5 + 2) / 6, alpha,
                          (s32)(rand_range(0.7f, 1.3f) * 128.0f), (s32)s,
                          D_L30_001DDA04 * 0.0200000014f, D_L30_001DDA14, 1);
        if (p != 0) {
            p[3] = rand_below(2) ? 0x44 : 0x48;
        }
    }
}
/* localdecomp:end func_L30_00351D10 */
