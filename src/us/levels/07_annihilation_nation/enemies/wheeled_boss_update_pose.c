#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B2DF8 */
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 cosine_ease_us(f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 math_soft_clamp(f32, f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);

/* Aims a moby's joints: computes a clamped turn angle toward a target (with a sway in state 7),
 * drives its joint layers with joint_layer_drive, and rotates one part with
 * build_axis_rotation_quaternion. */
void wheeled_boss_update_pose_us(struct Moby *a0) {
    struct WheeledBossVars *p;
    f32 x;
    s32 i;

    p = a0->pvar;
    if (p->walker_flags & 0x10) {
        p->layer.target.z = angle_sub_us(fast_atan2_us(p->target_info.position.x - a0->position.x, p->target_info.position.y - a0->position.y), a0->rotation.z);
        if (a0->state == 7) {
            x = p->phase;
            if (!(x > 1.0f)) {
            } else {
                x = 2.0f - x;
            }
            p->layer.target.z = angle_add_us(p->layer.target.z, cosine_ease_us(-DEG_TO_RAD(20.0f), DEG_TO_RAD(20.0f), x));
        }
        p->layer.target.z = math_soft_clamp(p->layer.target.z, -DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
    } else {
        *(s32 *)&p->layer.target.z = 0;
    }
    joint_layer_drive(a0, &p->layer, 0xC, 0.01f, 0.3f);
    for (i = 0; i < 2; i++) {
        joint_layer_drive(a0, (u8 *)&p->unk_3A0[48] + i * 0x80, 6 + i * 3, 0.03f, 0.3f);
        joint_layer_drive(a0, (u8 *)&p->unk_3A0[304] + i * 0x80, 7 + i * 3, 0.03f, 0.3f);
    }
    p->unk_654 = angle_add_us(p->unk_654, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    quat_from_axis_rotation_us(p->unk_3A0, 1, p->unk_654);
}
/* localdecomp:end func_L07_003B2DF8 */
