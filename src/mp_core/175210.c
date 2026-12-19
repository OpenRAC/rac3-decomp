#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_001750C8(void *);
extern PeerRecipient *func_00175160(PeerSlot *, u32);
extern void func_0017C240(PeerState *ptr, u32 id);

/* localdecomp:start func_00175210 */
s32 func_00175210(void *id, u32 index) {
    PeerSlot *slot;
    PeerRecipient *recipient;

    slot = func_001750C8(id);
    if (slot == 0) {
        return 0x17;
    }
    recipient = func_00175160(slot, index);
    if (recipient == 0) {
        return 0x17;
    }
    if (recipient->configured != 0) {
        func_0017C240(slot->handle, index);
        recipient->configured = 0;
    }
    recipient->active = 0;
    recipient->complete = 0;
    return 0;
}
/* localdecomp:end func_00175210 */
