#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "vu0.h"


/* declared by functions of L09_003BE330.c, which this file was cut from */
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);

/* localdecomp:start func_L09_003BE450 */
extern f32 angle_between(f32, f32);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern vu0_q zero_vector_phoenix_attack;

/* Eases the boss back out of its aiming pose, returning the aim angle to 0. Returns 1 once it is
   out of the pose. */
s32 boss_leave_aim_pose(struct Moby *boss) {
    struct BossLeaveAimPoseVars *pvars = boss->pvar;
    f32 angles[4];
    if (pvars->unk_D41 == 1) {
        pvars->unk_D41 = 2;
        pvars->timer = 50;
        pvars->unk_D3C = 0.02f;
    }
    if (timer_tick_short(&pvars->timer) != 0 && angle_between(pvars->unk_CDC, 0.0f) < 0.017453292f ||
        pvars->unk_D41 == 0) {
        pvars->unk_D41 = 0;
        return 1;
    }
    if (pvars->unk_D41 == 2) {
        pvars->unk_C30.x = cosine_ease(0.0f, -(boss->position.z - 332.0f + -2.0f),
                                            (f32)pvars->timer * pvars->unk_D3C);
        vec_scale(&pvars->unk_C30, &pvars->unk_C30, 1024.0f);
        *(vu0_q *)angles = zero_vector_phoenix_attack;
        angles[1] = 0.0f;
        angles[0] = pvars->unk_CDC;
        angle_approach(angles, pvars->unk_CD8, 0, 0.0f, 0.00502654864f, 0.00502654864f, 0.50265485f);
        pvars->unk_CDC = angles[0];
        matrix_from_angles_xyz(pvars->unk_C50, angles);
    }
    return 0;
}
/* localdecomp:end func_L09_003BE450 */
