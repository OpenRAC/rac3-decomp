#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern ObjectSlot *func_0016F110(u32);

/* localdecomp:start func_00173470 */
s32 func_00173470(s32 count) {
    s32 i, j, available;
    ObjectSlot *slot;

    if ((u32)count >= 0x800) {
        return -1;
    }

    for (i = 0; i < 0x800 - count; i++) {
        slot = func_0016F110(i);
        if (slot == 0 || slot->state)
            continue;

        available = 1;
        for (j = i + 1; j < i + count; j++) {
            if (func_0016F110(j)->state) {
                available = 0;
                break;
            }
        }
        if (available) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_00173470 */
