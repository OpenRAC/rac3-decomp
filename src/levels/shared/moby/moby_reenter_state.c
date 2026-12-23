#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L10_003A7160 */
extern void moby_set_state(u8 *, s32, s32);

/* Sets the moby to the state it is already in (sub-state 1), so that the state's entry code runs
   again. Does nothing for a null pointer. */
void moby_reenter_state(u8 *obj) {
    if (obj != 0) {
        moby_set_state(obj, obj[32], 1);
    }
}
/* localdecomp:end func_L10_003A7160 */
