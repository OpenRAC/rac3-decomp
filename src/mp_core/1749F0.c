#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_001750C8(void *);
extern s32 func_00175AC0(s32, s32);
extern u32 func_0017C2A0(PeerState *);
typedef struct {
    u8 pad00[4];
    DmeConnection *handle;
    u32 index;
    s32 enabled;
} PeerToggle;
extern s32 func_0017C258(PeerState *, u32, s32);

/* localdecomp:start func_001749F0 */
s32 func_001749F0(DmeConnection *id, s32 *out) {
    PeerSlot *entry;

    if (out == 0) {
        return 0x17;
    }
    entry = func_001750C8(id);
    if (entry == 0) {
        return 0x17;
    }
    if ((func_0017C2A0(entry->handle) & 8) && entry->enabled)
        *out = 1;
    else
        *out = 0;
    return 0;
}
/* localdecomp:end func_001749F0 */

/* localdecomp:start func_00174A60 */
s32 func_00174A60(PeerToggle *request) {
    PeerSlot *object;
    s32 status;

    if (request == 0) {
        return 0x17;
    }
    if (request->index > 0xFF) {
        return 0x17;
    }
    if ((object = func_001750C8(request->handle)) == 0) {
        return 0x17;
    }

    if (request->enabled) {
        status = func_0017C258(object->handle, request->index, 3);
        if ((status = func_00175AC0(status, 0x2A)) != 0) {
            return status;
        }
    } else {
        status = func_0017C258(object->handle, request->index, 0);
        if ((status = func_00175AC0(status, 0x2A)) != 0) {
            return status;
        }
    }

    return 0;
}
/* localdecomp:end func_00174A60 */
