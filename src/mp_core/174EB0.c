#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_001750C8(void *);
extern PeerRecipient *func_00175160(PeerSlot *, u32);
extern s32 func_0017C1C8(PeerState *, u32);
extern s32 func_00175AC0(s32, s32);

/* localdecomp:start func_00174EB0 */
s32 func_00174EB0(void *sessionId, s32 entryId) {
    PeerSlot *session;
    PeerRecipient *entry;
    s32 result;

    session = func_001750C8(sessionId);
    if (!session) {
        return 0x17;
    }

    entry = func_00175160(session, entryId);
    if (!entry) {
        return 0x17;
    }

    result = func_00175AC0(func_0017C1C8(session->handle, entryId), 0x2A);
    if (result) {
        return result;
    }

    entry->active = 1;
    entry->configured = 1;
    entry->complete = 1;
    return result;
}
/* localdecomp:end func_00174EB0 */
