#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L12_003CA478 */
/* First-frame setup: in state 0 it sets mode bit 0x8000 if the first pvar word is non-zero, sets
   mode bit 1 and moves to state 1. */
void tyhrranosis_prop_setup(struct Moby *moby) {
    if ((moby->state) == 0) {
        if (*((s32 *)moby->pvar) != 0) {
            moby->mode_flags = (u16) ((moby->mode_flags) | 0x8000);
        }
        moby->state = 1U;
        moby->mode_flags = (u16) ((moby->mode_flags) | 1);
    }
}
/* localdecomp:end func_L12_003CA478 */
