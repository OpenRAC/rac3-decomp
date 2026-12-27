#include "common.h"
#include "names/levels/level_08.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_003C3BD8 */
/* Returns 1 if the moby is in state 3. */
s32 moby_is_in_state_3_aquatos(struct Moby *moby) {
    return (moby->state) == 3;
}
/* localdecomp:end func_L08_003C3BD8 */
