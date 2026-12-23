#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void peer_remove_member(PeerState *, u32);
extern s32 peer_report_duplicate(PeerState *peer, u16 first, s32 target, u16 second);
/* --- end of declarations from other files --- */

extern LobbyNode *peer_find_member(void **, u32);
typedef struct {
    u32 words[4];
} PeerMessageHeader;

typedef struct {
    u8 pad00[0x38];
    s32 flags;
} PeerMessageValue;

extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_send_packet(PeerState *, u32, const void *, const void *, u32);
extern LobbyNode *peer_lookup_member(LobbyNode *, u32);
extern void peer_move_member(LobbyNode *, s32);
extern LobbyNode *peer_create_member(PeerState *, const PeerParamsBlock *);
extern void peer_attach_member(PeerRoom *, LobbyNode *);
extern void *peer_find_channel(s32 *, s32);
extern void *peer_add_channel(void **, void *, u32);
extern void peer_detach_member(PeerRoom *, s32);
extern u32 peer_get_media_pool(const u32 *);
extern void peer_return_audio_queue(u32, void *);
extern void peer_return_codec(u32, void *);
extern void peer_unlink_member(LobbyNode **, u32);

/* localdecomp:start peer_copy_local_record */
/* peer_copy_local_record: Copy the local record of peer to out if index names a known member.
 * Return 0 or -1 for an unknown member. */
s32 peer_copy_local_record(PeerState *peer, u32 index, PeerRecord *out) {
    if (!peer_find_member((void **)peer, index)) {
        return -1;
    }

    *out = peer->record->payload.record;
    return 0;
}
/* localdecomp:end peer_copy_local_record */

/* localdecomp:start peer_send_member_flags */
/* peer_send_member_flags: Store flags for remote id on session and send message 17. Return 0
 * after the attempt or -1 for an invalid target. */
s32 peer_send_member_flags(PeerState *session, u32 id, s32 flags) {
    PeerMessageHeader header;
    s32 payload;
    PeerMessageValue *peer;

    if (id == 0xFFFF || id == session->localId) {
        return -1;
    }

    peer = (PeerMessageValue *)peer_find_member((void **)session, id);
    if (peer == 0) {
        return -1;
    }

    peer->flags = flags;
    payload = flags;
    peer_build_header(session->channels, (u8 *)&header, 0x11, 4);
    peer_send_packet(session, id, &header, &payload, 4);
    return 0;
}
/* localdecomp:end peer_send_member_flags */

/* localdecomp:start peer_register_member */
/* peer_register_member: Update or insert entry on peer and attach it to the control and requested
 * channels. Return its node. */
LobbyNode *peer_register_member(PeerState *peer, PeerParamsBlock *entry) {
    LobbyNode *node;
    PeerRoom *group;
    u8 message[16];
    u16 groupId;

    node = peer_lookup_member(peer->entries, entry->id);
    if (node) {
        peer_move_member(node, (s32)entry->field10);
    } else {
        node = peer_create_member(peer, entry);
        if (!peer->entries)
            peer->entries = node;
        node->next = peer->entries;
        node->prev = peer->entries->prev;
        node->next->prev = node;
        node->prev->next = node;
    }
    peer_attach_member(peer->channels, node);
    if ((s32)entry->field10 > 0) {
        group = peer_find_channel((s32 *)peer, (s32)entry->field10);
        if (!group) {
            group = peer_add_channel((void **)peer, (void *)entry->field10, 3);
            /* Request details of a previously unknown channel with message 7. */
            groupId = (u16)(s32)entry->field10;
            peer_build_header(group, message, 7, 2);
            peer_send_packet(peer, entry->id, message, &groupId, 2);
        }
        peer_attach_member(group, node);
    }
    return node;
}
/* localdecomp:end peer_register_member */

/* localdecomp:start peer_remove_member */
/* peer_remove_member: Unlink id from the channels of peer and return its audio queue and decoder
 * before removing the record. */
void peer_remove_member(PeerState *peer, u32 id) {
    LobbyNode *entry;
    void *group;

    entry = peer_lookup_member(peer->entries, id);
    if (!entry) {
        return;
    }

    if ((s32)entry->payload.params.field10 > 0) {
        group = peer_find_channel((s32 *)peer, (s32)entry->payload.params.field10);
        if (group) {
            peer_detach_member(group, entry->payload.params.id);
        }
    }

    if (peer->channels) {
        peer_detach_member(peer->channels, entry->payload.params.id);
    }

    if (entry->attachment) {
        peer_return_audio_queue(peer_get_media_pool((u32 *)peer), entry->attachment);
        entry->attachment = 0;
    }

    if (entry->binding) {
        peer_return_codec(peer_get_media_pool((u32 *)peer), entry->binding);
        entry->binding = 0;
    }

    peer_unlink_member(&peer->entries, entry->payload.params.id);
}
/* localdecomp:end peer_remove_member */

