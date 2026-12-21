#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void peer_reset_room(PeerRoom *);
extern s32 peer_check_room_audio(u32 *);
extern void peer_reset_requests(PeerRoom *);
extern s32 peer_request_room_offers(PeerRoom *);
extern s32 peer_offer_room_slots(PeerRoom *room, u32 target, s32 force);
/* --- end of declarations from other files --- */

extern void peer_update_room_audio(PeerRoom *);

/* localdecomp:start peer_check_room_audio */
/* peer_check_room_audio: Recompute audio availability in state. Return 0 when ready or -1
 * otherwise. */
s32 peer_check_room_audio(u32 *state) {
    peer_update_room_audio((PeerRoom *)state);
    return state[26] ? 0 : -1;
}
/* localdecomp:end peer_check_room_audio */

extern s32 peer_get_local_id(const u32 *, u32 *);
extern u32 peer_get_media_pool(const u32 *);
extern s32 peer_media_capacity(void *);
extern s32 peer_active_queue_count(void *);
extern s32 peer_chain_count(void *);

/* localdecomp:start peer_update_room_audio */
/* peer_update_room_audio: Enable audio in room only with connected members and sufficient codec
 * capacity. */
void peer_update_room_audio(PeerRoom *room) {
    u32 localId = 0xFFFF;
    s32 slotIndex;
    void *pool;
    s32 capacity;

    peer_get_local_id((u32 *)room->transport, &localId);
    for (slotIndex = 0; slotIndex < room->count; ++slotIndex) {
        if (room->entries[slotIndex].flags == 2)
            break;
    }
    if (slotIndex >= room->count) {
        room->active = 0;
        return;
    }
    pool = (void *)peer_get_media_pool((u32 *)room->transport);
    capacity = peer_media_capacity(pool);
    if (peer_active_queue_count(pool) >= capacity &&
        peer_chain_count(&room->chain) > (s32)((u32)capacity + 1U)) {
        room->active = 0;
        return;
    }
    room->active = 1;
}
/* localdecomp:end peer_update_room_audio */

/* localdecomp:start peer_offer_room_slots */
typedef struct {
    u32 words[4];
} RoomHeader_0017AB18;

typedef struct {
    u16 type;
    u16 current;
    u16 count;
    u16 pad;
    u32 localId;
} RoomCount_0017AB18;

extern s32 peer_get_local_id(const u32 *session, u32 *out);
extern u32 peer_current_channel_id(const u32 *session);
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_send_packet(PeerState *, u32, const void *, const void *, u32);

/* peer_offer_room_slots: Tell target how many slots it can use in room. Send even an empty offer
 * when force is set. Return the send result or 0 when skipped. */
s32 peer_offer_room_slots(PeerRoom *room, u32 target, s32 force) {
    RoomHeader_0017AB18 header;
    RoomCount_0017AB18 payload;
    u32 localId = 0xFFFF;
    s32 remaining;
    s32 count;

    peer_get_local_id((u32 *)room->transport, &localId);
    payload.localId = localId;
    payload.current = peer_current_channel_id((u32 *)room->transport);
    payload.type = 0xC;
    payload.count = 0;
    if ((remaining = room->count) > 0) {
        LobbyRequest *entry = room->entries;
        count = 0;
        for (; remaining != 0; remaining--, entry++) {
            if (entry->flags == 0 || entry->id == target) {
                count++;
            }
        }
        payload.count = count;
    }
    if (payload.count == 0 && room->enabled == 0) {
        payload.count++;
    }
    if (force != 0 || payload.count != 0) {
        peer_build_header(room, (u8 *)&header, 5, 0xC);
        return peer_send_packet(room->transport, target, &header, &payload, 0xC);
    }
    return 0;
}
/* localdecomp:end peer_offer_room_slots */

/* localdecomp:start peer_find_room_slot */
/* peer_find_room_slot: Return the request matching id in list or null. */
LobbyRequest *peer_find_room_slot(PeerRoom *list, s32 id) {
    s32 slotIndex;

    for (slotIndex = 0; slotIndex < list->count; slotIndex++) {
        if (list->entries[slotIndex].id == id) {
            return &list->entries[slotIndex];
        }
    }
    return 0;
}
/* localdecomp:end peer_find_room_slot */

extern s32 peer_get_local_id(const u32 *, u32 *);
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_broadcast(void *, u32, u8 *, const void *, u32);
extern void peer_clear_links(ChannelChain *);
extern void peer_clear_room_slot(u32 *);

/* localdecomp:start peer_request_room_offers */
/* peer_request_room_offers: Broadcast type 15 to request available slots in room. Return the send
 * result or -1 for a null or control room. */
s32 peer_request_room_offers(PeerRoom *room) {
    u32 localId = 0xFFFF;
    u8 buffer[16];

    if (room == 0 || room->id == 0) {
        return -1;
    }

    peer_get_local_id((u32 *)room->transport, &localId);
    peer_build_header(room, buffer, 15, 0);
    return peer_broadcast(room, localId, buffer, 0, 0);
}
/* localdecomp:end peer_request_room_offers */

/* localdecomp:start peer_reset_room */
/* peer_reset_room: Broadcast departure on room and release all member links and request slots. */
void peer_reset_room(PeerRoom *room) {
    u32 localId = 0xFFFF;
    u8 buffer[0x10];
    s32 slotIndex = 0;

    peer_get_local_id((u32 *)room->transport, &localId);
    peer_build_header(room, buffer, 0x10, 0);
    peer_broadcast(room, localId, buffer, 0, 0);
    peer_clear_links(&room->chain);
    for (; slotIndex < room->count; slotIndex++) {
        peer_clear_room_slot((u32 *)&room->entries[slotIndex]);
    }
}
/* localdecomp:end peer_reset_room */

LINKER_REMNANT("asm/mp_core/remnants", func_0017AD98);

extern void peer_clear_room_slot(u32 *);

/* localdecomp:start peer_reset_requests */
/* peer_reset_requests: Clear every request in room after leaving the channel. */
void peer_reset_requests(PeerRoom *room) {
    s32 slotIndex;

    for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
        peer_clear_room_slot((u32 *)&room->entries[slotIndex]);
    }
}
/* localdecomp:end peer_reset_requests */
