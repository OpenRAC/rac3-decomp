#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003516A8 */
extern void moby_killed(s32, s32, s32);
/* Reports the moby as killed, with the default arguments 0 and 3. */
void moby_killed_default(s32 moby) {
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L02_003516A8 */
