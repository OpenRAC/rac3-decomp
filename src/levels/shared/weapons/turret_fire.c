#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"


/* declared by functions of L12_003D2E60.c, which this file was cut from */
extern f32 turret_l12_near_range;
extern void turret_l12_track_target(struct Moby *, struct TurretVars *);
extern void turret_fire(struct Moby *, struct TurretVars *);
extern void moby_point_position(void *, s32, void *);
extern f32 dist2_xy(void *, void *);

/* localdecomp:start func_L12_003D3978 */
#include "vu0.h"
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 turret_l12_yaw_offset_degrees;
extern f32 turret_l12_far_pitch_offset_degrees;
__asm__(".extern D_L01_001DEEE4, 4");
__asm__(".extern D_L01_001DEF0C, 4");
__asm__(".extern D_L12_001DEF10, 4");

/* Turns the turret's aim toward the target position: yaw from joint 1 to the target plus a fixed
   offset and the current aim error, and pitch, which is offset only when the target is far. Does
   nothing without a target. */
void turret_l12_track_target(struct Moby *moby, struct TurretVars *pvars) {
    vu0_v4 muzzle;
    vu0_v4 target_pos;
    vu0_v4 delta;
    f32 deg;
    f32 angle;
    f32 dist;

    if (*(s16 *)&pvars->layer_F0.speed.w != 0) {
        deg = DEG_TO_RAD(1.0f);
        moby_point_position(moby, 1, &muzzle);
        target_pos = *(vu0_v4 *)&pvars->layer_F0.rotation;
        vec_sub_ab(&delta, &target_pos, &muzzle);
        angle = fast_atan2(delta.x, delta.y);
        angle = angle_add(angle, turret_l12_yaw_offset_degrees * deg);
        pvars->reaction.velocity.y = angle;
        pvars->reaction.velocity.y = angle_add(angle, pvars->reaction.velocity.w);
        dist = dist2_xy(&moby->position, &target_pos);
        if (dist < turret_l12_near_range * turret_l12_near_range) {
            angle = -fast_atan2(vec_length_xy(&delta), delta.z);
        } else {
            angle = -fast_atan2(vec_length_xy(&delta), delta.z);
            angle = angle_add(angle, turret_l12_far_pitch_offset_degrees * deg);
        }
        pvars->reaction.velocity.z = angle;
    }
}
/* localdecomp:end func_L12_003D3978 */

/* localdecomp:start func_L12_003D3A80 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 a;
    /* 0x10 */ vu0_v4 b;
    /* 0x20 */ vu0_v4 c;
} TurretJointAxes;
extern f32 turret_l12_shot_speed;
__asm__(".extern D_L12_001DEF18, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_scale(void *, void *, f32);
extern u8 *homing_rocket_spawn(struct Moby *, u8 *, u8 *, u8 *, f32);

/* Fires a projectile from joint 1 of the turret at its target, with the damage taken from pvars
   byte +0x44. */
void turret_fire(struct Moby *moby, struct TurretVars *pvars) {
    vu0_v4 velocity;
    TurretJointAxes joint;
    vu0_v4 muzzle;

    moby_joint_matrix(moby, 1, &joint);
    vec_neg(&joint.b, &joint.b);
    vec_scale(&velocity, &joint.b, turret_l12_shot_speed);
    homing_rocket_spawn(moby, *(u8 **)&pvars->layer_F0.speed.x, (u8 *)&muzzle, (u8 *)&velocity, (f32)pvars->velocity);
}
/* localdecomp:end func_L12_003D3A80 */
