#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B2DA8 */
extern f32 fast_atan2(f32, f32);
extern void moby_set_state(void *, s32, s32);
/* Gives the moby a target point: stores it at pvars+0x10, sets the angle at pvars+8 to 0.6 times
   the direction towards it plus 0.4 times the angle at pvars+0xC (a plain weighted sum, probably
   a heading), and switches to state 2. */
void moby_set_heading_target(struct Moby *moby, vu0_q *target) {
    struct MobySetHeadingTargetVars *pvars = moby->pvar;
    f32 offset[4];
    *(vu0_q *)&pvars->unk_10 = *target;
    vec_sub_ba(offset, &pvars->unk_10, &moby->position);
    pvars->unk_08 = fast_atan2(offset[0], offset[1]) * 0.6f + pvars->unk_0C * 0.4f;
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L03_003B2DA8 */
