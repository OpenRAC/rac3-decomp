#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L09_003BCAB8 */
extern s32 timer_tick_short_us(void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void matrix_from_angles_xyz_us(void *, void *);
extern void quat_from_axis_rotation_us(void *, s32, f32);

/* Eases the boss into its aiming pose over 60 ticks, moving a joint layer down by up to 6 units
   (probably crouching) and turning another towards the given angles. Returns 1 once the pose is
   reached. */
s32 boss_enter_aim_pose_us(struct Moby *a0, void *a1) {
    struct BossEnterAimPoseVars *p = a0->pvar;
    if (p->unk_D41 == 0) {
        p->unk_D41 = 2;
        p->timer = 60;
        p->unk_D3C = NTSC_FRAME_TIME;
    }
    if (timer_tick_short_us(&p->timer) != 0 || p->unk_D41 == 1) {
        p->unk_D41 = 1;
        return 1;
    }
    if (p->unk_D41 == 2) {
        p->unk_C30.x = cosine_ease_us(-(a0->position.z - 332.0f + -2.0f), 0.0f,
                                            (f32)p->timer * p->unk_D3C);
        vec_scale_us(&p->unk_C30, &p->unk_C30, 1024.0f);
        if (a1 != 0)
            matrix_from_angles_xyz_us(p->unk_C50, a1);
        else
            quat_from_axis_rotation_us(p->unk_C50, 1, -DEG_TO_RAD(1.0f));
    }
    return 0;
}
/* localdecomp:end func_L09_003BCAB8 */
