#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/hero.h"


/* localdecomp:start func_L09_003C5730 */
extern CameraEyeView D_L09_001E2A40;
extern void moby_point_position_us(void *, int, void *);
extern float fast_atan2_us(float, float);
extern float rand_range_signed_us(float, float);
extern float rand_range_us(float, float);
extern float angle_add_us(float, float);
extern void dir_from_angles_us(void *, float, float, float);
extern unsigned char *particle_spawn_smoke_us(float, float, float, float,
                                    void *, int, void *, int, int);
extern int rand_int_us(int, int);

/* Spawns a smoke particle near a moby joint point with random offset, speed and tilt, heading away
 * from the hero, and sets its type, lifetime and size fields. */
void hover_vehicle_smoke_puff_us(struct Moby *object, int a1, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    struct HoverVehicleSmokeParticle *particle;
    struct HoverVehicleSmokeParticleData *data;
    int one = 1;
    int r;
    moby_point_position_us(object, a1, initial);
    heading = fast_atan2_us(D_L09_001E2A40.position.x - object->position.x,
                            D_L09_001E2A40.position.y - object->position.y);
    point[0] = initial[0] + rand_range_signed_us(0, radius);
    point[1] = initial[1] + rand_range_signed_us(0, radius);
    point[2] = initial[2] + rand_range_signed_us(0, radius);
    if (joint != 0) {
        speed = rand_range_us(radius * 0.016666668f, radius * 2 * 0.016666668f);
        tilt = rand_range_signed_us(0, 1.3962634f);
    } else {
        speed = rand_range_us(radius * 2 * 0.016666668f, radius * 4.0f * 0.016666668f);
        tilt = rand_range_signed_us(0.69813168f, 0.87266463f);
    }
    yaw = angle_add_us(heading, rand_range_signed_us(0, 1.5707964f));
    dir_from_angles_us(velocity, speed, yaw, tilt);
    particle = particle_spawn_smoke_us(0, 1.0f, 1.01f, radius * 210000.0f,
                             point, -one, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->unk_03 = 0x44;
        particle->unk_0A = rand_int_us(40, 70);
        particle->unk_09 = 0x64;
        data = (u8 *)particle + 0x20;
        r = rand_int_us(1, 10);
        data->unk_04 = 3;
        data->unk_0A = 0x7F;
        data->unk_1C = r;
        data->unk_0B = particle->unk_0A;
    }
}
/* localdecomp:end func_L09_003C5730 */
