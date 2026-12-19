#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00163D98();
extern s32 func_00163DC8();
extern s32 func_00163DF0();
/* --- end of declarations from other files --- */

extern s32 func_00166778(void *, u32);

/* localdecomp:start func_00163D98 */
s32 func_00163D98(void **state, u32 value) {
    if (!state) {
        return 2;
    }
    return func_00166778(state[96], value) ? 7 : 0;
}
/* localdecomp:end func_00163D98 */

/* localdecomp:start func_00163DC8 */
s32 func_00163DC8(u32 *state, u32 *out) {
    if (!out) {
        return 2;
    }
    *out = 0;
    if (!state) {
        return 2;
    }
    *out = state[98];
    return 0;
}
/* localdecomp:end func_00163DC8 */

/* localdecomp:start func_00163DF0 */
s32 func_00163DF0(u32 *state, u32 limit) {
    if (!state) {
        return 2;
    }
    if (limit > 256) {
        return 2;
    }
    state[98] = limit;
    return 0;
}
/* localdecomp:end func_00163DF0 */
