#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x140];
    f32 position[4];
} SmokeCameraView;

extern SmokeCameraView game_camera_us;
extern void func_003BDA38(void *, s32, void *);
extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 func_0037E208(s32, s32);
/* localdecomp:start func_L01_0040B290 */
extern void func_003BDA38(void *, s32, void *);
extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern s32 func_0037E208(s32, s32);

/* Spawns one smoke particle at a joint of the moby, jittered by radius, with a velocity aimed
 * roughly toward the hero plus a random upward kick, and sets its life and fade fields. */
void moby_point_light_smoke_us(u8 *object, s32 joint, f32 radius) {
    f32 initial[4], point[4], velocity[4];
    f32 heading, speed, tilt, yaw;
    u8 *particle;
    u8 *data;

    func_003BDA38(object, joint, initial);
    heading = func_00388A28(game_camera_us.position[0] - *(f32 *)(object + 0x10),
                            game_camera_us.position[1] - *(f32 *)(object + 0x14));
    point[0] = initial[0] + rand_range_signed(0, radius);
    point[1] = initial[1] + rand_range_signed(0, radius);
    point[2] = initial[2] + rand_range_signed(0, radius);
    speed = func_0037E250(radius * 0.5f * 0.016666668f, radius * 0.016666668f);
    tilt = rand_range_signed(0, 1.3962633609771729f);
    yaw = func_00389380(heading, rand_range_signed(0, 1.5707963705062866f));
    func_0037E4B8(velocity, speed, yaw, tilt);
    velocity[2] += func_0037E250(0.7f, 1.2f) * 0.016666668f;
    particle = particle_spawn_smoke_us(0, 1.0f, 1.01f, radius * 210000.0f,
                                 point, -1, velocity, 0x3582B5BD, 0);
    if (particle != 0) {
        particle[3] = 0x48;
        *(s16 *)(particle + 0xA) = func_0037E208(0x46, 0x82);
        particle[9] = 100;
        data = particle + 0x20;
        *(f32 *)(data + 0x1C) = func_0037E208(1, 10);
        *(s32 *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = particle[0xA];
    }
}
/* localdecomp:end func_L01_0040B290 */
