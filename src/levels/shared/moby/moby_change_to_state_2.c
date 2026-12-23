#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_change_to_state_2.h"

/* localdecomp:start func_L03_003B1DD0 */
extern void moby_change_state(s32, s32, s32);
/* Changes the moby to state 2. */
void moby_change_to_state_2(s32 moby) {
    moby_change_state(moby, 2, -1);
}
/* localdecomp:end func_L03_003B1DD0 */
