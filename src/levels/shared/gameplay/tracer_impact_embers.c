#include "common.h"

/* localdecomp:start func_L05_003CAE70 */
#include "vu0.h"

extern u8 D_L05_001E2700[];
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Bursts 15 ember particles from a point, thrown in random directions on the side facing
   (probably) the camera. */
void func_L05_003CAE70(f32 *position) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    f32 camera_yaw;
    f32 speed_factor;
    f32 pitch;
    f32 yaw;
    s32 life;
    s32 i;
    f32 size;

    vec_sub_ab(to_camera, D_L05_001E2700, position);
    camera_yaw = func_0038D160(to_camera[0], to_camera[1]);
    for (i = 0; i < 15; i++) {
        speed_factor = func_003824E0(0.5f, 1.0f);
        life = func_L01_00443A18(1.0f, 2.0f);
        size = func_003824E0(0.05f, 0.2f) * 210000.0f;
        pitch = func_003824E0(0.0f, 1.3962634f);
        yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        func_00382760(velocity, 0.020000001f * speed_factor, yaw, pitch);
        start[0] = position[0] + func_L01_00443A18(0.0f, 0.1f);
        start[1] = position[1] + func_L01_00443A18(0.0f, 0.1f);
        start[2] = position[2] + func_L01_00443A18(0.0f, 0.1f);
        func_L01_0046A610(start, velocity, 25, 127, 0x7F7F7F, life, func_003824E0(0.05f, 0.2f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L05_003CAE70 */
