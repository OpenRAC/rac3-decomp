#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003DBBA0 */
extern s32 timer_tick(void *);
extern void side_jet_emitter_spray(struct Moby *);

/*
 * Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run
 * out and the byte is set (probably when drawn), emits two jets of particles, which restarts the
 * timer.
 */
void side_jet_emitter_update(struct Moby *moby) {
    if (timer_tick(moby->pvar) && moby->in_view) {
        side_jet_emitter_spray(moby);
    }
}
/* localdecomp:end func_L05_003DBBA0 */
