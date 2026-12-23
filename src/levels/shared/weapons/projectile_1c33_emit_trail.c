#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2680.h"
#include "vu0.h"

/* localdecomp:start func_L05_003C9318 */
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 view_position;
__asm__(".extern D_L05_001DED68, 8");
extern u8 projectile_1c33_trail_particle_spec[8];
__asm__(".extern D_L05_001DED80, 4");
extern s32 projectile_1c33_trail_particle_count;
__asm__(".extern D_L05_001DED84, 4");
extern f32 projectile_1c33_trail_position_jitter;
__asm__(".extern D_L05_001DED88, 4");
extern f32 projectile_1c33_trail_side_speed_min;
__asm__(".extern D_L05_001DED8C, 4");
extern f32 projectile_1c33_trail_side_speed_max;
__asm__(".extern D_L05_001DED90, 4");
extern f32 projectile_1c33_trail_z_speed_min;
__asm__(".extern D_L05_001DED94, 4");
extern f32 projectile_1c33_trail_z_speed_max;
__asm__(".extern D_L05_001DED98, 4");
extern f32 projectile_1c33_trail_height_offset;
__asm__(".extern D_L05_001DED9C, 4");
extern f32 projectile_1c33_trail_camera_pull;

/* Emits a few randomly jittered particles just above a position, shifted horizontally with
   respect to the camera. Count, spread and offsets come from tunables. */
void projectile_1c33_emit_trail(vu0_v4 *position) {
    vu0_v4 velocity;
    vu0_v4 origin;
    vu0_v4 to_camera;
    s32 i;

    *(vu0_q *)&velocity = 0;
    *(vu0_q *)&origin = *(vu0_q *)position;
    origin.w = 0.0f;
    origin.z += projectile_1c33_trail_height_offset;
    vec_sub_ab(&to_camera, &view_position, &origin);
    to_camera.z = 0.0f;
    vec_set_length(&to_camera, &to_camera, projectile_1c33_trail_camera_pull);
    vec_add_ab(&origin, &origin, &to_camera);
    for (i = 0; i < projectile_1c33_trail_particle_count; i++) {
        vec_jitter(&origin, projectile_1c33_trail_position_jitter);
        velocity.x = rand_range(projectile_1c33_trail_side_speed_min, projectile_1c33_trail_side_speed_max) * 0.020000001f;
        velocity.y = rand_range(projectile_1c33_trail_side_speed_min, projectile_1c33_trail_side_speed_max) * 0.020000001f;
        velocity.z = rand_range(projectile_1c33_trail_z_speed_min, projectile_1c33_trail_z_speed_max) * 0.020000001f;
        particle_spawn_type_56(&origin, &velocity, projectile_1c33_trail_particle_spec, rand_below(2), 1);
    }
}
/* localdecomp:end func_L05_003C9318 */
