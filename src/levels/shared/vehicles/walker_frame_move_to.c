#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L01_0045D218 */
extern s32 walker_frame_step(void *, void *, void *);

/* Calls walker_frame_step with goal and the direction from the moby to it. */
s32 walker_frame_move_to(struct Moby *moby, struct HeroPosition *goal) {
    vu0_v4 direction;

    vec_sub_ab(&direction, goal, &moby->position);
    return walker_frame_step(moby, goal, &direction);
}
/* localdecomp:end func_L01_0045D218 */
