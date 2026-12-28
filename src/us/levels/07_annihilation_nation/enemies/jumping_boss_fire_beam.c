#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L07_003B55A8 */
extern void moby_point_position_us(void *, s32, void *);
extern f32 jumping_boss_lead_yaw(void *, void *);
extern f32 angle_between_us(f32, f32);
extern f32 cosine_ease_us(f32, f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern s32 beam_shot_spawn(void *, void *, f32, f32, u8);
extern void joint_effect_spawn(void *, s32, u32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Aims a joint of the moby (joint arg1+2) at a point: reads the joint with moby_point_position,
 * computes a pitch angle, calls `beam_shot_spawn`, then emits four `joint_effect_spawn` effects at the
 * joint. */
void jumping_boss_fire_beam_us(struct Moby *obj, s32 shot) {
    vu0_v4 a;
    vu0_v4 b;
    JumpingBossAimVars *vars = obj->pvar;
    s32 id = (u8)(shot + 2);
    f32 one;
    f32 ratio;
    f32 ang;
    f32 s;
    f32 t;

    moby_point_position_us(obj, id, &a);
    one = 1.0f;
    ratio = angle_between_us(jumping_boss_lead_yaw(obj, &vars->target_info.position), obj->rotation.z) / DEG_TO_RAD(30.0f);
    if (ratio > one) {
        ratio = one;
    }
    s = -0.5f;
    t = cosine_ease_us(s, -2.0f, ratio);
    b = vars->target_info.position;
    b.z = b.z + t;
    ang = fast_atan2_us(vec_distance_xy_us(&a, &b), b.z - a.z);
    if (vars->unk_31A != 0) {
        ang = ang * ((f32)vars->unk_31A / 90.0f + one);
    }
    beam_shot_spawn(obj, &a, obj->rotation.z, -ang, vars->damage_record.damage);
    if ((u8)(vars->unk_31D - 1) < 2) {
        s = 0.5f;
    }
    joint_effect_spawn(obj, id, 0xBF804020, 0, 8, 0, 1, 0x35, 0, 735000.0f, 21000.0f, s);
    joint_effect_spawn(obj, id, 0xBFA04020, 0, 8, 0, 1, 0x35, 0, 525000.0f, 21000.0f, s);
    joint_effect_spawn(obj, id, 0xC0FFFFFF, 0, 8, 0, 1, 0x35, 0, 367500.0f, 21000.0f, s);
    joint_effect_spawn(obj, id, 0xB0FFFFFF, 0, 8, 0, 1, 0x35, 0, 262500.0f, 21000.0f, s);
}
/* localdecomp:end func_L07_003B55A8 */
