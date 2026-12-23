#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern PeerLink *peer_next_room_link(void *);
extern void peer_free_room(PeerLink *);
extern void *peer_previous_room_link(void *);
extern u8 *peer_room_name(u8 *);
extern void peer_set_room_name(char *, const char *);
extern void peer_describe_room();
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_broadcast(void *, u32, u8 *, const void *, u32);
extern void *peer_allocate_room(void **, void *, void *, u32);
extern void *peer_lookup_room(void *, s32);
extern void peer_unlink_room(PeerLink *item);
extern s32 peer_room_id(void *p);
extern void peer_summarize_room(ChannelOwner *, ChannelSummary *);
/* --- end of declarations from other files --- */

extern u32 peer_random_state;
extern u32 peer_clock(void);

/* localdecomp:start peer_random_slot_value */
/* peer_random_slot_value: Return a 15-bit draw for choosing a member to replace in a full room.
 * Seed from the clock on first use. */
u32 peer_random_slot_value(void) {
    if (!peer_random_state) {
        peer_random_state = peer_clock();
    }
    peer_random_state = peer_random_state * 214013u + 2531011u;
    return ((s32)peer_random_state >> 16) & 0x7FFF;
}
/* localdecomp:end peer_random_slot_value */

/* localdecomp:start peer_clear_room_slot */
/* peer_clear_room_slot: Clear the request in slot and set its member ID to 0xFFFF. */
void peer_clear_room_slot(u32 *slot) {
    slot[0] = 0xFFFF;
    slot[2] = 0;
    slot[1] = 0;
    slot[3] = 0;
    slot[4] = 0;
}
/* localdecomp:end peer_clear_room_slot */

extern LobbyNode *peer_find_member(void **, u32);
extern u32 peer_clock(void);

/* localdecomp:start peer_init_room_slot */
/* peer_init_room_slot: Bind request to member id of session and start its timer with the supplied
 * flags and zero retries. */
void peer_init_room_slot(PeerState *session, LobbyRequest *request, u32 flags, u32 id) {
    request->flags = flags;
    request->id = id;
    request->entry = peer_find_member((void **)session, id);
    request->time = peer_clock();
    request->status = 0;
}
/* localdecomp:end peer_init_room_slot */

typedef struct {
    PeerLink link;
    void *transport;
    s32 id;
    u8 nameStart;
    u8 pad11[0x3F];
    ChannelChain chain;
    s32 enabled;
    s32 count;
    LobbyRequest *entries;
    s32 reserved64;
    s32 active;
    u32 lastBroadcast;
    u32 lastRefresh;
    u32 pendingTime;
    u32 pending[3];
} AllocatedChannelRoom;

extern s32 dme_heap_free(void *);
extern void peer_clear_links(ChannelChain *);
extern s32 dme_heap_calloc(void *, unsigned long);
extern u32 peer_clock(void);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start peer_allocate_room */
/* peer_allocate_room: Allocate a channel for transport with id and count slots and link after
 * head. A zero count selects 32 growable slots. Return the room or null. */
void *peer_allocate_room(void **transport, void *head, void *id, u32 count) {
    AllocatedChannelRoom *room = 0;
    u32 now;
    s32 slotIndex;

    dme_heap_calloc(&room, sizeof(AllocatedChannelRoom));
    if (room != 0) {
        now = peer_clock();
        room->transport = transport;
        room->id = (s32)id;
        room->link.next = 0;
        room->link.prev = 0;
        room->reserved64 = 0;
        room->lastRefresh = 0;
        room->lastBroadcast = now;
        room->pendingTime = 0;
        room->active = 0;
        room->nameStart = 0;
        room->enabled = count;
        room->count = room->enabled ? room->enabled : 0x20;
        dme_heap_calloc(&room->entries, room->count * sizeof(LobbyRequest));
        for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
            room->entries[slotIndex].time = now;
        }
        func_0011D534(room->pending, 0, sizeof(room->pending));
        room->chain.head = 0;
        room->chain.count = 0;
        if (head != 0) {
            room->link.prev = head;
            room->link.next = ((PeerLink *)head)->next;
            room->link.prev->next = &room->link;
            room->link.next->prev = &room->link;
        } else {
            room->link.prev = &room->link;
            room->link.next = &room->link;
        }
    }
    return room;
}
/* localdecomp:end peer_allocate_room */
/* localdecomp:start peer_free_room */
/* peer_free_room: Free the detached room, its member list and request slots. */
void peer_free_room(PeerLink *room) {
    if (room != 0) {
        peer_clear_links(&((PeerRoom *)room)->chain);
        if (((PeerRoom *)room)->entries != 0) {
            dme_heap_free(&((PeerRoom *)room)->entries);
            ((PeerRoom *)room)->entries = 0;
            ((PeerRoom *)room)->count = 0;
        }
        dme_heap_free(&room);
    }
}
/* localdecomp:end peer_free_room */

