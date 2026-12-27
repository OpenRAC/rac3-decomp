#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L09_003BE330 */
extern s32 timer_tick_short(void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_scale(void *, void *, f32);
extern void matrix_from_angles_xyz(void *, void *);
extern void quat_from_axis_rotation(void *, s32, f32);

/* Eases the boss into its aiming pose over 50 ticks, moving a joint layer down by up to 6 units
   (probably crouching) and turning another towards the given angles. Returns 1 once the pose is
   reached. */
s32 boss_enter_aim_pose(struct Moby *boss, void *angles) {
    struct BossEnterAimPoseVars *pvars = boss->pvar;
    if (pvars->unk_D41 == 0) {
        pvars->unk_D41 = 2;
        pvars->timer = 50;
        pvars->unk_D3C = 0.02f;
    }
    if (timer_tick_short(&pvars->timer) != 0 || pvars->unk_D41 == 1) {
        pvars->unk_D41 = 1;
        return 1;
    }
    if (pvars->unk_D41 == 2) {
        pvars->unk_C30.x = cosine_ease(-(boss->position.z - 332.0f + -2.0f), 0.0f,
                                            (f32)pvars->timer * pvars->unk_D3C);
        vec_scale(&pvars->unk_C30, &pvars->unk_C30, 1024.0f);
        if (angles != 0)
            matrix_from_angles_xyz(pvars->unk_C50, angles);
        else
            quat_from_axis_rotation(pvars->unk_C50, 1, -0.017453292f);
    }
    return 0;
}
/* localdecomp:end func_L09_003BE330 */
