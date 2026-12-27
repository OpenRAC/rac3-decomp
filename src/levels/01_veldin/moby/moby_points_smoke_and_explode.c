#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L01_0040D338 */
extern s32 D_001DFB40;
extern void explosion_spawn(vu0_v4 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00443948(s32 a);
extern f32 func_004439C0(f32 a, f32 b);
extern void func_0043A778(void *a, s32 b, vu0_v4 *c);
extern void moby_point_dark_smoke(struct Moby *object, int joint, float radius);
extern void moby_point_light_smoke(struct Moby *object, s32 joint, f32 radius);

/* For each listed point, with even odds, adds a dark smoke puff and a brighter one scaled by sc;
   every 80 frames it also sets off an explosion at one of those points chosen at random. */
void moby_points_smoke_and_explode(struct Moby *moby, s32 point_count, s32 *points, f32 scale) {
    vu0_v4 position;
    s32 i;
    if (point_count > 0) {
    for (i = 0; i < point_count; i++) {
        if (func_00443948(2) != 0) {
            moby_point_dark_smoke(moby, points[i], func_004439C0(0.5f, 0.89999998f) * scale);
            moby_point_light_smoke(moby, points[i], func_004439C0(0.5f, 0.69999999f) * scale);
        }
    }
    if (D_001DFB40 % 80 == 0) {
        func_0043A778(moby, points[func_00443948(point_count)], &position);
        explosion_spawn(&position, 0, 5, 0, 5, 10, 0, 0, 0.5f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
    }
    }
}
/* localdecomp:end func_L01_0040D338 */

/* localdecomp:start func_L01_0040D510 */
extern struct GameCameraMp game_camera;
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 rand_int(s32, s32);

/* Spawns one dark smoke particle near the moby's point, jittered by up to radius, drifting
   upward and sideways within 90 degrees either side of the direction towards the camera
   (probably). */
void moby_point_dark_smoke(struct Moby *object, int point_index, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    struct MobyPointDarkParticle *particle;
    struct MobyPointDarkRecord *data;

    moby_point_position(object, point_index, initial);
    heading = fast_atan2(game_camera.x - object->position.x,
                            game_camera.y - object->position.y);
    point[0] = initial[0] + rand_range_signed(0, radius);
    point[1] = initial[1] + rand_range_signed(0, radius);
    point[2] = initial[2] + rand_range_signed(0, radius);
    speed = rand_range(radius * 0.5f * 0.020000001f, radius * 1.3f * 0.020000001f);
    tilt = rand_range_signed(0.6981317f, 0.87266463f);
    yaw = angle_add(heading, rand_range_signed(0, 1.5707964f));
    dir_from_angles(velocity, speed, yaw, tilt);
    velocity[2] += rand_range(0.9f, 1.7f) * 0.020000001f;
    particle = particle_spawn_smoke(0, 1.0f, 1.01f, radius * 1.4f * 210000.0f,
                                 point, -1, velocity, 0x101010, 0);
    if (particle != 0) {
        particle->unk_03 = 0x44;
        particle->unk_0A = (rand_int(40, 70) * 5 + 2) / 6;
        particle->unk_09 = 100;
        data = (u8 *)particle + 0x20;
        data->unk_1C = (rand_int(1, 10) * 5 + 2) / 6;
        data->unk_04 = 3;
        data->unk_0A = 0x7F;
        data->unk_0B = particle->unk_0A;
    }
}
/* localdecomp:end func_L01_0040D510 */

/* localdecomp:start func_L01_0040D790 */

/* Spawns one light-colored smoke particle with blend mode 0x48 near the moby's point, jittered
   by up to radius and drifting upward; companion of the dark puff above. */
void moby_point_light_smoke(struct Moby *object, s32 point_index, f32 radius) {
    f32 initial[4], point[4], velocity[4];
    f32 heading, speed, tilt, yaw;
    struct MobyPointLightParticle *particle;
    struct MobyPointLightRecord *data;

    moby_point_position(object, point_index, initial);
    heading = fast_atan2(game_camera.x - object->position.x,
                            game_camera.y - object->position.y);
    point[0] = initial[0] + rand_range_signed(0, radius);
    point[1] = initial[1] + rand_range_signed(0, radius);
    point[2] = initial[2] + rand_range_signed(0, radius);
    speed = rand_range(radius * 0.5f * 0.02000000141561031f, radius * 0.02000000141561031f);
    tilt = rand_range_signed(0, 1.3962633609771729f);
    yaw = angle_add(heading, rand_range_signed(0, 1.5707963705062866f));
    dir_from_angles(velocity, speed, yaw, tilt);
    velocity[2] += rand_range(0.7f, 1.2f) * 0.02000000141561031f;
    particle = particle_spawn_smoke(0, 1.0f, 1.01f, radius * 210000.0f,
                                 point, -1, velocity, 0x3582B5BD, 0);
    if (particle != 0) {
        particle->unk_03 = 0x48;
        particle->unk_0A = (rand_int(0x46, 0x82) * 5 + 2) / 6;
        particle->unk_09 = 100;
        data = (u8 *)particle + 0x20;
        data->unk_1C = (rand_int(1, 10) * 5 + 2) / 6;
        data->unk_04 = 3;
        data->unk_0A = 0x7F;
        data->unk_0B = particle->unk_0A;
    }
}
/* localdecomp:end func_L01_0040D790 */