/* localdecomp:start peer_next_room_link */
/* peer_next_room_link: Return the next link of room for teardown. */
PeerLink *peer_next_room_link(void *room) {
    return *(PeerLink **)((u8 *)room + 0x0);
}
/* localdecomp:end peer_next_room_link */

/* localdecomp:start peer_previous_room_link */
/* peer_previous_room_link: Return the link at offset 4 of room for reverse traversal. */
void *peer_previous_room_link(void *room) {
    return *(void **)((u8 *)room + 0x4);
}
/* localdecomp:end peer_previous_room_link */

typedef struct PeerRoomRingNode {
    u8 pad00[4];
    struct PeerRoomRingNode *next;
    u8 pad08[4];
    s32 key;
} PeerRoomRingNode;

/* localdecomp:start peer_lookup_room */
/* peer_lookup_room: Walk the ring from head and return the room matching key or null. */
void *peer_lookup_room(void *head, s32 key) {
    PeerRoomRingNode *node = head;

    while (node != 0) {
        if (node->key == key) {
            break;
        }
        node = node->next;
        if (node == head) {
            node = 0;
            break;
        }
    }
    return node;
}
/* localdecomp:end peer_lookup_room */

/* localdecomp:start peer_unlink_room */
/* peer_unlink_room: Splice item out of its doubly linked room ring. */
void peer_unlink_room(PeerLink *item) {
    item->next->prev = item->prev;
    item->prev->next = item->next;
}
/* localdecomp:end peer_unlink_room */

extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start peer_set_room_name */
/* peer_set_room_name: Copy name into the 64-byte field of room and terminate it. */
void peer_set_room_name(char *room, const char *name) {
    func_00120D28(room + 0x10, name, 0x40);
    room[0x4F] = 0;
}
/* localdecomp:end peer_set_room_name */

/* localdecomp:start peer_room_name */
/* peer_room_name: Return a pointer to the name inside room. */
u8 * peer_room_name(u8 *room) {
    return room + 16;
}
/* localdecomp:end peer_room_name */

/* localdecomp:start peer_room_id */
/* peer_room_id: Return the channel number of room for outgoing media headers. */
s32 peer_room_id(void *room) {
    return *(s32 *)((u8 *)room + 0xC);
}
/* localdecomp:end peer_room_id */

typedef struct {
    u8 pad00[0x38];
    u32 flags;
} SendNode;

extern u32 peer_next_audio_sequence(u32 *state);
extern u32 peer_next_image_sequence(u32 *state);
extern u32 peer_next_packet_sequence(u32 *state);
extern u32 peer_entry_list(const u32 *session);
extern u32 peer_local_record(const u32 *session);
extern s32 peer_forward_packet(void *arg0, void *arg1, s32 initial, LobbyNode *entry);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start peer_broadcast */
/* peer_broadcast: Send size bytes of data with header to channel members other than self. Return
 * -1 if a forward fails or 0 otherwise. */
s32 peer_broadcast(void *channel, u32 self, u8 *header, const void *data, u32 size) {
    PeerRoom *room = (PeerRoom *)channel;
    u8 buffer[0x500];
    u32 mediaSequence;
    s32 first;
    s32 mediaKind;
    s32 result;
    s32 length;
    const u8 *src;
    u32 chunk;
    s32 slotIndex;
    LobbyNode *node;
    LobbyNode *end;
    u8 *out;

    out = buffer;
    first = 1;
    __builtin_memcpy(buffer, header, 8);
    mediaKind = 0;
    result = 0;
    src = data;
next:
    {
        length = 8;
        switch (header[0] & 0x7F) {
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x2F:
            mediaKind = 1;
            mediaSequence = peer_next_audio_sequence((u32 *)room->transport);
            length = 12;
            __builtin_memcpy(out + 8, &mediaSequence, sizeof(mediaSequence));
            break;
        case 0x30:
            mediaSequence = peer_next_image_sequence((u32 *)room->transport);
            if (first) {
                /* Image sequence bits 29 and 30 mark the first and last fragments. */
                mediaSequence |= 0x20000000;
            }
            if (size < 0x1F9) {
                mediaSequence |= 0x40000000;
            }
            __builtin_memcpy(out + 8, &mediaSequence, sizeof(mediaSequence));
            length = 12;
            mediaKind = 2;
            break;
        }
        chunk = size;
        if ((header[0] & 0x7F) == 0x30) {
            /* An image fragment holds at most 504 bytes. */
            chunk = (s32)size < 0x1F9 ? size : 0x1F8;
            *(u16 *)(buffer + 2) = chunk;
        }
        func_0011D380(buffer + length, src, chunk);
        size -= chunk;
        length += chunk;
        src += chunk;
        if (room->id > 0) {
            for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
                node = room->entries[slotIndex].entry;
                if (node == 0) {
                    continue;
                }
                if (room->enabled == 0) {
                    if (mediaKind == 1 && (((SendNode *)node)->flags & 0x20000)) {
                        continue;
                    }
                    if (mediaKind == 2 && (((SendNode *)node)->flags & 0x10000)) {
                        continue;
                    }
                }
                if (room->entries[slotIndex].flags != 2) {
                    continue;
                }
                if (room->entries[slotIndex].id == self) {
                    continue;
                }
                if (length != peer_forward_packet(room->transport, buffer, length, node)) {
                    result = -1;
                }
            }
        } else {
            node = (LobbyNode *)peer_entry_list((u32 *)room->transport);
            while ((end = (LobbyNode *)peer_local_record((u32 *)room->transport)) != (node = node->next)) {
                if (length != peer_forward_packet(room->transport, buffer, length, node)) {
                    result = -1;
                }
            }
        }
        if (size != 0) {
            first = 0;
            *(u16 *)(buffer + 6) = peer_next_packet_sequence((u32 *)room->transport);
            goto next;
        }
    }
    return result;
}
/* localdecomp:end peer_broadcast */
/* localdecomp:start peer_describe_room */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 8 diffs: this C stores message->size last and the three fields in reverse
 * order, where retail stores type before loading the two source fields and then +6, +2, +4;
 * storing type first (so the loads cannot move above it) makes gcc copy source out of $a0 before
 * the argument setup (14-16), and the permuter's 3-diff output reads an uninitialised pointer.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (8 diffs) */
