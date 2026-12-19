#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern PeerSlot *func_001750C8(void *);
/* --- end of declarations from other files --- */

extern PeerSlot *D_1E7DF8[];

/* localdecomp:start func_001750C8 */
PeerSlot *func_001750C8(void *id) {
    PeerSlot *slot;

    if (id != 0) {
        slot = D_1E7DF8[((DmeConnection *)id)->transport];
        if (slot != 0 && slot->active != 0) {
            return slot;
        }
    }
    return 0;
}
/* localdecomp:end func_001750C8 */
