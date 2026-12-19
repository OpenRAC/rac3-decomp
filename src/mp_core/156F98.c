#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00156F98(DmeRequest *);
/* --- end of declarations from other files --- */

extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_00156F98 */
s32 func_00156F98(DmeRequest *state) {
    if (!state->transfer && func_00152150(&state->transfer, sizeof(DmeTransfer))) {
        return 3;
    }
    return 0;
}
/* localdecomp:end func_00156F98 */
