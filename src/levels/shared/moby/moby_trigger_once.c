#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_004167D0 */
/* moby_trigger_once: one-shot flag: when pVar byte +0x14C is 0, clears the short at +0x14E, sets the byte to 1 and returns 1; later calls return 0.
 * @return 1 the first time */
s32 moby_trigger_once(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (vars[332] == 0) {
        *(s16 *)(vars + 334) = 0;
        vars[332] = 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_004167D0 */
