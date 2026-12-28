#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/veldin_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/globals_network.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_0040B040 */
extern struct GameCameraMp game_camera_us;
extern void moby_point_position_us(void *, s32, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct Particle *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 rand_int_us(s32, s32);

/* Spawns one smoke particle at a joint of the object, with a random offset within the radius and a
 * velocity pointed roughly away from the hero, with random speed, tilt and life. */
void moby_point_dark_smoke_us(struct Moby *object, int joint, int unused, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    struct Particle *particle;
    SmokeData *data;

    moby_point_position_us(object, joint, initial);
    heading = fast_atan2_us(game_camera_us.x - object->position.x,
                            game_camera_us.y - object->position.y);
    point[0] = initial[0] + rand_range_signed_us(0, radius);
    point[1] = initial[1] + rand_range_signed_us(0, radius);
    point[2] = initial[2] + rand_range_signed_us(0, radius);
    speed = rand_range_us(radius * 0.5f * NTSC_FRAME_TIME, radius * 1.3f * NTSC_FRAME_TIME);
    tilt = rand_range_signed_us(DEG_TO_RAD(40.0f), DEG_TO_RAD(50.0f));
    yaw = angle_add_us(heading, rand_range_signed_us(0, DEG_TO_RAD(90.0f)));
    dir_from_angles_us(velocity, speed, yaw, tilt);
    velocity[2] += rand_range_us(0.9f, 1.7f) * NTSC_FRAME_TIME;
    particle = particle_spawn_smoke_us(0, 1.0f, 1.01f, radius * 1.4f * 210000.0f,
                                 point, -1, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->blend = 0x44;
        particle->timer = rand_int_us(40, 70);
        particle->draw_range = 100;
        data = &particle->data.smoke;
        data->drift.w = rand_int_us(1, 10);
        data->state = 3;
        data->alpha = 0x7F;
        data->fade_frames = particle->timer;
    }
}
/* localdecomp:end func_L01_0040B040 */
