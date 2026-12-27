#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `projectile_1c33_emit_trail`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
#include "vu0.h"

/* localdecomp:start func_L05_003C71F0 */
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 D_L05_001E2700_003C71F0;
__asm__(".extern D_L05_001DEDA8, 8");
extern u8 projectile_1c33_trail_particle_spec_us[8];
__asm__(".extern D_L05_001DEDC0, 4");
extern s32 projectile_1c33_trail_particle_count_us;
__asm__(".extern D_L05_001DEDC4, 4");
extern f32 projectile_1c33_trail_position_jitter_us;
__asm__(".extern D_L05_001DEDC8, 4");
extern f32 projectile_1c33_trail_side_speed_min_us;
__asm__(".extern D_L05_001DEDCC, 4");
extern f32 projectile_1c33_trail_side_speed_max_us;
__asm__(".extern D_L05_001DEDD0, 4");
extern f32 projectile_1c33_trail_z_speed_min_us;
__asm__(".extern D_L05_001DEDD4, 4");
extern f32 projectile_1c33_trail_z_speed_max_us;
__asm__(".extern D_L05_001DEDD8, 4");
extern f32 projectile_1c33_trail_height_offset_us;
__asm__(".extern D_L05_001DEDDC, 4");
extern f32 projectile_1c33_trail_camera_pull_us;

/* Spawns a random number of particles (global count) near the given point, nudged toward a fixed
 * target in the plane, each with a small random velocity, using a global particle template and a
 * random flag. */
void projectile_1c33_emit_trail_us(vu0_v4 *a0) {
    vu0_v4 r;
    vu0_v4 p;
    vu0_v4 d;
    s32 i;

    *(vu0_q *)&r = 0;
    p = *a0;
    p.w = 0.0f;
    p.z += projectile_1c33_trail_height_offset_us;
    vec_sub_ab(&d, &D_L05_001E2700_003C71F0, &p);
    d.z = 0.0f;
    vec_set_length_us(&d, &d, projectile_1c33_trail_camera_pull_us);
    vec_add_ab(&p, &p, &d);
    for (i = 0; i < projectile_1c33_trail_particle_count_us; i++) {
        vec_jitter_us(&p, projectile_1c33_trail_position_jitter_us);
        r.x = rand_range_us(projectile_1c33_trail_side_speed_min_us, projectile_1c33_trail_side_speed_max_us) * 0.0166666675f;
        r.y = rand_range_us(projectile_1c33_trail_side_speed_min_us, projectile_1c33_trail_side_speed_max_us) * 0.0166666675f;
        r.z = rand_range_us(projectile_1c33_trail_z_speed_min_us, projectile_1c33_trail_z_speed_max_us) * 0.0166666675f;
        particle_spawn_type_56(&p, &r, projectile_1c33_trail_particle_spec_us, rand_below_us(2), 1);
    }
}
/* localdecomp:end func_L05_003C71F0 */