extern void *peer_find_channel(s32 *, s32);
extern PeerRoom *peer_audio_channel(PeerState *);

/* localdecomp:start peer_status */
/* peer_status: Refresh bit 3 for an available audio channel and return the flags of peer. */
u32 peer_status(PeerState *peer) {
    if (peer->current > 0) {
        peer_find_channel((s32 *)peer, peer->current);
    }
    if (peer_audio_channel(peer)) {
        peer->flags |= 8;
    } else {
        peer->flags &= ~8;
    }
    return peer->flags;
}
/* localdecomp:end peer_status */

/* The transport API at D_001A1B78 (entries used by these handlers). */
typedef struct {
    u8 pad00[0x24];
    void (*getLocal)(void *, u32 *, u32 *);
    u8 pad28[0x10];
    void (*close)(void *, void *);
    u8 pad3c[0x20];
    void (*update)(void *, void *);
} PeerEventTransportApi;

typedef struct {
    u8 pad00[0x20];
    u32 address;
    u8 pad24[4];
    u32 port;
} PeerMemberEndpoint;

typedef struct PeerSocketState {
    u8 pad00[0x68];
    PeerMemberEndpoint *peer;
    u8 pad6c[0x18];
    u32 address;
    u32 port;
    void *handle;
    u8 pad90[0x2C];
    enum { LOCAL_ADDRESS_DONE = 2 } state;
    u8 padC0[0x14];
    void (*onLocal)(struct PeerSocketState *, u32, u32);
} PeerSocketState;

extern PeerEventTransportApi *dme_transport_api;

/* localdecomp:start peer_finish_address_lookup */
/* peer_finish_address_lookup: Store the local endpoint on socket and its record, using zeroes if
 * failed. Signal completion to the registered callback. */
void peer_finish_address_lookup(PeerSocketState *socket, s32 failed) {
    if (failed == 0) {
        dme_transport_api->getLocal(socket->handle, &socket->address, &socket->port);
        socket->peer->address = socket->address;
        socket->state = LOCAL_ADDRESS_DONE;
        socket->peer->port = socket->port;
        if (socket->onLocal != 0) {
            socket->onLocal(socket, socket->address, socket->port);
        }
    } else {
        socket->port = 0;
        socket->address = 0;
        socket->peer->address = 0;
        socket->state = LOCAL_ADDRESS_DONE;
        socket->peer->port = socket->port;
        if (socket->onLocal != 0) {
            socket->onLocal(socket, socket->address, socket->port);
        }
    }
}
/* localdecomp:end peer_finish_address_lookup */

/* localdecomp:start peer_socket_event */
/* peer_socket_event: Handle a transport event for socket. Event 5 completes address lookup with
 * status. Update or close the supplied endpoint for other events. */
void peer_socket_event(void *transport, void *endpoint, s32 event, s32 status, PeerSocketState *socket) {
    if (socket == 0) {
        return;
    }
    switch (event) {
    case 0:
    case 1:
        break;
    case 2:
        dme_transport_api->update(socket->handle, endpoint);
        break;
    case 5:
        peer_finish_address_lookup(socket, status);
        return;
    case 3:
    case 4:
    case 6:
    case 7:
        dme_transport_api->close(socket->handle, endpoint);
        break;
    case 8:
        dme_transport_api->close(socket->handle, endpoint);
        break;
    }
}
/* localdecomp:end peer_socket_event */

extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_send_packet(PeerState *, u32, const void *, const void *, u32);

/* localdecomp:start peer_report_duplicate */
/* peer_report_duplicate: Send target the channel and source of a duplicate packet seen by peer.
 * Return the result of message 18. */
s32 peer_report_duplicate(PeerState *peer, u16 channel, s32 target, u16 source) {
    u8 header[16];
    u16 payload[2];

    payload[0] = channel;
    payload[1] = source;
    peer_build_header(peer->channels, header, 18, sizeof(payload));
    return peer_send_packet(peer, target, header, payload, sizeof(payload));
}
/* localdecomp:end peer_report_duplicate */
