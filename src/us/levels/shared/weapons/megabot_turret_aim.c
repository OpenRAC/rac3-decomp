#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_06.h"
#include "names/us/levels/shared.h"
#include "structs/shared_weapons_records.h"

/*
 * NTSC-U version of `megabot_turret_aim`. Constants changed from PAL to NTSC-U: 0.0100531 ->
 * 0.00698132; 0.125664 -> 0.10472; 0.0432 -> 0.03; 0.432 -> 0.3.
 */
#include "vu0.h"
#include "structs/moby.h"
extern void megabot_place_turret(void *arg0, struct MegabotRecord2 *arg1);

/* localdecomp:start func_L06_003502D8 */
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void megabot_cannon_aim_us(u8 *, struct MegabotRecord2 *, void *, s32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 megabot_cannon_joint_first_us;
__asm__(".extern D_L06_001DD318, 4");
extern s32 megabot_cannon_joint_second_us[];

/*
 * Turns the turret towards the target. While the turret plays animation 10 or 11 it also aims both
 * cannons at a point that sweeps along the ground line through the target as the count runs down;
 * otherwise the cannons are relaxed. Returns nonzero once the turret is within 5 degrees of the
 * target.
 */
s32 megabot_turret_aim_us(struct Moby *a0, struct MegabotRecord2 *a1, u8 *tgt) {
    vu0_v4 d;
    vu0_v4 dir;
    vu0_v4 p;
    vu0_v4 t;
    f32 yaw;
    f32 dist;
    f32 s;
    s32 n;
    f32 f;

    vec_sub_ab(&d, tgt, &a0->position);
    yaw = angle_sub_us(fast_atan2_us(d.x, d.y), a0->rotation.z);
    angle_approach(&a1->unk_370, yaw, a1->unk_374, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,
                      DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME, 0);
    megabot_place_turret(a0, a1);
    if ((u32)(((u8 *)a1->unk_260)[0x43] - 10) < 2) {
        dir = d;
        dir.z = 0.0f;
        vec_set_length_us(&dir, &dir, 1.0f);
        dist = vec_length_xy_us(&d);
        if (dist < 5.5f) {
            s = 0.5f - dist;
        } else {
            s = -5.0f;
        }
        n = a1->ticks_left;
        if (n > 0) {
            f = (f32)n / (f32)a1->unk_38C;
            f = s + (1.0f - f) * 10.0f;
        } else {
            f = s;
        }
        vec_scale_us(&t, &dir, f);
        vec_add_ab(&p, &t, tgt);
        megabot_cannon_aim_us(a0, a1, &p, 0);
        megabot_cannon_aim_us(a0, a1, &p, 1);
    } else {
        qzero(&a1->unk_400);
        joint_layer_drive(a1->unk_260, a1->unk_3A0, megabot_cannon_joint_first_us, 0.0299999993f, 0.300000012f);
        qzero(&a1->target);
        joint_layer_drive(a1->unk_260, a1->unk_420, megabot_cannon_joint_second_us[0], 0.0299999993f, 0.300000012f);
    }
    return fabs_asm(angle_sub_us(a1->unk_370, yaw)) < DEG_TO_RAD(5.0f);
}
/* localdecomp:end func_L06_003502D8 */
