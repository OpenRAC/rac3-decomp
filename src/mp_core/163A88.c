#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00163A88();
/* --- end of declarations from other files --- */

extern s32 func_00166FD8(DmeEndpointState *, u32);

/* localdecomp:start func_00163A88 */
s32 func_00163A88(void **state, u32 value) {
    if (!state) {
        return 2;
    }
    return func_00166FD8(state[96], value) ? 7 : 0;
}
/* localdecomp:end func_00163A88 */
