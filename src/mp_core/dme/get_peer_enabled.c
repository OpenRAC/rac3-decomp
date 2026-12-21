#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *dme_find_peer_slot(void *);
extern s32 dme_map_peer_error(s32, s32);
extern u32 peer_api_status(PeerState *);
typedef struct {
    u8 pad00[4];
    DmeConnection *handle;
    u32 index;
    s32 enabled;
} PeerToggle;
extern s32 peer_api_set_flags(PeerState *, u32, s32);

/* localdecomp:start dme_get_peer_enabled */
/* dme_get_peer_enabled: Report through out whether connection has flag 8 and its peer slot is
 * enabled. Return 0 or 23 for invalid input. */
s32 dme_get_peer_enabled(DmeConnection *connection, s32 *out) {
    PeerSlot *entry;

    if (out == 0) {
        return 0x17;
    }
    entry = dme_find_peer_slot(connection);
    if (entry == 0) {
        return 0x17;
    }
    if ((peer_api_status(entry->handle) & 8) && entry->enabled)
        *out = 1;
    else
        *out = 0;
    return 0;
}
/* localdecomp:end dme_get_peer_enabled */

/* localdecomp:start dme_set_peer_enabled */
/* dme_set_peer_enabled: Set the requested client's flags to 3 or 0 according to request. Return
 * 0, 23 for invalid input or 42 on failure. */
s32 dme_set_peer_enabled(PeerToggle *request) {
    PeerSlot *slot;
    s32 status;

    if (request == 0) {
        return 0x17;
    }
    if (request->index > 0xFF) {
        return 0x17;
    }
    if ((slot = dme_find_peer_slot(request->handle)) == 0) {
        return 0x17;
    }

    if (request->enabled) {
        status = peer_api_set_flags(slot->handle, request->index, 3);
        if ((status = dme_map_peer_error(status, 0x2A)) != 0) {
            return status;
        }
    } else {
        status = peer_api_set_flags(slot->handle, request->index, 0);
        if ((status = dme_map_peer_error(status, 0x2A)) != 0) {
            return status;
        }
    }

    return 0;
}
/* localdecomp:end dme_set_peer_enabled */

extern PeerSlot *dme_peer_slots[4];
extern s32 dme_stream_initialized;
extern s32 dme_stream_users;
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_acquire_stream_service */
/* dme_acquire_stream_service: Clear the peer slots on first use and count one more user. Return
 * 0. */
s32 dme_acquire_stream_service(void) {
    if (!dme_stream_users) {
        func_0011D534(dme_peer_slots, 0, sizeof(dme_peer_slots));
        dme_stream_initialized = 1;
    }
    dme_stream_users++;
    return 0;
}
/* localdecomp:end dme_acquire_stream_service */

extern s32 dme_stream_users;
extern s32 dme_stream_initialized;

/* localdecomp:start dme_release_stream_service */
/* dme_release_stream_service: Drop one user and disable the service when the last user leaves.
 * Return 0. */
s32 dme_release_stream_service(void) {
    if (dme_stream_users == 1) {
        dme_stream_initialized = 0;
    }
    dme_stream_users--;
    return 0;
}
/* localdecomp:end dme_release_stream_service */
