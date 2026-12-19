#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *D_001A1B70;

/* localdecomp:start func_00173ED8 */
s32 func_00173ED8(s32 count) {
    s32 i;
    s32 j;
    s32 k;
    s32 available;

    if ((u32)count >= 0x1000) {
        return 0x100;
    }

    for (i = 0; i < 0x1000 - count; i++) {
        if (D_001A1B70->objectState.states[i])
            continue;

        available = 1;
        for (j = i + 1; j < i + count; j++) {
            if (D_001A1B70->objectState.states[j]) {
                available = 0;
                break;
            }
        }

        if (!available)
            continue;

        for (k = i; k < i + count; k++)
            D_001A1B70->objectState.states[k] = 1;

        return i;
    }

    return -1;
}
/* localdecomp:end func_00173ED8 */
