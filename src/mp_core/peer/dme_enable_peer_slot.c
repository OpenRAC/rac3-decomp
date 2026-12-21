#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_map_peer_error(s32, s32);
/* --- end of declarations from other files --- */

extern PeerSlot *dme_find_peer_handle(void *);
extern PeerRecipient *dme_peer_recipient(PeerSlot *, u32);
extern s32 dme_send_peer_config(PeerSlot *, PeerRecipient *);

/* localdecomp:start dme_enable_peer_slot */
/* dme_enable_peer_slot: Enable the slot for handle and send configuration to all active recipients
 * still waiting. Return 0 or the first lookup or delivery error. */
s32 dme_enable_peer_slot(void *handle) {
    PeerSlot *slot = dme_find_peer_handle(handle);
    s32 client;
    PeerRecipient *entry;
    s32 result;

    if (!slot) {
        return -1;
    }

    slot->ready = slot->enabled = 1;
    client = 0;
    while (client < slot->capacity) {
        entry = dme_peer_recipient(slot, client++);
        if (!entry) {
            return 0x17;
        }
        if (!entry->active)
            continue;
        if (entry->complete)
            continue;
        result = dme_send_peer_config(slot, entry);
        if (result) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end dme_enable_peer_slot */

/* localdecomp:start dme_map_peer_error */
/* dme_map_peer_error: Return errorCode for a nonzero peer result and 0 for success. */
s32 dme_map_peer_error(s32 result, s32 errorCode) {
    return result ? errorCode : 0;
}
/* localdecomp:end dme_map_peer_error */
TEXT_FILL(1);
