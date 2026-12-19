#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001634B0();
/* --- end of declarations from other files --- */

extern s32 func_00165E40(Field_165E40 *, u32);

/* localdecomp:start func_001634B0 */
s32 func_001634B0(void **state, u32 value) {
    if (!state) {
        return 2;
    }
    return func_00165E40(state[96], value) ? 7 : 0;
}
/* localdecomp:end func_001634B0 */
