#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/florana.h"
#include "structs/moby.h"
#include "common.h"

/* localdecomp:start func_L02_0034F1A0 */
#include "vu0.h"

extern u8 hero_pickup_point_us[];
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns the enemy's head and torso joints. With `aim` set, the yaw and pitch toward the hero's
   aim point (clamped to 90 and 30 degrees) are written to pvars first; the joint spring is
   stepped either way. */
void florana_thrower_head_aim_us(struct Moby *a0, s32 a1)
{
    struct FloranaThrowerHeadAimVars *v;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 d;
    f32 ang;
    f32 p;
    f32 rate;
    f32 rate2;

    v = a0->pvar;
    rate = 0.04f;
    rate2 = 0.3f;
    *(vu0_q *)&a = *(vu0_q *)hero_pickup_point_us;
    if (a1) {
        b = a0->position;
        b.z += 2.0f;
        vec_sub_ab(&d, &a, &b);
        ang = angle_sub_us(fast_atan2_us(d.x, d.y), a0->rotation.z);
        p = -fast_atan2_us(vec_length_xy_us(&d), d.z);
        if (ang > DEG_TO_RAD(90.0f)) {
            ang = DEG_TO_RAD(90.0f);
        } else if (ang < -DEG_TO_RAD(90.0f)) {
            ang = -DEG_TO_RAD(90.0f);
        }
        if (p > DEG_TO_RAD(30.0f)) {
            p = DEG_TO_RAD(30.0f);
        } else if (p < -DEG_TO_RAD(30.0f)) {
            p = -DEG_TO_RAD(30.0f);
        }
        v->pitch = p;
        v->unk_2A8 = ang * 0.6f;
        v->layer.target.z = ang * 0.4f;
    }
    joint_layer_drive(a0, &v->layer, 3, rate, rate2);
}
/* localdecomp:end func_L02_0034F1A0 */
