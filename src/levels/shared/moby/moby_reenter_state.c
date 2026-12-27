#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L10_003A7160 */
extern void moby_set_state(struct Moby *, s32, s32);

/* Sets the moby to the state it is already in (sub-state 1), so that the state's entry code runs
   again. Does nothing for a null pointer. */
void moby_reenter_state(struct Moby *obj) {
    if (obj != 0) {
        moby_set_state(obj, obj->state, 1);
    }
}
/* localdecomp:end func_L10_003A7160 */
