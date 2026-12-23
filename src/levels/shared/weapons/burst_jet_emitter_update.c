#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003DD1E0 */
extern s32 moby_state_entered(u8 *);
extern s32 timer_tick(u8 *);
extern void burst_jet_emitter_spray(u8 *);
/* Update for an emitter with a limited number of bursts: entering the state gives it 10, and
   each time its timer runs out while the byte at +0x31 is set it fires the next one. */
void burst_jet_emitter_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (moby_state_entered(moby)) {
        *(s32 *)(pvars + 4) = 10;
    }
    if (timer_tick(pvars) && moby[49] && *(s32 *)(pvars + 4) > 0) {
        burst_jet_emitter_spray(moby);
    }
}
/* localdecomp:end func_L05_003DD1E0 */
