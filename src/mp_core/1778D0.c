#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_001778D0(s32 *state);
/* --- end of declarations from other files --- */

extern void *func_00177330(s32 *, s32);

/* localdecomp:start func_001778D0 */
void * func_001778D0(s32 *state) {
    void *item = 0;

    if (state[38] > 0) {
        item = func_00177330(state, state[38]);
    }
    return item;
}
/* localdecomp:end func_001778D0 */
