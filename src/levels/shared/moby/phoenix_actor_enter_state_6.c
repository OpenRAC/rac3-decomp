#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_003B1998 */
extern void moby_change_state(s32, s32, s32);
/* Changes the moby to state 6. */
void phoenix_actor_enter_state_6(s32 moby) {
    moby_change_state(moby, 6, -1);
}
/* localdecomp:end func_L03_003B1998 */
