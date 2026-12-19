#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00156EB8 */
s32 func_00156EB8(s32 *state) {
    if (!state) {
        return 2;
    }
    if (state[12]) {
        return 7;
    }
    state[11] = 1;
    return 0;
}
/* localdecomp:end func_00156EB8 */
