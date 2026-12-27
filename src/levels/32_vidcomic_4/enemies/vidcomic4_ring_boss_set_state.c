#include "common.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A1670 */
void moby_set_state(s32, s32, s32);

/* Puts the ring boss into a moby state. Entering state 3 also returns the ring to rest (ring
   state 4). */
void vidcomic4_ring_boss_set_state(struct Moby *moby, s32 state) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;

    moby_set_state((s32) moby, state, -1);
    if (moby->state == 3) {
        pvars->ring_at_rest = 1;
        pvars->unk_228 = 0;
        pvars->ring_state = 4;
    }
}
/* localdecomp:end func_L32_003A1670 */
