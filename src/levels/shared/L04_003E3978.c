#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E3978 */
extern f32 func_L01_004395E0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern u8 D_001A4BE0[];

/* Places the scripted camera 5 units from the hero and 1 up, facing back at him. The angle
   around him sweeps from -20 to +20 degrees of his heading, and the pitch tilts, as the moby's
   animation runs from frame 0 to 170. */
void func_L04_003E3978(u8 *moby) {
    vu0_v4 camera_pos;
    vu0_v4 camera_angles;
    f32 progress;
    f32 frame;
    f32 yaw;
    u8 *hero_data;

    if (moby[0x42] == 1) {
        frame = func_L01_004395E0(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    hero_data = D_001A4BE0;
    yaw = func_0038DAB8(progress * 0.69813168f - 0.34906584f, *(f32 *)(hero_data + 0x98));
    camera_pos.x = func_0038D098(yaw) * 5.0f;
    camera_pos.y = func_0038D0B0(yaw) * 5.0f;
    camera_pos.z = 0.0f;
    vec_add_ba(&camera_pos, &camera_pos, hero_data + 0x80);
    camera_pos.z += 1.0f;
    qzero(&camera_angles);
    camera_angles.z = func_0038DAB8(yaw, 3.1415927f);
    camera_angles.y = progress * -0.17f;
    func_L01_003EB350(0, &camera_pos);
    func_L01_003EB3C0(0, &camera_angles);
}
/* localdecomp:end func_L04_003E3978 */
