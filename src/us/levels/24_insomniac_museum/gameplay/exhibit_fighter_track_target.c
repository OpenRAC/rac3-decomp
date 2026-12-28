#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"
#include "pvars/insomniac_museum.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `exhibit_fighter_track_target` in
 * src/levels/24_insomniac_museum/gameplay/exhibit_fighter_adjust_aim.c. Constants changed from PAL
 * to NTSC-U: 0.0432 -> 0.03; 0.432 -> 0.3.
 */
#include "vu0.h"
extern u8 *D_L24_001DF51C_003A5C98;

/* localdecomp:start func_L24_003A5C98 */
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);


/* Turns a moby's head toward a target point by writing clamped yaw (90 degrees) and pitch (30
 * degrees) into its vars, optionally a head tilt, then drives a joint layer with joint_layer_drive. */
void exhibit_fighter_track_target_us(struct Moby *a0, struct ExhibitFighterVars *a1, s32 a2) {
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 f20;
    f32 f1;
    *(vu0_q *)a = *(vu0_q *)&((struct Moby *)(D_L24_001DF51C_003A5C98 + (a1->moby_index << 8)))->position;
    vec_sub_ab(b, c, a);
    f20 = angle_sub_us(fast_atan2_us(b[0], b[1]), a0->rotation.z);
    f1 = -fast_atan2_us(vec_length_xy_us(b), b[2]);
    if (f20 > DEG_TO_RAD(90.0f)) {
        f20 = DEG_TO_RAD(90.0f);
    } else if (f20 < -DEG_TO_RAD(90.0f)) {
        f20 = -DEG_TO_RAD(90.0f);
    }
    if (f1 > DEG_TO_RAD(30.0f)) {
        f1 = DEG_TO_RAD(30.0f);
    } else if (f1 < -DEG_TO_RAD(30.0f)) {
        f1 = -DEG_TO_RAD(30.0f);
    }
    qzero(&a1->layer.target);
    a1->pitch = f1;
    a1->unk_2A8 = f20 * 0.5f;
    if (a2 != 0) {
        a1->layer.target.z = -DEG_TO_RAD(12.0f);
    }
    joint_layer_drive(a0, &a1->layer, 3, 0.0299999993f, 0.300000012f);
}
/* localdecomp:end func_L24_003A5C98 */
