#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B2E38 */
extern void moby_set_state(void *, s32, s32);

/* Records the point ahead of the moby, resets its target yaw to the home yaw and enters state 1. */
void moby_reset_heading(struct Moby *moby) {
    struct TwoHeadingSwivelVars *vars = moby->pvar;
    vec_add_ab(&vars->unk_10, &moby->position, &vars->unk_20);
    vars->rate_8 = vars->rate_C;
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L03_003B2E38 */
