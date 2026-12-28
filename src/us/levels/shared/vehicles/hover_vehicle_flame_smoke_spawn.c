#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/particle.h"


/* localdecomp:start func_L09_003C5978 */
extern CameraEyeView D_L09_001E2A40;
extern u8 *D_L09_00220204[];
extern void moby_point_position_us(void *, s32, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct Particle *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 rand_int_us(s32, s32);

/* Spawns a smoke particle with particle_spawn_smoke near a moby joint, scattered by the radius,
 * drifting away from a global target position, with random velocity, life and flags. */
void hover_vehicle_flame_puff_us(struct Moby *object, s32 joint, f32 radius) {
    f32 initial[4], point[4], velocity[4];
    f32 heading, speed, tilt, yaw;
    struct Particle *particle;
    SmokeData *data;

    moby_point_position_us(object, joint, initial);
    heading = fast_atan2_us(D_L09_001E2A40.position.x - object->position.x,
                            D_L09_001E2A40.position.y - object->position.y);
    point[0] = initial[0] + rand_range_signed_us(0, radius);
    point[1] = initial[1] + rand_range_signed_us(0, radius);
    point[2] = initial[2] + rand_range_signed_us(0, radius);
    speed = rand_range_us(radius * 0.5f * NTSC_FRAME_TIME, radius * NTSC_FRAME_TIME);
    tilt = rand_range_signed_us(0, DEG_TO_RAD(80.0f));
    yaw = angle_add_us(heading, rand_range_signed_us(0, DEG_TO_RAD(90.0f)));
    dir_from_angles_us(velocity, speed, yaw, tilt);
    particle = particle_spawn_smoke_us(0, 1.0f, 1.01f, radius * 210000.0f,
                                 point, -1, velocity, 0x306F6FAF, 0);
    if (particle != 0) {
        particle->blend = 0x48;
        particle->timer = rand_int_us(0x28, 0x46);
        particle->draw_range = 100;
        data = &particle->data.smoke;
        data->drift.w = rand_int_us(1, 10);
        data->state = 3;
        data->alpha = 0x7F;
        data->fade_frames = particle->timer;
        particle->texture = D_L09_00220204[0][0];
    }
}
/* localdecomp:end func_L09_003C5978 */