typedef struct {
    u8 pad00[0x0C];
    u16 channel;
    u8 pad0e[2];
    char name[0x48];
    u16 limit;
} RoomDescriptionSource;

typedef struct {
    u16 size;
    u16 channel;
    u16 limit;
    u16 owner;
    char name[0x3C];
} RoomDescription;

extern char *func_00120D28(char *, const char *, u32);

/* peer_describe_room: Fill message with the channel, membership limit and terminated name from
 * source for a type 6 announcement. */
void peer_describe_room(RoomDescriptionSource *source, RoomDescription *message) {
    u16 id = source->limit;
    u16 index = source->channel;

    message->size = 0x44;
    message->owner = id;
    message->channel = index;
    message->limit = id;
    func_00120D28(message->name, source->name, 0x3C);
    message->name[0x3B] = 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_describe_room\n"
    ".ent peer_describe_room\n"
    "peer_describe_room:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x10\n"
    "	addiu $2, $0, 0x44\n"
    "	sd $16, 0x0($sp)\n"
    "	daddu $16, $5, $0\n"
    "	sd $31, 0x8($sp)\n"
    "	addiu $6, $0, 0x3C\n"
    "	sh $2, 0x0($16)\n"
    "	addiu $5, $4, 0x10\n"
    "	lhu $7, 0x58($4)\n"
    "	lhu $3, 0xC($4)\n"
    "	addiu $4, $16, 0x8\n"
    "	sh $7, 0x6($16)\n"
    "	sh $3, 0x2($16)\n"
    "	jal func_00120D28\n"
    "	sh $7, 0x4($16)\n"
    "	sb $0, 0x43($16)\n"
    "	ld $31, 0x8($sp)\n"
    "	ld $16, 0x0($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x10\n"
    ".set at\n"
    ".set reorder\n"
    ".end peer_describe_room\n"
);
#endif
/* localdecomp:end peer_describe_room */

extern s32 peer_chain_count(void *);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start peer_summarize_room */
/* peer_summarize_room: Copy the channel ID, name and member count of owner to out for
 * enumeration. */
void peer_summarize_room(ChannelOwner *owner, ChannelSummary *out) {
    out->type = owner->type;
    func_00120D28(out->name, owner->name, sizeof(out->name));
    out->name[59] = 0;
    out->count = peer_chain_count(&owner->chain);
}
/* localdecomp:end peer_summarize_room */

typedef struct {
    u8 type;
    u8 channel;
    u16 size;
    u16 source;
    u16 sequence;
} PeerPacketHeader;

typedef struct {
    u8 pad00[8];
    u32 *transport;
    u8 id;
} PeerRoomSender;

extern s32 peer_get_local_id(const u32 *, u32 *);
extern u32 peer_next_packet_sequence(u32 *state);
extern u32 peer_clock(void);
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start peer_build_header */
/* peer_build_header: Write the eight-byte header for room to out with type, payload size, local
 * ID and the next sequence number. */
