#include "common.h"

/* localdecomp:start func_L01_003586F8 */
#include "vu0.h"

typedef struct {
    u8 pad[0x16C];
    u8 *tbl;
} T_357B20;

extern u8 D_L01_001E29C0[];
extern u8 D_0014263F[];
extern u8 D_L01_002C5600[];
extern T_357B20 D_L01_00221098;
extern f32 func_0038D160(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Throws three embers from position, fanned around the bearing towards the camera, with a
   texture picked by the Plasma Whip's level. */
void func_L01_003586F8(f32 *position) {
    f32 to_camera[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 camera_yaw;
    f32 speed;
    f32 elevation;
    f32 yaw;
    s32 n;
    s32 life;
    s32 i;
    s32 color_index;
    s32 level;
    u8 *weapon_row;
    f32 size;
    u8 *ember;

    vec_sub_ab(to_camera, D_L01_001E29C0, position);
    camera_yaw = func_0038D160(to_camera[0], to_camera[1]);
    color_index = 0;
    weapon_row = D_L01_002C5600 + D_0014263F[0] * 0xF0;
    level = weapon_row[1];
    if (level != 0 && level != 1) {
        if (level == 2 || level == 3) {
            color_index = 1;
        } else {
            color_index = level >= 4;
        }
    }
    for (i = 0; i < 3; i++) {
        speed = func_003824E0(0.1f, 3.5f);
        life = (func_00382498(7, 15) * 5 + 2) / 6;
        n = func_L01_00443A18(1.0f, 2.0f);
        size = func_003824E0(0.01f, 0.1f) * 210000.0f;
        elevation = func_003824E0(0.0f, 1.3962634f);
        yaw = func_0038DAB8(camera_yaw, func_L01_00443A18(0.0f, 1.3962634f));
        func_00382760(velocity, 0.020000001f * speed, yaw, elevation);
        pos[0] = position[0] + func_L01_00443A18(0.0f, 0.3f);
        pos[1] = position[1] + func_L01_00443A18(0.0f, 0.3f);
        pos[2] = position[2] + func_L01_00443A18(0.0f, 0.3f);
        ember = func_L01_0046A610(pos, velocity, life, 0x7F, 0x7F7F7F, n, size, 500.0f, 1.0f, 0.0f, 2.0f);
        if (ember != 0) {
            ember[2] = D_L01_00221098.tbl[color_index];
        }
    }
}
/* localdecomp:end func_L01_003586F8 */
