#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001790C8(PeerLink *item);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001790C8 */
void func_001790C8(PeerLink *item) {
    item->next->prev = item->prev;
    item->prev->next = item->next;
}
/* localdecomp:end func_001790C8 */
