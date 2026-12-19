#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00156FD0(DmeRequest *);
/* --- end of declarations from other files --- */

extern s32 func_001521C0(void *);

/* localdecomp:start func_00156FD0 */
s32 func_00156FD0(DmeRequest *state) {
    func_001521C0(&state->transfer);
    state->transfer = 0;
    return 0;
}
/* localdecomp:end func_00156FD0 */
