#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l05_001e2700.h"

/* localdecomp:start func_L05_003CAE70 */
#include "vu0.h"

extern u8 camera_position[];
extern f32 fast_atan2(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Bursts 15 ember particles from a point, thrown in random directions on the side facing
   (probably) the camera. */
void tracer_impact_embers(f32 *position) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    f32 camera_yaw;
    f32 speed_factor;
    f32 pitch;
    f32 yaw;
    s32 life;
    s32 i;
    f32 size;

    vec_sub_ab(to_camera, camera_position, position);
    camera_yaw = fast_atan2(to_camera[0], to_camera[1]);
    for (i = 0; i < 15; i++) {
        speed_factor = rand_range(0.5f, 1.0f);
        life = rand_range_signed(1.0f, 2.0f);
        size = rand_range(0.05f, 0.2f) * 210000.0f;
        pitch = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
        dir_from_angles(velocity, 0.020000001f * speed_factor, yaw, pitch);
        start[0] = position[0] + rand_range_signed(0.0f, 0.1f);
        start[1] = position[1] + rand_range_signed(0.0f, 0.1f);
        start[2] = position[2] + rand_range_signed(0.0f, 0.1f);
        particle_spawn_ember(start, velocity, 25, 127, 0x7F7F7F, life, rand_range(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L05_003CAE70 */
