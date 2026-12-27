#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"

/* localdecomp:start func_L06_00350130 */
extern s32 megabot_cannon_joint_first_us;
__asm__(".extern D_L06_001DD318, 4");
extern f32 vec_length_xy_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Aims one turret cannon at a point: works out the angles from its muzzle to the target in the
   turret's frame, clamps them, stores them as the joint layer's target and drives the layer
   towards it. */
void megabot_cannon_aim_us(u8 *a0, struct MegabotRecord2 *a1, void *a2, s32 a3) {
    extern void matrix_invert_rotation(void *, void *);
    extern void megabot_cannon_muzzle(u8 *, struct MegabotRecord2 *, s32, void *, void *, void *);
    extern void megabot_cannon_clamp_angles(s32, s32, s32, f32 *);
    extern f32 angle_add_us(f32, f32);
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void matrix_multiply_us(void *, void *, void *);
    extern void matrix_to_angles_us(void *, void *);
    vu0_v4 rot;
    vu0_v4 pos;
    vu0_v4 d;
    vu0_v4 m30[3];
    vu0_v4 m60[3];
    vu0_v4 m90[3];
    vu0_v4 xC0[4];
    vu0_v4 off;
    u8 *p;

    matrix_invert_rotation(m90, (u8 *)a1->unk_260 + 0xC0);
    qzero(&rot);
    megabot_cannon_muzzle(a0, a1, a3, xC0, &pos, &d);
    vec_sub_ab(&d, a2, &pos);
    if (a3 == 0) {
        vec_scale_us(&off, (u8 *)a1->unk_260 + 0xD0, -0.75f);
        vec_add_ab(&d, &off, &d);
    } else {
        vec_scale_us(&off, (u8 *)a1->unk_260 + 0xD0, 0.75f);
        vec_add_ab(&d, &off, &d);
    }
    rot.y = -fast_atan2_us(vec_length_xy_us(&d), d.z);
    rot.y = angle_add_us(rot.y, -0.22f);
    rot.z = fast_atan2_us(d.x, d.y);
    mat3_from_euler_vu0_us(m30, &rot);
    matrix_multiply_us(m60, m90, m30);
    p = (u8 *)a1 + (a3 * 0x80 + 0x3A0);
    matrix_to_angles_us(m60, p + 0x60);
    megabot_cannon_clamp_angles((s32)a0, (s32)a1, a3, (f32 *)(p + 0x60));
    joint_layer_drive(a1->unk_260, p, (&megabot_cannon_joint_first_us)[a3], 0.03f, 0.3f);
}
/* localdecomp:end func_L06_00350130 */
