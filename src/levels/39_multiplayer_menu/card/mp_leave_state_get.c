#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0059A1F0 */
extern s16 D_L39_0025F4C4[];

/* Returns the state of leaving the multiplayer menu. */
s16 mp_leave_state_get(void) {
    return D_L39_0025F4C4[0];
}
/* localdecomp:end func_L39_0059A1F0 */
