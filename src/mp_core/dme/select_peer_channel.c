#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *dme_find_peer_slot(void *);
extern s32 dme_map_peer_error(s32, s32);
extern s32 peer_api_join(PeerState *, s32);
extern s32 peer_api_leave(PeerState *, s32);
extern s32 peer_collect_channel_count(void *, PeerSlot *, const ChannelSummary *);
extern s32 peer_api_list_channels(PeerState *, ChannelVisitor, PeerSlot *);
extern DmeClient *dme_client_at(DmeConnection *, s32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 peer_collect_client_status(void *, PeerSlot *, const void *);
extern s32 peer_api_list_members(PeerState *, ClientVisitor, PeerSlot *);

/* localdecomp:start dme_select_peer_channel */
/* dme_select_peer_channel: Select the key at index for connection. Return 0 on success, 23 for
 * invalid input or 42 when selection fails. */
s32 dme_select_peer_channel(DmeConnection *connection, u32 index) {
    PeerSlot *slot;
    s32 result;

    slot = dme_find_peer_slot(connection);
    if (!slot) {
        return 0x17;
    }
    if (index >= slot->count) {
        return 0x17;
    }

    slot->selectedIndex = index;
    result = dme_map_peer_error(peer_api_join(slot->handle, slot->keys[index]), 0x2A);
    if (result != 0) {
        return result;
    }

    slot->selected = 1;
    return result;
}
/* localdecomp:end dme_select_peer_channel */

/* localdecomp:start dme_deselect_peer_channel */
/* dme_deselect_peer_channel: Deselect the key at index for connection and clear the selection
 * flag on success. Return 0, 23 for invalid input or 42 on failure. */
s32 dme_deselect_peer_channel(DmeConnection *connection, u32 index) {
    PeerSlot *slot;
    s32 result;

    slot = dme_find_peer_slot(connection);
    if (slot == 0) {
        return 0x17;
    }
    if (index >= slot->count) {
        return 0x17;
    }
    result = dme_map_peer_error(peer_api_leave(slot->handle, slot->keys[index]), 0x2A);
    if (result == 0)
        slot->selected = 0;
    return result;
}
/* localdecomp:end dme_deselect_peer_channel */

/* localdecomp:start dme_get_channel_count */
/* dme_get_channel_count: Look up the member count for channel index on connection and copy it to
 * out. Return 0, 23 for invalid input, 41 for an unanswered query or 42 on failure. */
s32 dme_get_channel_count(DmeConnection *connection, u32 index, PeerSelection *out) {
    PeerSlot *slot;
    s32 request;
    s32 result;

    if (!out) {
        return 23;
    }
    slot = dme_find_peer_slot(connection);
    if (!slot || index >= slot->count) {
        return 23;
    }

    slot->selection.connection = connection;
    slot->selection.index = index;
    slot->pending = 1;
    request = peer_api_list_channels(slot->handle, peer_collect_channel_count, slot);
    if (slot->pending) {
        return 41;
    }

    slot->pending = 0;
    result = dme_map_peer_error(request, 42);
    if (result) {
        return result;
    }
    *out = slot->selection;
    return result;
}
/* localdecomp:end dme_get_channel_count */

/* localdecomp:start dme_query_peer_status */
/* dme_query_peer_status: Look up client index on connection. Write presence and status to out,
 * leaving both zero if no reply arrives. Return 0 or 23 for bad arguments. */
s32 dme_query_peer_status(DmeConnection *connection, u32 index, PeerLookup *out) {
    PeerSlot *slot;

    if (out == 0) {
        return 0x17;
    }
    out->connection = connection;
    out->index = index;
    out->value = 0;
    out->status = 0;
    if (index >= 0x100) {
        return 0x17;
    }
    slot = dme_find_peer_slot(connection);
    if (slot == 0) {
        return 0x17;
    }
    if (dme_client_at(connection, index)) {
        slot->pending = 1;
        func_0011D380(&slot->lookup, out, sizeof(PeerLookup));
        if (peer_api_list_members(slot->handle, peer_collect_client_status, slot) == 0 && slot->pending == 0) {
            func_0011D380(out, &slot->lookup, sizeof(PeerLookup));
        }
        slot->pending = 0;
    }
    return 0;
}
/* localdecomp:end dme_query_peer_status */
