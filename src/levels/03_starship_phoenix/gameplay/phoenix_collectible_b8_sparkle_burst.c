#include "common.h"
#include "vu0.h"

typedef struct { f32 x, y, z, w; } V4_003B5710;

/* localdecomp:start func_L03_003C7C48 */
extern u8 D_L03_001E2440[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046B458(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);

/* Throws count pairs of yellow sparkles from a point, each pair flying within 60 degrees of the
   horizontal direction towards the camera with some upward speed, the two spinning opposite
   ways. Each round also moves the caller's point randomly by up to 0.15 on every axis. */
void func_L03_003C7C48(f32 *center, s32 count) {
    f32 velocity[4], origin[4];
    V4_003B5710 to_camera;
    V4_003B5710 up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, speed_scale;
    s32 spin;
    s32 i;
    u8 *particle;
    vec_sub_ab(&to_camera, D_L03_001E2440, center);
    func_0038CF68(camera_offset, &to_camera, 0.3f);
    to_camera.z = 0;
    up_axis.x = 0;
    up_axis.y = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    speed_scale = 0.020000001f;
    zero = to_camera.z;
    for (; i < count; i++) {
        size = func_003824E0(0.5f, 2.0f);
        spin = func_00382468(2);
        if (!spin) spin--;
        angle = func_003824E0(-1.0471976f, 1.0471976f);
        func_0038D890(velocity, &to_camera, &up_axis, angle);
        func_0038CF68(velocity, velocity, func_003824E0(0.05f, 3.0f) * speed_scale);
        velocity[2] = func_003824E0(1.0f, 5.0f) * speed_scale;
        vec_add_ab(origin, center, camera_offset);
        center[0] += func_L01_00443A18(zero, 0.15f);
        center[1] += func_L01_00443A18(zero, 0.15f);
        center[2] += func_L01_00443A18(zero, 0.15f);
        particle = func_L01_0046B458(origin, size * 0.1f, 0x32, size, 0.0028800003f, 0xDD10FFFF, 0, spin, velocity, 0);
        if (particle) particle[9] = 0x74;
        particle = func_L01_0046B458(origin, size * 0.07f, 0x32, size * 0.7f, 0.0028800003f, 0xDD10FFFF, 1, -spin, velocity, 0);
        if (particle) particle[9] = 0x74;
    }
    }
}
/* localdecomp:end func_L03_003C7C48 */
