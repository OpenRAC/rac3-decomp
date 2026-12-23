#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003DB758 */
typedef struct { u8 p0[0x31]; u8 b31; u8 p32[0x36]; void *w68; } JetEmitterMoby;
extern s32 timer_tick(void *);
extern void scatter_jet_emitter_spray(JetEmitterMoby *);

/* Update for a particle emitter: ticks the timer at the start of its pvars and, once it has run
   out and the byte at +0x31 is set (probably when drawn), emits two bursts in random directions
   of particles, which restarts the timer. */
void scatter_jet_emitter_update(JetEmitterMoby *moby) {
    if (timer_tick(moby->w68) && moby->b31) {
        scatter_jet_emitter_spray(moby);
    }
}
/* localdecomp:end func_L05_003DB758 */
