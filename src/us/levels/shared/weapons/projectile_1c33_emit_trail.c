#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_003C9318 (src/levels/shared/L05_003C9318.c): 0.02 -> 0.0166667 */
#include "vu0.h"

/* localdecomp:start func_L05_003C71F0 */
extern void func_00388830(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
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
void projectile_1c33_emit_trail(vu0_v4 *a0) {
    vu0_v4 r;
    vu0_v4 p;
    vu0_v4 d;
    s32 i;

    *(vu0_q *)&r = 0;
    *(vu0_q *)&p = *(vu0_q *)a0;
    p.w = 0.0f;
    p.z += projectile_1c33_trail_height_offset_us;
    vec_sub_ab(&d, &D_L05_001E2700_003C71F0, &p);
    d.z = 0.0f;
    func_00388830(&d, &d, projectile_1c33_trail_camera_pull_us);
    vec_add_ab(&p, &p, &d);
    for (i = 0; i < projectile_1c33_trail_particle_count_us; i++) {
        func_003BF6A8(&p, projectile_1c33_trail_position_jitter_us);
        r.x = func_0037E250(projectile_1c33_trail_side_speed_min_us, projectile_1c33_trail_side_speed_max_us) * 0.0166666675f;
        r.y = func_0037E250(projectile_1c33_trail_side_speed_min_us, projectile_1c33_trail_side_speed_max_us) * 0.0166666675f;
        r.z = func_0037E250(projectile_1c33_trail_z_speed_min_us, projectile_1c33_trail_z_speed_max_us) * 0.0166666675f;
        particle_spawn_type_56(&p, &r, projectile_1c33_trail_particle_spec_us, func_0037E1D8(2), 1);
    }
}
/* localdecomp:end func_L05_003C71F0 */
