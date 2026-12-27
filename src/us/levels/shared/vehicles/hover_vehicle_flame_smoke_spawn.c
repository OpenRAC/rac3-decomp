#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/camera_types.h"
#include "structs/shared_vehicles_records.h"
#include "structs/moby.h"
#include "structs/hero.h"


/* localdecomp:start func_L09_003C5978 */
extern CameraEyeView D_L09_001E2A40;
extern u8 *D_L09_00220204[];
extern void moby_point_position_us(void *, s32, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct HoverVehicleFlameParticle *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 rand_int_us(s32, s32);

/* Spawns a smoke particle with particle_spawn_smoke near a moby joint, scattered by the radius,
 * drifting away from a global target position, with random velocity, life and flags. */
void hover_vehicle_flame_puff_us(struct Moby *object, s32 joint, f32 radius) {
    f32 initial[4], point[4], velocity[4];
    f32 heading, speed, tilt, yaw;
    struct HoverVehicleFlameParticle *particle;
    struct HoverVehicleFlameParticleData *data;

    moby_point_position_us(object, joint, initial);
    heading = fast_atan2_us(D_L09_001E2A40.position.x - object->position.x,
                            D_L09_001E2A40.position.y - object->position.y);
    point[0] = initial[0] + rand_range_signed_us(0, radius);
    point[1] = initial[1] + rand_range_signed_us(0, radius);
    point[2] = initial[2] + rand_range_signed_us(0, radius);
    speed = rand_range_us(radius * 0.5f * 0.016666668f, radius * 0.016666668f);
    tilt = rand_range_signed_us(0, 1.3962633609771729f);
    yaw = angle_add_us(heading, rand_range_signed_us(0, 1.5707963705062866f));
    dir_from_angles_us(velocity, speed, yaw, tilt);
    particle = particle_spawn_smoke_us(0, 1.0f, 1.01f, radius * 210000.0f,
                                 point, -1, velocity, 0x306F6FAF, 0);
    if (particle != 0) {
        particle->unk_03 = 0x48;
        particle->unk_0A = rand_int_us(0x28, 0x46);
        particle->unk_09 = 100;
        data = (u8 *)particle + 0x20;
        data->unk_1C = rand_int_us(1, 10);
        data->unk_04 = 3;
        data->unk_0A = 0x7F;
        data->unk_0B = particle->unk_0A;
        particle->unk_02 = D_L09_00220204[0][0];
    }
}
/* localdecomp:end func_L09_003C5978 */
