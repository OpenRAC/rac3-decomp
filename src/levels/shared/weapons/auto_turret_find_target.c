#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_003E2550 */
extern void enemy_find_target(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Runs a target search for the turret with the attack settings when attacking is nonzero,
   otherwise with the idle search settings. Returns whether a target was found. */
s32 auto_turret_find_target(s32 moby, u8 *pvars, s32 attacking) {
    if (attacking) {
        enemy_find_target(moby, *(s32 *)(pvars + 88), 0, 0, 1, 1, 3, 0, 0, 0,
                      *(f32 *)(pvars + 92), *(f32 *)(pvars + 92) + *(f32 *)(pvars + 92), 1.0f);
    } else {
        enemy_find_target(moby, *(s32 *)(pvars + 80), 0, 0, 1, 1, 3, 0, 0, 0,
                      *(f32 *)(pvars + 84), *(f32 *)(pvars + 84) + *(f32 *)(pvars + 84), 1.0f);
    }
    return *(s16 *)(pvars + 76) != 0;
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
void auto_turret_joints_update(void *moby, u8 *pvars) {
    f32 rate_scale = 1.44f;
    f32 yaw_offset;
    f32 x;
    f32 y;
    yaw_offset = angle_sub(*(f32 *)(pvars + 0x64), *(f32 *)((u8 *)moby + 0xF8));
    x = auto_turret_yaw_joint_gain * rate_scale;
    y = auto_turret_yaw_joint_damping * rate_scale;
    *(f32 *)(pvars + 0xD8) = yaw_offset;
    joint_layer_drive(moby, pvars + 0x70, 0, x, y);
    x = auto_turret_pitch_joint_gain * rate_scale;
    y = auto_turret_pitch_joint_damping * rate_scale;
    *(f32 *)(pvars + 0x150) = *(f32 *)(pvars + 0x68);
    joint_layer_drive(moby, pvars + 0xF0, 2, x, y);
    x = auto_turret_pitch_joint_gain * rate_scale;
    y = auto_turret_pitch_joint_damping * rate_scale;
    *(f32 *)(pvars + 0x1D0) = *(f32 *)(pvars + 0x68) * 0.35f;
    joint_layer_drive(moby, pvars + 0x170, 3, x, y);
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
void auto_turret_aim(void *moby, u8 *pvars) {
    vu0_v4 muzzle_pos;
    vu0_v4 aim_point;
    vu0_v4 delta;
    u8 *walker;
    u8 *target_point;
    f32 distance;

    target_point = pvars + 0x30;
    moby_point_position(moby, 1, &muzzle_pos);
    aim_point = *(vu0_v4 *)target_point;
    if (*(void **)(pvars + 0x40) != 0) {
        walker = moby_get_walker(*(void **)(pvars + 0x40));
        if (walker != 0) {
            distance = vec_distance(target_point, &muzzle_pos);
            vec_scale(&delta, walker + 0xA0, distance / auto_turret_lead_shot_speed);
            vec_add_ab(&aim_point, &aim_point, &delta);
        }
    }
    vec_sub_ab(&delta, &aim_point, &muzzle_pos);
    *(f32 *)(pvars + 0x64) = angle_add(fast_atan2(delta.x, delta.y), auto_turret_yaw_offset * 0.017453292f);
    *(f32 *)(pvars + 0x68) = -fast_atan2(vec_length_xy(&delta), delta.z);
    *(f32 *)(pvars + 0x64) = angle_add(*(f32 *)(pvars + 0x64), rand_range(-0.017453292f, 0.017453292f));
    *(f32 *)(pvars + 0x68) = angle_add(*(f32 *)(pvars + 0x68), rand_range(-0.017453292f, 0.017453292f));
}
/* localdecomp:end func_L04_003E26C8 */

/* localdecomp:start func_L04_003E2818 */
extern void moby_joint_matrix(void *, s32, void *);
extern void galactic_ranger_shot_spawn(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Fires one shot from the turret's joint 1, along that joint's reversed second axis. */
void auto_turret_fire(void *moby, u8 *pvars) {
    vu0_v4 joint_matrix[4];
    vu0_v4 origin;
    vu0_v4 direction;

    moby_joint_matrix(moby, 1, joint_matrix);
    vec_neg(&joint_matrix[1], &joint_matrix[1]);
    origin = joint_matrix[3];
    direction = joint_matrix[1];
    galactic_ranger_shot_spawn(moby, &origin, &direction, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, *(f32 *)(pvars + 0x6C), 0.65f);
}
/* localdecomp:end func_L04_003E2818 */
