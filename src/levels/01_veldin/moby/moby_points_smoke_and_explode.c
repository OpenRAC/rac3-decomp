#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x140];
    f32 position[4];
} SmokeCameraView;

/* localdecomp:start func_L01_0040D338 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern s32 D_001DFB40;
extern void explosion_spawn(V4 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00443948(s32 a);
extern f32 func_004439C0(f32 a, f32 b);
extern void func_0043A778(void *a, s32 b, V4 *c);
extern void moby_point_dark_smoke(char *object, int joint, float radius);
extern void moby_point_light_smoke(u8 *object, s32 joint, f32 radius);

/* For each listed point, with even odds, adds a dark smoke puff and a brighter one scaled by sc;
   every 80 frames it also sets off an explosion at one of those points chosen at random. */
void moby_points_smoke_and_explode(void *moby, s32 point_count, s32 *points, f32 scale) {
    V4 position;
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
extern SmokeCameraView game_camera;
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
void moby_point_dark_smoke(char *object, int point_index, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    u8 *particle;
    u8 *data;

    moby_point_position(object, point_index, initial);
    heading = fast_atan2(game_camera.position[0] - *(f32 *)(object + 0x10),
                            game_camera.position[1] - *(f32 *)(object + 0x14));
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
        particle[3] = 0x44;
        *(s16 *)(particle + 0xA) = (rand_int(40, 70) * 5 + 2) / 6;
        particle[9] = 100;
        data = particle + 0x20;
        *(f32 *)(data + 0x1C) = (rand_int(1, 10) * 5 + 2) / 6;
        *(s32 *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = particle[0xA];
    }
}
/* localdecomp:end func_L01_0040D510 */

/* localdecomp:start func_L01_0040D790 */
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 rand_int(s32, s32);

/* Spawns one light-colored smoke particle with blend mode 0x48 near the moby's point, jittered
   by up to radius and drifting upward; companion of the dark puff above. */
void moby_point_light_smoke(u8 *object, s32 point_index, f32 radius) {
    f32 initial[4], point[4], velocity[4];
    f32 heading, speed, tilt, yaw;
    u8 *particle;
    u8 *data;

    moby_point_position(object, point_index, initial);
    heading = fast_atan2(game_camera.position[0] - *(f32 *)(object + 0x10),
                            game_camera.position[1] - *(f32 *)(object + 0x14));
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
        particle[3] = 0x48;
        *(s16 *)(particle + 0xA) = (rand_int(0x46, 0x82) * 5 + 2) / 6;
        particle[9] = 100;
        data = particle + 0x20;
        *(f32 *)(data + 0x1C) = (rand_int(1, 10) * 5 + 2) / 6;
        *(s32 *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = particle[0xA];
    }
}
/* localdecomp:end func_L01_0040D790 */
