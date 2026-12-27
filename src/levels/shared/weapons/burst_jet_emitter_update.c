#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_003DD1E0 */
extern s32 moby_state_entered(struct Moby *);
extern s32 timer_tick(struct BurstJetEmitterSprayVars *);
extern void burst_jet_emitter_spray(struct Moby *);
/*
 * Update for an emitter with a limited number of bursts: entering the state gives it 10, and each
 * time its timer runs out while the byte is set it fires the next one.
 */
void burst_jet_emitter_update(struct Moby *moby) {
    struct BurstJetEmitterSprayVars *pvars = moby->pvar;
    if (moby_state_entered(moby)) {
        pvars->timer2 = 10;
    }
    if (timer_tick(pvars) && moby->in_view && pvars->timer2 > 0) {
        burst_jet_emitter_spray(moby);
    }
}
/* localdecomp:end func_L05_003DD1E0 */
