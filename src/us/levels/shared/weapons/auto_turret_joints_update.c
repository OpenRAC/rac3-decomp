#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_003E06C0 */
extern f32 D_L04_001DF08C;
extern f32 auto_turret_yaw_joint_gain_us;
extern f32 auto_turret_yaw_joint_damping_us;
extern f32 auto_turret_pitch_joint_gain_us;
__asm__(".extern D_L04_001DF08C, 4");
__asm__(".extern D_L04_001DF090, 4");
__asm__(".extern D_L04_001DF094, 4");
__asm__(".extern D_L04_001DF098, 4");

extern f32 angle_sub_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Drives three joint layers of the moby with joint_layer_drive, using angle_sub of the moby's angle
 * and values from its state block (one at 0.35 scale). */
void auto_turret_joints_update_us(struct Moby *o, struct AutoTurretJointsVars *p) {
    f32 r;
    f32 r2;
    f32 r3;
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;

    r = angle_sub_us(p->angle, o->rotation.z);
    x = D_L04_001DF08C;
    y = auto_turret_yaw_joint_gain_us;
    p->yaw_offset = r;
    joint_layer_drive(o, p->layer, 0, x, y);
    r2 = p->unk_68;
    x = auto_turret_yaw_joint_damping_us;
    y = auto_turret_pitch_joint_gain_us;
    p->unk_150 = r2;
    joint_layer_drive(o, p->layer2, 2, x, y);
    r3 = p->unk_68 * 0.35f;
    x2 = auto_turret_yaw_joint_damping_us;
    y2 = auto_turret_pitch_joint_gain_us;
    p->unk_1D0 = r3;
    joint_layer_drive(o, p->layer3, 3, x2, y2);
}
/* localdecomp:end func_L04_003E06C0 */
