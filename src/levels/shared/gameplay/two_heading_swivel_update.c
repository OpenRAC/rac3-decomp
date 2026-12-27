#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B2C30 */
extern u8 story_flag_20[];
extern void moby_remove(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_reset_heading(struct Moby *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 angle_between(f32, f32);

/* Update of a moby that turns between two headings: state 1 swings back to its home yaw, state 2
   swings to the yaw at pvars+8 and sets pvars+4 once there. It removes itself if `story_flag_20` is
   set. */
void two_heading_swivel_update(struct Moby *moby) {
    struct TwoHeadingSwivelVars *vars = moby->pvar;
    switch (moby->state) {
    case 0:
        if (story_flag_20[0] != 0) {
            moby_remove(moby);
            return;
        }
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        vars->unk_20 = moby->matrix[0];
        vars->rate_C = moby->rotation.z;
        moby_reset_heading(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        angle_approach(&moby->rotation.z, vars->rate_C, vars, 0.00125663716f, 0.00251327432f, 0.146607667f, 0);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        vars->unk_04 = 0;
        break;
    case 2:
        angle_approach(&moby->rotation.z, vars->rate_8, vars, 0.00125663716f, 0.00251327432f, 0.146607667f, 0);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        vars->unk_04 = angle_between(moby->rotation.z, vars->rate_8) < 0.05f;
        break;
    }
}
/* localdecomp:end func_L03_003B2C30 */
