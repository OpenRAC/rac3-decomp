#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern PeerRecipient *func_00175160(PeerSlot *, u32);
/* --- end of declarations from other files --- */


/* localdecomp:start func_00175160 */
PeerRecipient *func_00175160(PeerSlot *list, u32 index) {
    if (!list->items) {
        return 0;
    }
    if (index >= list->capacity) {
        return 0;
    }
    return list->items + index;
}
/* localdecomp:end func_00175160 */
