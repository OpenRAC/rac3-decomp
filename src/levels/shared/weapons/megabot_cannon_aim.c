#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "common.h"
#include "pvars/shared_gameplay.h"

/* localdecomp:start func_L06_00350E28 */
extern s32 megabot_cannon_joint_first;
__asm__(".extern D_L06_001DD2D8, 4");
extern f32 vec_length_xy(void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Aims one turret cannon at a point: works out the angles from its muzzle to the target in the
   turret's frame, clamps them, stores them as the joint layer's target and drives the layer
   towards it. */
void megabot_cannon_aim(struct Moby *moby, struct MegabotVars *pvars, void *target, s32 side) {
    extern void matrix_invert_rotation(void *, void *);
    extern void megabot_cannon_muzzle(struct Moby *, struct MegabotVars *, s32, void *, void *, void *);
    extern void megabot_cannon_clamp_angles(s32, s32, s32, f32 *);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    vu0_v4 angles;
    vu0_v4 muzzle_position;
    vu0_v4 to_target;
    vu0_v4 aim_basis[3];
    vu0_v4 local_basis[3];
    vu0_v4 turret_basis[3];
    vu0_v4 muzzle_matrix[4];
    vu0_v4 side_offset;
    u8 *layer;

    matrix_invert_rotation(turret_basis, (u8 *)pvars->part + 0xC0);
    qzero(&angles);
    megabot_cannon_muzzle(moby, pvars, side, muzzle_matrix, &muzzle_position, &to_target);
    vec_sub_ab(&to_target, target, &muzzle_position);
    if (side == 0) {
        vec_scale(&side_offset, (u8 *)pvars->part + 0xD0, -0.75f);
        vec_add_ab(&to_target, &side_offset, &to_target);
    } else {
        vec_scale(&side_offset, (u8 *)pvars->part + 0xD0, 0.75f);
        vec_add_ab(&to_target, &side_offset, &to_target);
    }
    angles.y = -fast_atan2(vec_length_xy(&to_target), to_target.z);
    angles.y = angle_add(angles.y, -0.22f);
    angles.z = fast_atan2(to_target.x, to_target.y);
    mat3_from_euler_vu0(aim_basis, &angles);
    matrix_multiply(local_basis, turret_basis, aim_basis);
    layer = (u8 *)pvars + (side * 0x80 + 0x3A0);
    matrix_to_angles(local_basis, layer + 0x60);
    megabot_cannon_clamp_angles((s32)moby, (s32)pvars, side, (f32 *)(layer + 0x60));
    joint_layer_drive(pvars->part, layer, (&megabot_cannon_joint_first)[side], 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L06_00350E28 */
