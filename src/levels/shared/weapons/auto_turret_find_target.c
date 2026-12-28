#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E2550 */
extern void enemy_find_target(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Runs a target search for the turret with the attack settings when attacking is nonzero,
   otherwise with the idle search settings. Returns whether a target was found. */
s32 auto_turret_find_target(s32 moby, struct AutoTurretVars *pvars, s32 attacking) {
    if (attacking) {
        enemy_find_target(moby, pvars->attack_arg, 0, 0, 1, 1, 3, 0, 0, 0,
                      pvars->attack_range, pvars->attack_range + pvars->attack_range, 1.0f);
    } else {
        enemy_find_target(moby, pvars->search_arg, 0, 0, 1, 1, 3, 0, 0, 0,
                      pvars->search_range, pvars->search_range + pvars->search_range, 1.0f);
    }
    return pvars->unk_4C != 0;
}
/* localdecomp:end func_L04_003E2550 */

/* localdecomp:start func_L04_003E25F8 */
extern f32 angle_sub(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
__asm__(".extern D_L04_001DF04C, 4");
extern f32 auto_turret_yaw_joint_gain;
__asm__(".extern D_L04_001DF050, 4");
extern f32 auto_turret_yaw_joint_damping;
__asm__(".extern D_L04_001DF054, 4");
extern f32 auto_turret_pitch_joint_gain;
__asm__(".extern D_L04_001DF058, 4");
extern f32 auto_turret_pitch_joint_damping;

/* Drives the turret's three joint layers toward the yaw and pitch stored at pvar +0x64 and
   +0x68. */
void auto_turret_joints_update(struct Moby *moby, struct AutoTurretJointsVars *pvars) {
    f32 rate_scale = 1.44f;
    f32 yaw_offset;
    f32 x;
    f32 y;
    yaw_offset = angle_sub(pvars->angle, moby->rotation.z);
    x = auto_turret_yaw_joint_gain * rate_scale;
    y = auto_turret_yaw_joint_damping * rate_scale;
    pvars->yaw_offset = yaw_offset;
    joint_layer_drive(moby, pvars->layer, 0, x, y);
    x = auto_turret_pitch_joint_gain * rate_scale;
    y = auto_turret_pitch_joint_damping * rate_scale;
    pvars->unk_150 = pvars->unk_68;
    joint_layer_drive(moby, pvars->layer2, 2, x, y);
    x = auto_turret_pitch_joint_gain * rate_scale;
    y = auto_turret_pitch_joint_damping * rate_scale;
    pvars->unk_1D0 = pvars->unk_68 * 0.35f;
    joint_layer_drive(moby, pvars->layer3, 3, x, y);
}
/* localdecomp:end func_L04_003E25F8 */

/* localdecomp:start func_L04_003E26C8 */
extern void moby_point_position(void *, s32, void *);
extern u8 *moby_get_walker(void *);
extern f32 vec_distance(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 rand_range(f32, f32);
__asm__(".extern D_L04_001DF068, 4");
extern f32 auto_turret_lead_shot_speed;
__asm__(".extern D_L04_001DF040, 4");
extern f32 auto_turret_yaw_offset;

/* Aims the turret at its target point, leading a walking target by its velocity times the flight
   time, and adds up to one degree of random error to yaw and pitch. */
void auto_turret_aim(struct Moby *moby, struct AutoTurretAimVars *pvars) {
    vu0_v4 muzzle_pos;
    vu0_v4 aim_point;
    vu0_v4 delta;
    u8 *walker;
    u8 *target_point;
    f32 distance;

    target_point = &pvars->unk_00[48];
    moby_point_position(moby, 1, &muzzle_pos);
    aim_point = *(vu0_v4 *)target_point;
    if (pvars->moby != 0) {
        walker = moby_get_walker(pvars->moby);
        if (walker != 0) {
            distance = vec_distance(target_point, &muzzle_pos);
            vec_scale(&delta, walker + 0xA0, distance / auto_turret_lead_shot_speed);
            vec_add_ab(&aim_point, &aim_point, &delta);
        }
    }
    vec_sub_ab(&delta, &aim_point, &muzzle_pos);
    pvars->angle = angle_add(fast_atan2(delta.x, delta.y), auto_turret_yaw_offset * DEG_TO_RAD(1.0f));
    pvars->angle2 = -fast_atan2(vec_length_xy(&delta), delta.z);
    pvars->angle = angle_add(pvars->angle, rand_range(-DEG_TO_RAD(1.0f), DEG_TO_RAD(1.0f)));
    pvars->angle2 = angle_add(pvars->angle2, rand_range(-DEG_TO_RAD(1.0f), DEG_TO_RAD(1.0f)));
}
/* localdecomp:end func_L04_003E26C8 */

/* localdecomp:start func_L04_003E2818 */
extern void moby_joint_matrix(void *, s32, void *);
extern void galactic_ranger_shot_spawn(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Fires one shot from the turret's joint 1, along that joint's reversed second axis. */
void auto_turret_fire(struct Moby *moby, struct AutoTurretVars *pvars) {
    vu0_v4 joint_matrix[4];
    vu0_v4 origin;
    vu0_v4 direction;

    moby_joint_matrix(moby, 1, joint_matrix);
    vec_neg(&joint_matrix[1], &joint_matrix[1]);
    origin = joint_matrix[3];
    direction = joint_matrix[1];
    galactic_ranger_shot_spawn(moby, &origin, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, pvars->shot_value, 0.65f);
}
/* localdecomp:end func_L04_003E2818 */
