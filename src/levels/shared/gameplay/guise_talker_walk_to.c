#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L22_003B72F0 */

extern void guise_talk_set_active(struct Moby *a0, s32 a1);
extern void moby_set_state(struct Moby *a0, s32 a1, s32 a2);

/* Sends the talking creature walking to a point: if forced, or if it is in state group 1, ends
   any conversation view, stores the point and the final yaw in its pvars and switches it to
   state 30. */
void guise_talker_walk_to(struct Moby *moby, GatlingVec4 *pos, s32 force, f32 yaw) {
    GatlingVec4 dest;
    struct GuiseTalkerVars *vars;

    dest = *pos;
    vars = moby->pvar;
    if (force != 0 || moby->behavior == 1) {
        guise_talk_set_active(moby, 0);
        *(GatlingVec4 *)&vars->dest = dest;
        vars->yaw = yaw;
        moby_set_state(moby, 30, 6);
    }
}
/* localdecomp:end func_L22_003B72F0 */