void peer_build_header(void *room, u8 *out, s32 type, s32 size) {
    PeerRoomSender *channel = room;
    PeerPacketHeader *header = (PeerPacketHeader *)out;
    u32 source = 0xFFFF;
    u16 sequence;
    u8 id;

    peer_get_local_id(channel->transport, &source);
    header->type = type | 0x80;
    header->size = size;
    sequence = peer_next_packet_sequence(channel->transport);
    id = channel->id;
    header->sequence = sequence;
    header->channel = id;
    header->source = source;
}
/* localdecomp:end peer_build_header */
/* localdecomp:start peer_grow_room */
/* peer_grow_room: Double the request slots for a growable room. Return 0 on success or -1 for a
 * fixed room, null room or allocation failure. */
s32 peer_grow_room(PeerRoom *room) {
    LobbyRequest *old;
    u32 now;
    s32 slotIndex;

    if (room == 0 || room->enabled != 0) {
        return -1;
    }
    now = peer_clock();
    old = room->entries;
    dme_heap_calloc(&room->entries, room->count * 2 * sizeof(LobbyRequest));
    if (room->entries == 0) {
        room->entries = old;
        return -1;
    }
    for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
        room->entries[slotIndex] = old[slotIndex];
    }
    dme_heap_free(&old);
    room->count *= 2;
    for (; slotIndex < room->count; slotIndex++) {
        func_0011D534((void *)(slotIndex * sizeof(LobbyRequest) + (u32)room->entries), 0, sizeof(LobbyRequest));
        room->entries[slotIndex].time = now;
    }
    return 0;
}
/* localdecomp:end peer_grow_room */

typedef struct {
    u32 value;
    u32 time;
} TimePacket;

extern u32 peer_clock(void);
extern void peer_init_room_slot(PeerState *, LobbyRequest *, u32, u32);
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_send_packet(PeerState *, u32, const void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern u32 peer_current_channel_id(const u32 *);
extern void peer_clear_room_slot(u32 *);
extern void peer_set_flags(u32 *, u32);
extern s32 peer_request_room_offers(PeerRoom *);
extern s32 peer_get_local_id(const u32 *, u32 *);
extern s32 peer_broadcast(void *, u32, u8 *, const void *, u32);
extern void peer_clear_flags(u32 *, u32);
extern s32 peer_join_channel(PeerState *, s32);

/* localdecomp:start peer_tick_room */
/* peer_tick_room: Retry pending joins, probe members and refresh the channel of session. Return
 * 0. */
s32 peer_tick_room(PeerRoom *session) {
    u8 pendingHeader[16];
    u8 header[16];
    TimePacket packet;
    u16 channelId;
    u32 localId;
    s32 slotIndex;
    s32 active = 0;
    u32 now = peer_clock();
    LobbyRequest *peer;

    if (session->pendingTime != 0 && now - session->pendingTime > 2000U) {
        for (slotIndex = 0; slotIndex < session->count; slotIndex++) {
            if (session->entries[slotIndex].flags == 0)
                break;
        }
        if (slotIndex < session->count) {
            peer_init_room_slot(session->transport, &session->entries[slotIndex], 1, session->pending.address);
            peer_build_header(session, pendingHeader, 8, 0);
            peer_send_packet(session->transport, session->pending.address, pendingHeader, 0, 0);
        }
        session->pendingTime = 0;
        func_0011D534(&session->pending, 0, 12);
    }

    for (slotIndex = 0; slotIndex < session->count; slotIndex++) {
        peer = &session->entries[slotIndex];
        if (peer->flags != 2)
            continue;
        if ((s32)(now - peer->time) >= 1500) {
            /* After 16 unanswered probes the slot is freed. */
            if (peer->status++ < 16U) {
                peer->time = now;
                channelId = peer_current_channel_id((u32 *)session->transport);
                peer_build_header(session, header, 1, 2);
                peer_send_packet(session->transport, peer->id, header, &channelId, 2);
            } else {
                peer_clear_room_slot((u32 *)peer);
                continue;
            }
        }
        active++;
    }

    if (session->id > 0) {
        if (active > 0) {
            peer_set_flags((u32 *)session->transport, 4);
            if (active < session->count && session->enabled && (s32)(now - session->lastRefresh) > 6000) {
                peer_request_room_offers(session);
                session->lastRefresh = now;
            }
            if (now - session->lastBroadcast > 1500U) {
                localId = 0xFFFF;
                packet.value = 0;
                packet.time = now;
                peer_get_local_id((u32 *)session->transport, &localId);
                peer_build_header(session, header, 3, 8);
                peer_broadcast(session, localId, header, &packet, 8);
                session->lastBroadcast = now;
            }
        } else {
            peer_clear_flags((u32 *)session->transport, 4);
            /* An empty room retries its join after three seconds. */
            if ((s32)(now - session->lastRefresh) > 3000) {
                peer_join_channel(session->transport, session->id);
                session->lastRefresh = now;
            }
        }
    }
    return 0;
}
/* localdecomp:end peer_tick_room */
