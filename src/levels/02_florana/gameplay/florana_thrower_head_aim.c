#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"
/* localdecomp:start func_L02_00350200 */
#include "vu0.h"

extern u8 hero_pickup_point[];
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns the enemy's head and torso joints. With `aim` set, the yaw and pitch toward the hero's
   aim point (clamped to 90 and 30 degrees) are written to pvars first; the joint spring is
   stepped either way. */
void florana_thrower_head_aim(struct Moby *moby, s32 aim)
{
    struct FloranaThrowerHeadAimVars *pvars;
    vu0_v4 target;
    vu0_v4 eye;
    vu0_v4 to_target;
    f32 yaw;
    f32 pitch;
    f32 gain;
    f32 damping;

    pvars = moby->pvar;
    gain = 0.04f;
    damping = 0.3f;
    *(vu0_q *)&target = *(vu0_q *)hero_pickup_point;
    if (aim) {
        eye = moby->position;
        eye.z += 2.0f;
        vec_sub_ab(&to_target, &target, &eye);
        yaw = angle_sub(fast_atan2(to_target.x, to_target.y), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy(&to_target), to_target.z);
        if (yaw > 1.5707964f) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (pitch > 0.5235988f) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        pvars->pitch = pitch;
        pvars->unk_2A8 = yaw * 0.6f;
        pvars->layer.target.z = yaw * 0.4f;
    }
    joint_layer_drive(moby, &pvars->layer, 3, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L02_00350200 */
