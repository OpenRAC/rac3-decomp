#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/veldin_records.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L01_0040B040 */
extern struct GameCameraMp game_camera_us;
extern void moby_point_position_us(void *, s32, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct MobyPointDarkParticle *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 rand_int_us(s32, s32);

/* Spawns one smoke particle at a joint of the object, with a random offset within the radius and a
 * velocity pointed roughly away from the hero, with random speed, tilt and life. */
void moby_point_dark_smoke_us(struct Moby *object, int joint, int unused, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    struct MobyPointDarkParticle *particle;
    struct MobyPointDarkRecord *data;

    moby_point_position_us(object, joint, initial);
    heading = fast_atan2_us(game_camera_us.x - object->position.x,
                            game_camera_us.y - object->position.y);
    point[0] = initial[0] + rand_range_signed_us(0, radius);
    point[1] = initial[1] + rand_range_signed_us(0, radius);
    point[2] = initial[2] + rand_range_signed_us(0, radius);
    speed = rand_range_us(radius * 0.5f * 0.016666668f, radius * 1.3f * 0.016666668f);
    tilt = rand_range_signed_us(0.6981317f, 0.87266463f);
    yaw = angle_add_us(heading, rand_range_signed_us(0, 1.5707964f));
    dir_from_angles_us(velocity, speed, yaw, tilt);
    velocity[2] += rand_range_us(0.9f, 1.7f) * 0.016666668f;
    particle = particle_spawn_smoke_us(0, 1.0f, 1.01f, radius * 1.4f * 210000.0f,
                                 point, -1, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->unk_03 = 0x44;
        particle->unk_0A = rand_int_us(40, 70);
        particle->unk_09 = 100;
        data = (u8 *)particle + 0x20;
        data->unk_1C = rand_int_us(1, 10);
        data->unk_04 = 3;
        data->unk_0A = 0x7F;
        data->unk_0B = particle->unk_0A;
    }
}
/* localdecomp:end func_L01_0040B040 */
