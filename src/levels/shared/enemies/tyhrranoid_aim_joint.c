#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"


/* localdecomp:start func_L13_003AF2F8 */
#include "vu0.h"
__asm__(".extern D_L13_001DE7B4, 4");
__asm__(".extern D_L13_001DE7B8, 4");
extern f32 tyhrranoid_aim_yaw_min;
extern f32 tyhrranoid_aim_yaw_max;
extern void moby_point_position(void *, s32, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);

/* Twists a joint layer's yaw towards the target, within the two angle limits; the angle is
   negated for moby flag 0x8000. */
void tyhrranoid_aim_joint(struct Moby *moby) {
    struct TyhrranoidAimJointVars *pvars = moby->pvar;
    vu0_v4 joint_pos;
    vu0_v4 to_target;
    f32 yaw;
    f32 limit;

    moby_point_position(moby, 1, &joint_pos);
    vec_sub_ba(&to_target, &pvars->target_info.position, &joint_pos);
    yaw = angle_sub(fast_atan2(to_target.x, to_target.y), moby->rotation.z);
    if (moby->mode_flags & 0x8000) {
        yaw = -yaw;
    }
    limit = tyhrranoid_aim_yaw_min * DEG_TO_RAD(1.0f);
    if (yaw < limit) {
        pvars->yaw = limit;
        angle_sub(yaw, limit);
    } else {
        limit = tyhrranoid_aim_yaw_max * DEG_TO_RAD(1.0f);
        if (limit < yaw) {
            pvars->yaw = limit;
            angle_sub(yaw, limit);
        } else {
            pvars->yaw = yaw;
        }
    }
}
/* localdecomp:end func_L13_003AF2F8 */

/* localdecomp:start func_L13_003AF3B8 */
#include "vu0.h"

__asm__(".extern D_L13_001DE7C8, 4");
__asm__(".extern D_L13_001DE7C4, 4");
extern f32 tyhrranoid_volley_aim_cone;
extern f32 tyhrranoid_volley_shot_speed;
extern s32 level_current;
__asm__(".extern D_001D545C, 4");
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void tyhrranoid_four_eyed_shot_spawn(void *, void *, void *, s32, s32);

/* Fires a shot from joint 2 towards the target, with yaw and pitch kept within a cone around the
   joint's direction. On level 16 it holds fire if the line back through the muzzle is blocked. */
void tyhrranoid_four_eyed_volley_fire(struct Moby *moby) {
    vu0_v4 joint_matrix[4];
    vu0_v4 direction;
    vu0_v4 back_point;
    struct TyhrranoidFourEyedVars *pvars;
    f32 pitch;
    f32 yaw;
    f32 joint_angle;
    f32 limit;
    s32 flags;

    pvars = moby->pvar;
    moby_joint_matrix(moby, 2, joint_matrix);
    vec_sub_ba(&direction, &pvars->target_info.position, &joint_matrix[3]);
    joint_angle = fast_atan2(vec_length_xy(&joint_matrix[0]), joint_matrix[0].z);
    pitch = angle_sub(fast_atan2(vec_length_xy(&direction), direction.z), joint_angle);
    limit = tyhrranoid_volley_aim_cone * 0.017453292f;
    if (limit < pitch) {
        pitch = limit;
    } else if (pitch < -limit) {
        pitch = -limit;
    }
    pitch = angle_add(pitch, joint_angle);
    joint_angle = fast_atan2(joint_matrix[0].x, joint_matrix[0].y);
    yaw = angle_sub(fast_atan2(direction.x, direction.y), joint_angle);
    limit = tyhrranoid_volley_aim_cone * 0.017453292f;
    if (limit < yaw) {
        yaw = limit;
    } else if (yaw < -limit) {
        yaw = -limit;
    }
    yaw = angle_add(yaw, joint_angle);
    dir_from_angles(&direction, tyhrranoid_volley_shot_speed * 0.020000001f, yaw, pitch);
    flags = 0x08000001;
    if (pvars->damage.infected) {
        flags = 0x08010001;
    }
    vec_set_length(&back_point, joint_matrix, -1.0f);
    vec_add_ab(&back_point, &back_point, &joint_matrix[3]);
    if (coll_line(&back_point, &joint_matrix[3], 0x12, moby, 0) == 0 || level_current != 0x10) {
        tyhrranoid_four_eyed_shot_spawn(moby, &joint_matrix[3], &direction, pvars->damage.damage, flags);
    }
}
/* localdecomp:end func_L13_003AF3B8 */

/* localdecomp:start func_L13_003AF5E8 */
#include "vu0.h"

__asm__(".extern D_L13_001DE6B8_003AF5E8, 4");
__asm__(".extern D_L13_001DE6BC_003AF5E8, 4");
extern f32 D_L13_001DE6B8_003AF5E8;
extern f32 D_L13_001DE6BC_003AF5E8;
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Melee hit: damages everything in a ball just beyond joint 2 and in another at joint 3. An
   infected one (pvars +0x5F) adds flag 0x10000. */
void tyhrranoid_four_eyed_melee_hit(struct Moby *moby) {
    vu0_v4 joint_matrix[4];
    vu0_v4 hit_pos;
    struct TyhrranoidFourEyedVars *pvars = moby->pvar;
    s32 damage_flags = 1;

    moby_joint_matrix(moby, 2, joint_matrix);
    vec_set_length(&hit_pos, joint_matrix, D_L13_001DE6BC_003AF5E8);
    vec_add_ab(&hit_pos, &joint_matrix[3], &hit_pos);
    if (pvars->damage.infected != 0) {
        damage_flags = 0x10001;
    }
    ball_damage_pushed(moby, (u8 *)&hit_pos, damage_flags, 0, 1, 0, D_L13_001DE6B8_003AF5E8, pvars->damage.damage2, 1.0f);
    moby_point_position(moby, 3, &hit_pos);
    ball_damage_pushed(moby, (u8 *)&hit_pos, damage_flags, 0, 1, 0, D_L13_001DE6B8_003AF5E8, pvars->damage.damage2, 1.0f);
}
/* localdecomp:end func_L13_003AF5E8 */
