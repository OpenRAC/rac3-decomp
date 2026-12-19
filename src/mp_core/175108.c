#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *D_001E7DF8[4];

/* localdecomp:start func_00175108 */
PeerSlot *func_00175108(void *handle) {
    s32 i;

    for (i = 0; i < 4; i++) {
        PeerSlot *slot = D_001E7DF8[i];

        if (slot && slot->active && handle == slot->handle) {
            return slot;
        }
    }
    return 0;
}
/* localdecomp:end func_00175108 */
