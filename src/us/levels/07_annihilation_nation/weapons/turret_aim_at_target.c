#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* NTSC-U-only function (flags of its neighbours: @ps2as) */
/* localdecomp:start func_L07_003ADF80 */
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void angle_spring(void *, f32, void *, f32, f32, f32, s32);

/* Aims the object at a point from its sub-struct (z lowered by 0.75): computes yaw and pitch with
 * atan2 and drives rotation fields +0xF8 and +0xF0 toward them with angle_spring. */
void turret_aim_at_target_us(struct Moby *obj) {
    struct ArenaTurretVars *sub = obj->pvar;
    vu0_v4 v;
    f32 a;
    f32 b;
    f32 c;

    v = sub->target_info.position;
    v.z = v.z + -0.75f;
    a = fast_atan2_us(v.x - obj->position.x, v.y - obj->position.y);
    b = angle_sub_us(a, 1.5707964f);
    c = vec_distance_xy_us(&obj->position, &v);
    c = fast_atan2_us(c, v.z - obj->position.z);
    angle_spring(&obj->rotation.z, b, sub->direction2, 0.0005f, 0.01f, 0.0f, 0);
    angle_spring(&obj->rotation, c, sub->direction, 0.0005f, 0.01f, 0.0f, 0);
}
/* localdecomp:end func_L07_003ADF80 */
