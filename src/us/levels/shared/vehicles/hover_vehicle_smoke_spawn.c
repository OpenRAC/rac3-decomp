#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/particle.h"


/* localdecomp:start func_L09_003C5730 */
extern CameraEyeView D_L09_001E2A40;
extern void moby_point_position_us(void *, int, void *);
extern float fast_atan2_us(float, float);
extern float rand_range_signed_us(float, float);
extern float rand_range_us(float, float);
extern float angle_add_us(float, float);
extern void dir_from_angles_us(void *, float, float, float);
extern struct Particle *particle_spawn_smoke_us(float, float, float, float,
                                    void *, int, void *, int, int);
extern int rand_int_us(int, int);

/* Spawns a smoke particle near a moby joint point with random offset, speed and tilt, heading away
 * from the hero, and sets its type, lifetime and size fields. */
void hover_vehicle_smoke_puff_us(struct Moby *object, int a1, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    struct Particle *particle;
    SmokeData *data;
    int one = 1;
    int r;
    moby_point_position_us(object, a1, initial);
    heading = fast_atan2_us(D_L09_001E2A40.position.x - object->position.x,
                            D_L09_001E2A40.position.y - object->position.y);
    point[0] = initial[0] + rand_range_signed_us(0, radius);
    point[1] = initial[1] + rand_range_signed_us(0, radius);
    point[2] = initial[2] + rand_range_signed_us(0, radius);
    if (joint != 0) {
        speed = rand_range_us(radius * NTSC_FRAME_TIME, radius * 2 * NTSC_FRAME_TIME);
        tilt = rand_range_signed_us(0, DEG_TO_RAD(80.0f));
    } else {
        speed = rand_range_us(radius * 2 * NTSC_FRAME_TIME, radius * 4.0f * NTSC_FRAME_TIME);
        tilt = rand_range_signed_us(DEG_TO_RAD(40.0f), DEG_TO_RAD(50.0f));
    }
    yaw = angle_add_us(heading, rand_range_signed_us(0, DEG_TO_RAD(90.0f)));
    dir_from_angles_us(velocity, speed, yaw, tilt);
    particle = particle_spawn_smoke_us(0, 1.0f, 1.01f, radius * 210000.0f,
                             point, -one, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->blend = 0x44;
        particle->timer = rand_int_us(40, 70);
        particle->draw_range = 0x64;
        data = &particle->data.smoke;
        r = rand_int_us(1, 10);
        data->state = 3;
        data->alpha = 0x7F;
        data->drift.w = r;
        data->fade_frames = particle->timer;
    }
}
/* localdecomp:end func_L09_003C5730 */
