#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L04_003E06C0 */
extern f32 D_L04_001DF08C;
extern f32 auto_turret_yaw_joint_gain_us;
extern f32 auto_turret_yaw_joint_damping_us;
extern f32 auto_turret_pitch_joint_gain_us;
__asm__(".extern D_L04_001DF08C, 4");
__asm__(".extern D_L04_001DF090, 4");
__asm__(".extern D_L04_001DF094, 4");
__asm__(".extern D_L04_001DF098, 4");

extern f32 func_003893C8(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Drives three joint layers of the moby with joint_layer_drive, using angle_sub of the moby's angle
 * and values from its state block (one at 0.35 scale). */
void auto_turret_joints_update(u8 *o, u8 *p) {
    f32 r;
    f32 r2;
    f32 r3;
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;

    r = func_003893C8(*(f32 *)(p + 0x64), *(f32 *)(o + 0xF8));
    x = D_L04_001DF08C;
    y = auto_turret_yaw_joint_gain_us;
    *(f32 *)(p + 0xD8) = r;
    joint_layer_drive(o, p + 0x70, 0, x, y);
    r2 = *(f32 *)(p + 0x68);
    x = auto_turret_yaw_joint_damping_us;
    y = auto_turret_pitch_joint_gain_us;
    *(f32 *)(p + 0x150) = r2;
    joint_layer_drive(o, p + 0xF0, 2, x, y);
    r3 = *(f32 *)(p + 0x68) * 0.35f;
    x2 = auto_turret_yaw_joint_damping_us;
    y2 = auto_turret_pitch_joint_gain_us;
    *(f32 *)(p + 0x1D0) = r3;
    joint_layer_drive(o, p + 0x170, 3, x2, y2);
}
/* localdecomp:end func_L04_003E06C0 */
