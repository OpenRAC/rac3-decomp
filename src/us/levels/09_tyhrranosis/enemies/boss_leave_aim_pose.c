#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 timer_tick_short_us(void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void matrix_from_angles_xyz_us(void *, void *);

/* localdecomp:start func_L09_003BCBD8 */
extern f32 angle_between_us(f32, f32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern vu0_q D_L09_001D66B0_003BCBD8;

/* Eases the boss back out of its aiming pose, returning the aim angle to 0. Returns 1 once it is
   out of the pose. */
s32 boss_leave_aim_pose_us(struct Moby *a0) {
    struct BossLeaveAimPoseVars *p = a0->pvar;
    f32 v[4];
    if (p->unk_D41 == 1) {
        p->unk_D41 = 2;
        p->timer = 60;
        p->unk_D3C = NTSC_FRAME_TIME;
    }
    if (timer_tick_short_us(&p->timer) != 0 && angle_between_us(p->unk_CDC, 0.0f) < DEG_TO_RAD(1.0f) ||
        p->unk_D41 == 0) {
        p->unk_D41 = 0;
        return 1;
    }
    if (p->unk_D41 == 2) {
        p->unk_C30.x = cosine_ease_us(0.0f, -(a0->position.z - 332.0f + -2.0f),
                                            (f32)p->timer * p->unk_D3C);
        vec_scale_us(&p->unk_C30, &p->unk_C30, 1024.0f);
        *(vu0_q *)v = D_L09_001D66B0_003BCBD8;
        v[1] = 0.0f;
        v[0] = p->unk_CDC;
        angle_approach(v, p->unk_CD8, 0, 0.0f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(1440.0f) * NTSC_FRAME_TIME);
        p->unk_CDC = v[0];
        matrix_from_angles_xyz_us(p->unk_C50, v);
    }
    return 0;
}
/* localdecomp:end func_L09_003BCBD8 */
