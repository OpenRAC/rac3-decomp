#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 peer_receive_audio();
extern s32 peer_receive_image();
extern s32 peer_receive_control();
/* --- end of declarations from other files --- */

typedef struct {
    u8 type;
    u8 channel;
    u16 length;
    u16 id;
    u16 sequence;
} ChannelHeader;

typedef struct {
    u8 pad00[0x34];
    u32 id;
} ChannelPeer;

typedef struct {
    u8 pad00[0x1C];
    u32 time;
    u8 pad20[0x18];
    u32 flags;
    u8 pad3c[0x844 - 0x3C];
    void *decoder;
    void *stream;
    u8 pad84c[8];
    u32 sequence;
    s32 rawSize;
    void *raw;
} ChannelObject;

extern u32 peer_clock(void);
extern s32 peer_chain_count(void *p);
extern ChannelLink *peer_find_member_link(ChannelChain *chain, s32 id);
extern s32 peer_forward_packet(void *arg0, void *arg1, s32 initial, LobbyNode *entry);
extern LobbyNode *peer_find_member(void **session, u32 id);
extern u32 peer_get_media_pool(const u32 *state);
extern void *peer_acquire_audio_queue();
extern u32 peer_media_flags(const u32 *session);
extern void peer_mark_media(u32 *session, u32 mask);
extern void peer_unmark_media(u32 *session, u32 mask);
extern void peer_queue_audio();

/* localdecomp:start peer_receive_audio */
/* peer_receive_audio: Relay the size-byte packet from peer to eligible room members. Queue tagged
 * data by header codec and sequence. Return -1 for an unknown type or 0 otherwise. */
s32 peer_receive_audio(PeerRoom *room, ChannelHeader *header, ChannelPeer *peer, u8 *data, s32 size) {
    u32 tag;
    s32 codecType;
    u32 now;
    s32 tracked;
    ChannelLink *link;
    LobbyRequest *request;
    ChannelObject *object;
    s32 slotIndex;
    s32 routeIndex;
    u32 flags;

    now = peer_clock();
    switch (header->type) {
    case 0x20:
        codecType = 0x21;
        break;
    case 0x21:
        codecType = 0x22;
        break;
    case 0x22:
        codecType = 0x23;
        break;
    case 0x23:
        codecType = 0x24;
        break;
    case 0x2F:
        codecType = 0x3F;
        break;
    default:
        return -1;
    }
    tracked = 0;
    if (room->enabled != 0) {
        peer_chain_count(&room->chain);
        tracked = 1;
    }
    link = 0;
    if (tracked) {
        link = peer_find_member_link(&room->chain, header->id);
    }
    for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
        request = &room->entries[slotIndex];
        if (request->flags != 2) {
            continue;
        }
        if (request->id == peer->id) {
            request->time = now;
            request->status = 0;
            continue;
        }
        if (request->id == header->id) {
            continue;
        }
        if (!tracked) {
            continue;
        }
        if (link != 0) {
            for (routeIndex = 3; routeIndex >= 0; routeIndex--) {
                if (link->slots[routeIndex] == request->id) {
                    break;
                }
            }
            if (routeIndex >= 0) {
                continue;
            }
        }
        peer_forward_packet(room->transport, data, size, request->entry);
    }
    object = (ChannelObject *)peer_find_member((void **)room->transport, header->id);
    if (object == 0 || (object->flags & 2)) {
        return 0;
    }
    data += 8;
    size -= 12;
    __builtin_memcpy(&tag, data, sizeof(tag));
    data += 4;
    if (object->stream == 0) {
        object->stream = peer_acquire_audio_queue(peer_get_media_pool((u32 *)room->transport));
        if (object->stream == 0) {
            return 0;
        }
    }
    flags = peer_media_flags((u32 *)object);
    if (size != 0) {
        object->time = now;
        /* An empty payload closes the stream. Bit 13 schedules a drain. */
        if (!(flags & 0x4000)) {
            peer_unmark_media((u32 *)object, 0x1000);
            peer_mark_media((u32 *)object, 0x4000);
        }
    } else {
        object->time = 0;
        peer_unmark_media((u32 *)object, 0x4000);
    }
    peer_mark_media((u32 *)object, 0x2000);
    peer_queue_audio(object->stream, codecType, tag, data, size);
    return 0;
}
/* localdecomp:end peer_receive_audio */
/* localdecomp:start peer_receive_image */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 5 diffs:
 * register choice only: the `delta >= -16` test lands in $v1 (retail $v0) and the
 * `tag + 1` temporary in $v0 (retail $v1); local register variables are not honoured there.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (5 diffs) */
extern s32 dme_heap_alloc(void *out, unsigned long size);
extern struct ReplyTable *peer_allocate_image_ring(void);
extern void peer_queue_image_fragment();
extern s32 peer_image_size();
extern void *func_0011D380(void *, const void *, u32);

/* peer_receive_image: Relay size bytes from peer in room and assemble data by the sequence after
 * header. Return 0 or -1 on invalid input or decoder failure. */
s32 peer_receive_image(PeerRoom *room, ChannelHeader *header, ChannelPeer *peer, u8 *data, s32 size) {
    u32 tag;
    u32 now;
    s32 tracked;
    ChannelLink *link;
    LobbyRequest *request;
    ChannelObject *object;
    s32 slotIndex;
    s32 routeIndex;
    s32 delta;

    now = peer_clock();
    object = (ChannelObject *)peer_find_member((void **)room->transport, header->id);
    if (object == 0) {
        return -1;
    }
    if (header->type != 0x30) {
        return -1;
    }
    tracked = 0;
    if (room->enabled != 0) {
        peer_chain_count(&room->chain);
        tracked = 1;
    }
    link = tracked ? peer_find_member_link(&room->chain, header->id) : 0;
    for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
        request = &room->entries[slotIndex];
        if (request->flags != 2) {
            continue;
        }
        if (request->id == peer->id) {
            request->time = now;
            request->status = 0;
            continue;
        }
        if (request->id == header->id) {
            continue;
        }
        if (!tracked) {
            continue;
        }
        if (link != 0) {
            for (routeIndex = 3; routeIndex >= 0; routeIndex--) {
                if (link->slots[routeIndex] == request->id) {
                    break;
                }
            }
            if (routeIndex >= 0) {
                continue;
            }
        }
        peer_forward_packet(room->transport, data, size, request->entry);
    }
    if (object->flags & 1) {
        return 0;
    }
    data += 8;
    __builtin_memcpy(&tag, data, sizeof(tag));
    size -= 12;
    data += 4;
    /* Both boundary bits set means the entire image fits in one packet. */
    if ((tag & 0x60000000) != 0x60000000) {
        if (object->decoder == 0) {
            object->decoder = peer_allocate_image_ring();
            if (object->decoder == 0) {
                return -1;
            }
        }
    } else if (object->decoder == 0) {
        goto raw;
    }
    peer_queue_image_fragment(object->decoder, tag, data, size);
    if (peer_image_size(object->decoder) != 0) {
        peer_mark_media((u32 *)object, 0x40000000);
    }
    goto done;
raw:
    delta = tag - object->sequence;
    if (delta < 0) {
        if (delta >= -16) {
            return 0;
        }
    }
    if ((u32)size > 0x800) {
        return -1;
    }
    if (object->raw == 0) {
        dme_heap_alloc(&object->raw, 0x800);
        if (object->raw == 0) {
            return 0;
        }
    }
    func_0011D380(object->raw, data, size);
    object->rawSize = size;
    peer_mark_media((u32 *)object, 0x40000000);
    object->sequence = tag + 1;
done:
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_receive_image\n"
    ".ent peer_receive_image\n"
    "peer_receive_image:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	sd $16, 0x10($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	sd $19, 0x28($sp)\n"
    "	daddu $19, $7, $0\n"
    "	sd $20, 0x30($sp)\n"
    "	daddu $20, $8, $0\n"
    "	sd $22, 0x40($sp)\n"
    "	daddu $22, $5, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $23, 0x48($sp)\n"
    "	sd $fp, 0x50($sp)\n"
    "	sd $31, 0x58($sp)\n"
    "	jal peer_clock\n"
    "	sw $6, 0x4($sp)\n"
    "	sw $2, 0x8($sp)\n"
    "	lw $4, 0x8($16)\n"
    "	jal peer_find_member\n"
    "	lhu $5, 0x4($22)\n"
    "	daddu $18, $2, $0\n"
    "	beqz $18, .L00179F50\n"
    "	addiu $2, $0, -0x1\n"
    "	lbu $4, 0x0($22)\n"
    "	addiu $3, $0, 0x30\n"
    "	bnel $4, $3, .L00179F54\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $2, 0x58($16)\n"
    "	beqz $2, .L00179D38\n"
    "	daddu $fp, $0, $0\n"
    "	addiu $4, $16, 0x50\n"
    "	jal peer_chain_count\n"
    "	addiu $fp, $0, 0x1\n"
    ".L00179D38:\n"
    "	beqz $fp, .L00179D50\n"
    "	daddu $17, $0, $0\n"
    "	lhu $5, 0x4($22)\n"
    "	jal peer_find_member_link\n"
    "	addiu $4, $16, 0x50\n"
    "	daddu $17, $2, $0\n"
    ".L00179D50:\n"
    "	lw $7, 0x5C($16)\n"
    "	blez $7, .L00179E24\n"
    "	daddu $23, $0, $0\n"
    "	daddu $21, $0, $0\n"
    ".L00179D60:\n"
    "	lw $2, 0x60($16)\n"
    "	addu $5, $2, $21\n"
    "	addiu $2, $0, 0x2\n"
    "	lw $3, 0x8($5)\n"
    "	bnel $3, $2, .L00179E18\n"
    "	addiu $23, $23, 0x1\n"
    "	lw $4, 0x4($sp)\n"
    "	lw $3, 0x0($5)\n"
    "	lw $2, 0x34($4)\n"
    "	bnel $3, $2, .L00179DA0\n"
    "	lhu $2, 0x4($22)\n"
    "	sw $0, 0x10($5)\n"
    "	lw $6, 0x8($sp)\n"
    "	b .L00179E10\n"
    "	sw $6, 0xC($5)\n"
    "	nop\n"
    ".L00179DA0:\n"
    "	beql $3, $2, .L00179E18\n"
    "	addiu $23, $23, 0x1\n"
    "	beql $fp, $0, .L00179E18\n"
    "	addiu $23, $23, 0x1\n"
    "	beql $17, $0, .L00179E00\n"
    "	lw $7, 0x4($5)\n"
    "	lw $2, 0x18($17)\n"
    "	beq $2, $3, .L00179DF4\n"
    "	addiu $4, $0, 0x3\n"
    "	daddu $6, $3, $0\n"
    "	addiu $3, $17, 0x18\n"
    "	addiu $4, $4, -0x1\n"
    ".L00179DD0:\n"
    "	bltz $4, .L00179DFC\n"
    "	addiu $3, $3, -0x4\n"
    "	lw $2, 0x0($3)\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x5446FFF8\n" /* bnel $2, $6, .L00179DD0 -- raw so ee-as can't pad the short loop */
    "	addiu $4, $4, -0x1\n"
    ".L00179DF4:\n"
    "	bgezl $4, .L00179E18\n"
    "	addiu $23, $23, 0x1\n"
    ".L00179DFC:\n"
    "	lw $7, 0x4($5)\n"
    ".L00179E00:\n"
    "	daddu $5, $19, $0\n"
    "	lw $4, 0x8($16)\n"
    "	jal peer_forward_packet\n"
    "	daddu $6, $20, $0\n"
    ".L00179E10:\n"
    "	lw $7, 0x5C($16)\n"
    "	addiu $23, $23, 0x1\n"
    ".L00179E18:\n"
    "	slt $2, $23, $7\n"
    "	bnez $2, .L00179D60\n"
    "	addiu $21, $21, 0x14\n"
    ".L00179E24:\n"
    "	lw $3, 0x38($18)\n"
    "	andi $3, $3, 0x1\n"
    "	bnez $3, .L00179F50\n"
    "	daddu $2, $0, $0\n"
    "	addiu $19, $19, 0x8\n"
    "	lui $3, (0x60000000 >> 16)\n"
    "	lwl $2, 0x3($19)\n"
    "	lwr $2, 0x0($19)\n"
    "	swl $2, 0x3($sp)\n"
    "	addiu $20, $20, -0xC\n"
    "	swr $2, 0x0($sp)\n"
    "	addiu $19, $19, 0x4\n"
    "	lw $4, 0x0($sp)\n"
    "	and $2, $4, $3\n"
    "	beq $2, $3, .L00179E88\n"
    "	daddu $5, $4, $0\n"
    "	lw $2, 0x844($18)\n"
    "	bnel $2, $0, .L00179EA8\n"
    "	daddu $4, $2, $0\n"
    "	jal peer_allocate_image_ring\n"
    "	nop\n"
    "	bnez $2, .L00179EA0\n"
    "	sw $2, 0x844($18)\n"
    "	b .L00179F50\n"
    "	addiu $2, $0, -0x1\n"
    ".L00179E88:\n"
    "	lw $2, 0x844($18)\n"
    "	beql $2, $0, .L00179ED8\n"
    "	lw $2, 0x854($18)\n"
    "	b .L00179EA8\n"
    "	daddu $4, $2, $0\n"
    "	nop\n"
    ".L00179EA0:\n"
    "	lw $5, 0x0($sp)\n"
    "	daddu $4, $2, $0\n"
    ".L00179EA8:\n"
    "	daddu $6, $19, $0\n"
    "	jal peer_queue_image_fragment\n"
    "	daddu $7, $20, $0\n"
    "	jal peer_image_size\n"
    "	lw $4, 0x844($18)\n"
    "	beqz $2, .L00179F4C\n"
    "	daddu $4, $18, $0\n"
    "	jal peer_mark_media\n"
    "	lui $5, (0x40000000 >> 16)\n"
    "	b .L00179F50\n"
    "	daddu $2, $0, $0\n"
    "	nop\n"
    ".L00179ED8:\n"
    "	subu $2, $4, $2\n"
    "	bgez $2, .L00179EF4\n"
    "	sltiu $3, $20, 0x801\n"
    "	slti $2, $2, -0x10\n"
    "	beqz $2, .L00179F50\n"
    "	daddu $2, $0, $0\n"
    "	sltiu $3, $20, 0x801\n"
    ".L00179EF4:\n"
    "	beqz $3, .L00179F50\n"
    "	addiu $2, $0, -0x1\n"
    "	lw $4, 0x85C($18)\n"
    "	bnez $4, .L00179F28\n"
    "	daddu $5, $19, $0\n"
    "	addiu $16, $18, 0x85C\n"
    "	addiu $5, $0, 0x800\n"
    "	jal dme_heap_alloc\n"
    "	daddu $4, $16, $0\n"
    "	lw $4, 0x0($16)\n"
    "	beqz $4, .L00179F50\n"
    "	daddu $2, $0, $0\n"
    "	daddu $5, $19, $0\n"
    ".L00179F28:\n"
    "	jal func_0011D380\n"
    "	daddu $6, $20, $0\n"
    "	sw $20, 0x858($18)\n"
    "	daddu $4, $18, $0\n"
    "	jal peer_mark_media\n"
    "	lui $5, (0x40000000 >> 16)\n"
    "	lw $3, 0x0($sp)\n"
    "	addiu $3, $3, 0x1\n"
    "	sw $3, 0x854($18)\n"
    ".L00179F4C:\n"
    "	daddu $2, $0, $0\n"
    ".L00179F50:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00179F54:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $fp, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    ".set at\n"
    ".set reorder\n"
    ".end peer_receive_image\n"
);
#endif
/* localdecomp:end peer_receive_image */
/* localdecomp:start peer_receive_control */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 544 diffs:
 * the same instructions in the same order but other registers almost everywhere:
 * retail hoists the constant 2 of the first loop's state test into $fp, so the forwarding flag
 * lives in $t0 (kept across func_00177100 with sq/lq, frame 0xD0); here it gets a saved register.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (544 diffs) */
/* The payload after the 8-byte header, as the room messages read it. */
typedef union {
    u32 count;
    struct {
        u16 channel;
        u16 target;
        u16 value;
        u16 pad06;
        char name[0x40];
    } room;
    struct {
        u32 flags;
        s32 time;
    } word;
    struct {
        u32 first;
        u32 second;
        u32 address;
    } pending;
} RoomMessage_179F80;

/* The room description sent back for message 7. */
typedef struct {
    u16 size;
    u16 type;
    u16 id;
    u16 owner;
    char name[0x3C];
} PeerRoomInfoReply;

extern u32 peer_current_channel_id(const u32 *);
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_send_packet(PeerState *, u32, const void *, const void *, u32);
extern void peer_move_member(LobbyNode *, s32);
extern void peer_attach_member(PeerRoom *, LobbyNode *);
extern void *peer_find_channel(s32 *, s32);
extern void *peer_add_channel(void **, void *, u32);
extern s32 peer_grow_room(PeerRoom *room);
extern void peer_init_room_slot(PeerState *, LobbyRequest *, u32, u32);
extern u32 peer_random_slot_value(void);
extern void peer_clear_room_slot(u32 *);
extern void peer_clear_relay_routes(PeerRoom *);
extern void peer_forget_relay(ChannelOwner *, u32);
extern s32 peer_request_room_offers(PeerRoom *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 peer_offer_room_slots(PeerRoom *room, u32 target, s32 force);
extern void peer_probe_route(PeerState *ctx, u32 id);
extern void peer_detach_member(PeerRoom *, s32);
extern void peer_return_codec(u32, void *);
extern void peer_return_audio_queue(u32, void *);
extern void peer_remove_member(PeerState *, u32);
extern void peer_exclude_relay(ChannelOwner *list, s32 id, s32 key);

/* peer_receive_control: Process the size-byte room message from peer. Use header to route data
 * and negotiate channels, probes and membership. Return 0 or the reply status. */
s32 peer_receive_control(PeerRoom *room, ChannelHeader *header, LobbyNode *peer, u8 *data, s32 size) {
    u8 replyHeader[16];
    PeerRoomInfoReply info;
    u16 currentChannel;
    u16 channel;
    RoomMessage_179F80 *body;
    LobbyRequest *request;
    LobbyNode *node;
    PeerRoom *other;
    s32 forward;
    s32 result;
    s32 now;
    s32 slotIndex;
    u32 id;
    u32 mediaFlags;

    body = (RoomMessage_179F80 *)(data + 8);
    now = peer_clock();
    forward = 0;
    result = 0;
    if (room->id != 0 && room->enabled != 0) {
        switch (header->type) {
        case 3:
            /* A relayed timing request counts its hops. */
            body->count++;
            forward = 1;
            break;
        case 0:
        case 1:
        case 2:
        case 4:
        case 7:
            forward = 0;
            break;
        case 5:
        case 6:
        case 9:
        case 10:
        case 15:
        case 16:
            forward = 1;
            break;
        }
    }
    for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
        LobbyRequest *entry = &room->entries[slotIndex];

        if (entry->flags != 2) {
            continue;
        }
        if (entry->id == peer->payload.params.id) {
            entry->time = now;
            entry->status = 0;
            continue;
        }
        if (entry->id == header->id) {
            continue;
        }
        if (forward) {
            peer_forward_packet(room->transport, data, size, entry->entry);
        }
    }
    switch (header->type) {
    case 0:
        break;
    case 1:
        currentChannel = peer_current_channel_id((u32 *)room->transport);
        peer_build_header(room, replyHeader, 2, 2);
        peer_send_packet(room->transport, peer->payload.params.id, replyHeader, &currentChannel, 2);
    case 2:
        if (peer->payload.params.field10 != body->room.channel) {
            peer_move_member(peer, body->room.channel);
        }
        break;
    case 3:
        peer_build_header(room, replyHeader, 4, 8);
        peer_send_packet(room->transport, header->id, replyHeader, body, 8);
        break;
    case 4:
        peer->payload.params.reserved -= (s32)(peer->payload.params.reserved + body->word.time - now) >> 3;
        break;
    case 15:
        result = peer_offer_room_slots(room, header->id, 0);
        break;
    case 5:
        node = peer_find_member((void **)room->transport, header->id);
        if (node->payload.params.field10 != body->room.target) {
            peer_move_member(node, body->room.target);
        }
        if (room->id == 0) {
            peer_attach_member(room, node);
            if (body->room.target != 0) {
                other = peer_find_channel((s32 *)room->transport, body->room.target);
                if (other == 0) {
                    other = peer_add_channel((void **)room->transport, (void *)(u32)body->room.target, 3);
                    channel = body->room.target;
                    peer_build_header(other, replyHeader, 7, 2);
                    peer_send_packet(other->transport, header->id, replyHeader, &channel, 2);
                }
                peer_attach_member(other, node);
            }
        }
        for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
            if (room->entries[slotIndex].flags == 2 && room->entries[slotIndex].id == header->id) {
                break;
            }
        }
        if (slotIndex < room->count) {
            break;
        }
        for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
            request = &room->entries[slotIndex];
            if (request->flags == 0 || request->id == header->id) {
                break;
            }
        }
        if (slotIndex >= room->count) {
            if (room->enabled != 0) {
                break;
            }
            peer_grow_room(room);
            request = &room->entries[slotIndex];
        }
        if (body->room.value != 0) {
            peer_init_room_slot(room->transport, request, 1, header->id);
            peer_build_header(room, replyHeader, 8, 0);
            peer_send_packet(room->transport, header->id, replyHeader, 0, 0);
        } else {
            room->pendingTime = now;
            __builtin_memcpy(&room->pending, &body->pending, sizeof(room->pending));
        }
        break;
    /* Accept a link request. A full fixed room evicts a random member. */
    case 8:
        request = 0;
        for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
            request = &room->entries[slotIndex];
            if (request->flags != 2 || request->id == header->id) {
                break;
            }
        }
        if (slotIndex >= room->count && room->enabled == 0) {
            peer_grow_room(room);
            request = &room->entries[slotIndex];
        }
        if (slotIndex >= room->count) {
            request = &room->entries[(s32)peer_random_slot_value() % room->count];
            id = request->id;
            peer_build_header(room, replyHeader, 14, 0);
            peer_send_packet(room->transport, id, replyHeader, 0, 0);
            peer_clear_room_slot((u32 *)request);
            if (room->enabled != 0) {
                peer_clear_relay_routes(room);
                peer_forget_relay((ChannelOwner *)room, id);
            }
        }
        peer_init_room_slot(room->transport, request, 2, header->id);
        peer_build_header(room, replyHeader, 12, 0);
        peer_send_packet(room->transport, header->id, replyHeader, 0, 0);
        break;
    /* Confirm a pending link or tell an unknown member to disconnect. */
    case 12:
        for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
            request = &room->entries[slotIndex];
            if (request->id == header->id && (request->flags == 1 || request->flags == 2)) {
                break;
            }
        }
        if (slotIndex < room->count) {
            request->flags = 2;
            request->time = now;
            request->status = 0;
            break;
        }
        peer_build_header(room, replyHeader, 14, 0);
        peer_send_packet(room->transport, header->id, replyHeader, 0, 0);
        break;
    case 14:
        for (slotIndex = 0; slotIndex < room->count; slotIndex++) {
            if (room->entries[slotIndex].id == header->id) {
                peer_clear_room_slot((u32 *)&room->entries[slotIndex]);
                if (room->enabled != 0) {
                    peer_clear_relay_routes(room);
                    peer_request_room_offers(room);
                    peer_forget_relay((ChannelOwner *)room, header->id);
                }
                break;
            }
        }
        break;
    case 6:
        if (peer_find_channel((s32 *)room->transport, body->room.target) != 0) {
            break;
        }
        node = peer_find_member((void **)room->transport, header->id);
        other = peer_add_channel((void **)room->transport, (void *)(u32)body->room.target, body->room.value);
        func_00120D28(((ChannelOwner *)other)->name, body->room.name, 0x40);
        ((ChannelOwner *)other)->name[0x3F] = 0;
        peer_move_member(node, body->room.target);
        break;
    case 7:
        other = peer_find_channel((s32 *)room->transport, body->room.channel);
        if (other == 0) {
            break;
        }
        info.size = 0x44;
        info.type = ((ChannelOwner *)other)->type;
        info.id = info.owner = ((ChannelOwner *)other)->id;
        func_00120D28(info.name, ((ChannelOwner *)other)->name, 0x3C);
        info.name[0x3B] = 0;
        peer_build_header(other, replyHeader, 11, 0x44);
        peer_send_packet(other->transport, header->id, replyHeader, &info, 0x44);
        break;
    case 11:
        other = peer_find_channel((s32 *)room->transport, body->room.target);
        if (other == 0) {
            break;
        }
        func_00120D28(((ChannelOwner *)other)->name, body->room.name, 0x40);
        if (body->room.value != 0) {
            break;
        }
        if (other->enabled == 0) {
            break;
        }
        other->enabled = 0;
        peer_grow_room(other);
        break;
    case 9:
        if (body->room.channel == 0) {
            break;
        }
        node = peer_find_member((void **)room->transport, header->id);
        if (node == 0) {
            break;
        }
        if ((s32)node->payload.params.field10 > 0 && node->payload.params.field10 != body->room.channel) {
            other = peer_find_channel((s32 *)room->transport, node->payload.params.field10);
            if (other != 0) {
                peer_detach_member(other, node->payload.params.id);
            }
        }
        other = peer_find_channel((s32 *)room->transport, body->room.channel);
        if (other == 0) {
            break;
        }
        if (node->payload.params.field10 != other->id) {
            peer_move_member(node, other->id);
        }
        if (peer_current_channel_id((u32 *)other->transport) != other->id) {
            break;
        }
        if (other->enabled != 0) {
            result = peer_offer_room_slots(other, header->id, 1);
            break;
        }
        peer_probe_route(other->transport, header->id);
        break;
    case 10:
        if (body->room.channel == 0) {
            break;
        }
        node = peer_find_member((void **)room->transport, header->id);
        if (peer_find_channel((s32 *)room->transport, body->room.channel) == 0) {
            break;
        }
        if (node == 0) {
            break;
        }
        if (node->binding != 0) {
            peer_return_codec(peer_get_media_pool((u32 *)node->context), node->binding);
            node->binding = 0;
        }
        if (node->attachment != 0) {
            peer_return_audio_queue(peer_get_media_pool((u32 *)node->context), node->attachment);
            node->attachment = 0;
        }
        peer_move_member(node, 0);
        break;
    case 16:
        peer_remove_member(room->transport, header->id);
        break;
    /* Map image and audio suppression to bits 16 and 17. */
    case 17:
        mediaFlags = peer->payload.params.flags;
        if (body->word.flags & 1) {
            mediaFlags |= 0x10000;
        } else {
            mediaFlags &= ~0x10000;
        }
        if (body->word.flags & 2) {
            mediaFlags |= 0x20000;
        } else {
            mediaFlags &= ~0x20000;
        }
        peer->payload.params.flags = mediaFlags;
        break;
    case 18:
        if (body->room.channel == 0) {
            break;
        }
        other = peer_find_channel((s32 *)room->transport, body->room.channel);
        if (body->room.target == 0xFFFF) {
            peer_forget_relay((ChannelOwner *)other, header->id);
            break;
        }
        peer_exclude_relay((ChannelOwner *)other, header->id, body->room.target);
        break;
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_receive_control\n"
    ".ent peer_receive_control\n"
    "peer_receive_control:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0xD0\n"
    "	sd $18, 0x90($sp)\n"
    "	daddu $18, $4, $0\n"
    "	sd $19, 0x98($sp)\n"
    "	sd $20, 0xA0($sp)\n"
    "	daddu $20, $5, $0\n"
    "	sd $21, 0xA8($sp)\n"
    "	daddu $21, $6, $0\n"
    "	sd $22, 0xB0($sp)\n"
    "	daddu $22, $7, $0\n"
    "	sd $23, 0xB8($sp)\n"
    "	sw $8, 0x64($sp)\n"
    "	sd $16, 0x80($sp)\n"
    "	sd $17, 0x88($sp)\n"
    "	sd $fp, 0xC0($sp)\n"
    "	sd $31, 0xC8($sp)\n"
    "	jal peer_clock\n"
    "	addiu $19, $22, 0x8\n"
    "	daddu $23, $2, $0\n"
    "	lw $2, 0xC($18)\n"
    "	daddu $8, $0, $0\n"
    "	beqz $2, .L0017A034\n"
    "	sw $0, 0x68($sp)\n"
    "	lw $2, 0x58($18)\n"
    "	beql $2, $0, .L0017A038\n"
    "	lw $7, 0x5C($18)\n"
    "	lbu $3, 0x0($20)\n"
    "	sltiu $2, $3, 0x11\n"
    "	beql $2, $0, .L0017A038\n"
    "	lw $7, 0x5C($18)\n"
    "	sll $2, $3, 2\n"
    "	lui $3, %hi(jtbl_001BC6E0)\n"
    "	addu $3, $3, $2\n"
    "	lw $3, %lo(jtbl_001BC6E0)($3)\n"
    "	jr $3\n"
    "	nop\n"
    "	lw $2, 0x0($19)\n"
    "	addiu $8, $0, 0x1\n"
    "	addiu $2, $2, 0x1\n"
    "	b .L0017A034\n"
    "	sw $2, 0x0($19)\n"
    "	nop\n"
    "	b .L0017A034\n"
    "	daddu $8, $0, $0\n"
    "	addiu $8, $0, 0x1\n"
    ".L0017A034:\n"
    "	lw $7, 0x5C($18)\n"
    ".L0017A038:\n"
    "	blez $7, .L0017A0BC\n"
    "	daddu $16, $0, $0\n"
    "	addiu $fp, $0, 0x2\n"
    "	daddu $17, $0, $0\n"
    ".L0017A048:\n"
    "	lw $2, 0x60($18)\n"
    "	addu $4, $2, $17\n"
    "	lw $3, 0x8($4)\n"
    "	bnel $3, $fp, .L0017A0B0\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $3, 0x0($4)\n"
    "	lw $2, 0x34($21)\n"
    "	bnel $3, $2, .L0017A080\n"
    "	lhu $2, 0x4($20)\n"
    "	sw $0, 0x10($4)\n"
    "	sw $23, 0xC($4)\n"
    "	b .L0017A0AC\n"
    "	lw $7, 0x5C($18)\n"
    "	nop\n"
    ".L0017A080:\n"
    "	beql $3, $2, .L0017A0B0\n"
    "	addiu $16, $16, 0x1\n"
    "	beqz $8, .L0017A0AC\n"
    "	daddu $5, $22, $0\n"
    "	lw $7, 0x4($4)\n"
    "	lw $4, 0x8($18)\n"
    "	lw $6, 0x64($sp)\n"
    "	jal peer_forward_packet\n"
    ".word 0x7FA80070 /* sq        $8, 0x70($sp) */\n"
    "	lw $7, 0x5C($18)\n"
    ".word 0x7BA80070 /* lq         $8, 0x70($sp) */\n"
    ".L0017A0AC:\n"
    "	addiu $16, $16, 0x1\n"
    ".L0017A0B0:\n"
    "	slt $2, $16, $7\n"
    "	bnez $2, .L0017A048\n"
    "	addiu $17, $17, 0x14\n"
    ".L0017A0BC:\n"
    "	lbu $3, 0x0($20)\n"
    "	sltiu $2, $3, 0x13\n"
    "	beqz $2, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	sll $2, $3, 2\n"
    "	lui $3, %hi(jtbl_001BC730)\n"
    "	addu $3, $3, $2\n"
    "	lw $3, %lo(jtbl_001BC730)($3)\n"
    "	jr $3\n"
    "	nop\n"
    "	nop\n"
    "	jal peer_current_channel_id\n"
    "	lw $4, 0x8($18)\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $0, 0x2\n"
    "	addiu $7, $0, 0x2\n"
    "	jal peer_build_header\n"
    "	sh $2, 0x60($sp)\n"
    "	lw $4, 0x8($18)\n"
    "	lw $5, 0x34($21)\n"
    "	daddu $6, $sp, $0\n"
    "	addiu $7, $sp, 0x60\n"
    "	jal peer_send_packet\n"
    "	addiu $8, $0, 0x2\n"
    "	lhu $5, 0x0($19)\n"
    "	lw $2, 0x30($21)\n"
    "	beql $2, $5, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	jal peer_move_member\n"
    "	daddu $4, $21, $0\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $0, 0x4\n"
    "	jal peer_build_header\n"
    "	addiu $7, $0, 0x8\n"
    "	lw $4, 0x8($18)\n"
    "	lhu $5, 0x4($20)\n"
    "	daddu $7, $19, $0\n"
    "	daddu $6, $sp, $0\n"
    "	jal peer_send_packet\n"
    "	addiu $8, $0, 0x8\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	nop\n"
    "	lw $3, 0x3C($21)\n"
    "	lw $2, 0x4($19)\n"
    "	addu $2, $3, $2\n"
    "	subu $2, $2, $23\n"
    "	sra $2, $2, 3\n"
    "	subu $3, $3, $2\n"
    "	b .L0017A9B0\n"
    "	sw $3, 0x3C($21)\n"
    "	lhu $5, 0x4($20)\n"
    "	daddu $4, $18, $0\n"
    "	b .L0017A834\n"
    "	daddu $6, $0, $0\n"
    "	lhu $5, 0x4($20)\n"
    "	jal peer_find_member\n"
    "	lw $4, 0x8($18)\n"
    "	lhu $5, 0x2($19)\n"
    "	daddu $17, $2, $0\n"
    "	lw $2, 0x30($17)\n"
    "	beql $2, $5, .L0017A1D4\n"
    "	lw $2, 0xC($18)\n"
    "	jal peer_move_member\n"
    "	daddu $4, $17, $0\n"
    "	lw $2, 0xC($18)\n"
    ".L0017A1D4:\n"
    "	bnel $2, $0, .L0017A264\n"
    "	lw $7, 0x5C($18)\n"
    "	daddu $4, $18, $0\n"
    "	jal peer_attach_member\n"
    "	daddu $5, $17, $0\n"
    "	lhu $2, 0x2($19)\n"
    "	beql $2, $0, .L0017A264\n"
    "	lw $7, 0x5C($18)\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_find_channel\n"
    "	daddu $5, $2, $0\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L0017A258\n"
    "	daddu $4, $16, $0\n"
    "	lw $4, 0x8($18)\n"
    "	addiu $6, $0, 0x3\n"
    "	jal peer_add_channel\n"
    "	lhu $5, 0x2($19)\n"
    "	addiu $6, $0, 0x7\n"
    "	daddu $16, $2, $0\n"
    "	lhu $2, 0x2($19)\n"
    "	daddu $4, $16, $0\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $7, $0, 0x2\n"
    "	jal peer_build_header\n"
    "	sh $2, 0x62($sp)\n"
    "	lw $4, 0x8($16)\n"
    "	lhu $5, 0x4($20)\n"
    "	daddu $6, $sp, $0\n"
    "	addiu $7, $sp, 0x62\n"
    "	jal peer_send_packet\n"
    "	addiu $8, $0, 0x2\n"
    "	daddu $4, $16, $0\n"
    ".L0017A258:\n"
    "	jal peer_attach_member\n"
    "	daddu $5, $17, $0\n"
    "	lw $7, 0x5C($18)\n"
    ".L0017A264:\n"
    "	daddu $16, $0, $0\n"
    "	blez $7, .L0017A2DC\n"
    "	daddu $8, $7, $0\n"
    "	lw $6, 0x60($18)\n"
    "	addiu $3, $0, 0x2\n"
    "	lw $2, 0x8($6)\n"
    "	bnel $2, $3, .L0017A298\n"
    "	addiu $16, $16, 0x1\n"
    "	lhu $3, 0x4($20)\n"
    "	lw $2, 0x0($6)\n"
    "	beq $2, $3, .L0017A2D4\n"
    "	slt $2, $16, $8\n"
    "	addiu $16, $16, 0x1\n"
    ".L0017A298:\n"
    "	slt $2, $16, $8\n"
    "	beqz $2, .L0017A2DC\n"
    "	sll $2, $16, 2\n"
    "	addiu $4, $0, 0x2\n"
    "	addu $2, $2, $16\n"
    "	sll $2, $2, 2\n"
    "	addu $5, $6, $2\n"
    "	lw $3, 0x8($5)\n"
    "	.word 0x5464FFF7\n" /* bnel $3, $4, .L0017A298 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x1\n"
    "	lw $3, 0x0($5)\n"
    "	lhu $2, 0x4($20)\n"
    "	.word 0x5462FFF3\n" /* bnel $3, $2, .L0017A298 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x1\n"
    "	slt $2, $16, $8\n"
    ".L0017A2D4:\n"
    "	bnez $2, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    ".L0017A2DC:\n"
    "	blez $8, .L0017A350\n"
    "	daddu $16, $0, $0\n"
    "	lw $6, 0x60($18)\n"
    "	lw $2, 0x8($6)\n"
    "	beqz $2, .L0017A344\n"
    "	daddu $5, $6, $0\n"
    "	lhu $3, 0x4($20)\n"
    "	lw $2, 0x0($6)\n"
    "	beq $2, $3, .L0017A348\n"
    "	slt $2, $16, $8\n"
    "	daddu $7, $3, $0\n"
    "	daddu $3, $6, $0\n"
    "	daddu $4, $8, $0\n"
    "	addiu $16, $16, 0x1\n"
    "	nop\n"
    ".L0017A318:\n"
    "	slt $2, $16, $4\n"
    "	beqz $2, .L0017A350\n"
    "	addiu $3, $3, 0x14\n"
    "	daddu $5, $3, $0\n"
    "	lw $2, 0x8($5)\n"
    "	beqz $2, .L0017A348\n"
    "	slt $2, $16, $8\n"
    "	lw $2, 0x0($5)\n"
    "	nop\n"
    "	.word 0x5447FFF6\n" /* bnel $2, $7, .L0017A318 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x1\n"
    ".L0017A344:\n"
    "	slt $2, $16, $8\n"
    ".L0017A348:\n"
    "	bnel $2, $0, .L0017A37C\n"
    "	lhu $2, 0x4($19)\n"
    ".L0017A350:\n"
    "	lw $2, 0x58($18)\n"
    "	bnez $2, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	jal peer_grow_room\n"
    "	daddu $4, $18, $0\n"
    "	sll $3, $16, 2\n"
    "	addu $3, $3, $16\n"
    "	lw $2, 0x60($18)\n"
    "	sll $3, $3, 2\n"
    "	addu $5, $2, $3\n"
    "	lhu $2, 0x4($19)\n"
    ".L0017A37C:\n"
    "	beql $2, $0, .L0017A3A8\n"
    "	sw $23, 0x74($18)\n"
    "	lhu $7, 0x4($20)\n"
    "	addiu $6, $0, 0x1\n"
    "	jal peer_init_room_slot\n"
    "	lw $4, 0x8($18)\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $sp, $0\n"
    "	b .L0017A5BC\n"
    "	addiu $6, $0, 0x8\n"
    "	nop\n"
    ".L0017A3A8:\n"
    "	ldl $2, 0x7($19)\n"
    "	ldr $2, 0x0($19)\n"
    "	lw $3, 0x8($19)\n"
    "	sdl $2, 0x7F($18)\n"
    "	sdr $2, 0x78($18)\n"
    "	sw $3, 0x80($18)\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	daddu $17, $0, $0\n"
    "	blez $7, .L0017A448\n"
    "	daddu $16, $0, $0\n"
    "	lw $6, 0x60($18)\n"
    "	addiu $3, $0, 0x2\n"
    "	lw $2, 0x8($6)\n"
    "	bne $2, $3, .L0017A43C\n"
    "	daddu $17, $6, $0\n"
    "	lhu $3, 0x4($20)\n"
    "	lw $2, 0x0($6)\n"
    "	beq $2, $3, .L0017A440\n"
    "	slt $2, $16, $7\n"
    "	daddu $5, $3, $0\n"
    "	daddu $3, $6, $0\n"
    "	daddu $4, $7, $0\n"
    "	addiu $6, $0, 0x2\n"
    "	addiu $16, $16, 0x1\n"
    "	nop\n"
    ".L0017A410:\n"
    "	slt $2, $16, $4\n"
    "	beqz $2, .L0017A448\n"
    "	addiu $3, $3, 0x14\n"
    "	daddu $17, $3, $0\n"
    "	lw $2, 0x8($17)\n"
    "	bne $2, $6, .L0017A440\n"
    "	slt $2, $16, $7\n"
    "	lw $2, 0x0($17)\n"
    "	nop\n"
    "	.word 0x5445FFF6\n" /* bnel $2, $5, .L0017A410 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x1\n"
    ".L0017A43C:\n"
    "	slt $2, $16, $7\n"
    ".L0017A440:\n"
    "	bnel $2, $0, .L0017A50C\n"
    "	lhu $7, 0x4($20)\n"
    ".L0017A448:\n"
    "	lw $2, 0x58($18)\n"
    "	bnez $2, .L0017A478\n"
    "	slt $2, $16, $7\n"
    "	jal peer_grow_room\n"
    "	daddu $4, $18, $0\n"
    "	sll $3, $16, 2\n"
    "	addu $3, $3, $16\n"
    "	lw $2, 0x60($18)\n"
    "	sll $3, $3, 2\n"
    "	lw $7, 0x5C($18)\n"
    "	addu $17, $2, $3\n"
    "	slt $2, $16, $7\n"
    ".L0017A478:\n"
    "	bnel $2, $0, .L0017A50C\n"
    "	lhu $7, 0x4($20)\n"
    "	jal peer_random_slot_value\n"
    "	nop\n"
    "	lw $3, 0x5C($18)\n"
    "	daddu $5, $sp, $0\n"
    "	daddu $4, $18, $0\n"
    "	div $0, $2, $3\n"
    "	beql $3, $0, .L0017A4A0\n"
    "	break 0, 7\n"
    ".L0017A4A0:\n"
    "	lw $9, 0x60($18)\n"
    "	addiu $6, $0, 0xE\n"
    "	daddu $7, $0, $0\n"
    "	mfhi $8\n"
    "	sll $2, $8, 2\n"
    "	addu $2, $2, $8\n"
    "	sll $2, $2, 2\n"
    "	addu $17, $9, $2\n"
    "	jal peer_build_header\n"
    "	lw $16, 0x0($17)\n"
    "	lw $4, 0x8($18)\n"
    "	daddu $6, $sp, $0\n"
    "	daddu $5, $16, $0\n"
    "	daddu $7, $0, $0\n"
    "	jal peer_send_packet\n"
    "	daddu $8, $0, $0\n"
    "	jal peer_clear_room_slot\n"
    "	daddu $4, $17, $0\n"
    "	lw $2, 0x58($18)\n"
    "	beql $2, $0, .L0017A50C\n"
    "	lhu $7, 0x4($20)\n"
    "	jal peer_clear_relay_routes\n"
    "	daddu $4, $18, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal peer_forget_relay\n"
    "	daddu $5, $16, $0\n"
    "	lhu $7, 0x4($20)\n"
    ".L0017A50C:\n"
    "	daddu $5, $17, $0\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_init_room_slot\n"
    "	addiu $6, $0, 0x2\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $sp, $0\n"
    "	b .L0017A5BC\n"
    "	addiu $6, $0, 0xC\n"
    "	nop\n"
    "	blez $7, .L0017A5B0\n"
    "	daddu $16, $0, $0\n"
    "	lw $4, 0x60($18)\n"
    "	lhu $5, 0x4($20)\n"
    "	lw $2, 0x0($4)\n"
    "	beq $2, $5, .L0017A578\n"
    "	daddu $6, $4, $0\n"
    "	addiu $16, $16, 0x1\n"
    ".L0017A550:\n"
    "	slt $2, $16, $7\n"
    "	beqz $2, .L0017A5B4\n"
    "	daddu $4, $18, $0\n"
    "	sll $2, $16, 2\n"
    "	addu $2, $2, $16\n"
    "	sll $2, $2, 2\n"
    "	addu $4, $6, $2\n"
    "	lw $3, 0x0($4)\n"
    "	.word 0x5465FFF7\n" /* bnel $3, $5, .L0017A550 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x1\n"
    ".L0017A578:\n"
    "	lw $2, 0x8($4)\n"
    "	addiu $2, $2, -0x1\n"
    "	sltiu $2, $2, 0x2\n"
    "	.word 0x5040FFF2\n" /* beql $2, $0, .L0017A550 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $16, 0x1\n"
    "	slt $2, $16, $7\n"
    "	beql $2, $0, .L0017A5B4\n"
    "	daddu $4, $18, $0\n"
    "	addiu $2, $0, 0x2\n"
    "	sw $23, 0xC($4)\n"
    "	sw $2, 0x8($4)\n"
    "	b .L0017A9B0\n"
    "	sw $0, 0x10($4)\n"
    "	nop\n"
    ".L0017A5B0:\n"
    "	daddu $4, $18, $0\n"
    ".L0017A5B4:\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $0, 0xE\n"
    ".L0017A5BC:\n"
    "	jal peer_build_header\n"
    "	daddu $7, $0, $0\n"
    "	lw $4, 0x8($18)\n"
    "	lhu $5, 0x4($20)\n"
    "	daddu $6, $sp, $0\n"
    "	daddu $7, $0, $0\n"
    "	jal peer_send_packet\n"
    "	daddu $8, $0, $0\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	nop\n"
    "	daddu $16, $0, $0\n"
    "	b .L0017A5FC\n"
    "	daddu $5, $0, $0\n"
    "	nop\n"
    ".L0017A5F8:\n"
    "	addiu $16, $16, 0x1\n"
    ".L0017A5FC:\n"
    "	slt $2, $16, $7\n"
    "	beqz $2, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $2, 0x60($18)\n"
    "	lhu $4, 0x4($20)\n"
    "	addu $2, $2, $5\n"
    "	lw $3, 0x0($2)\n"
    "	.word 0x1464FFF7\n" /* bne $3, $4, .L0017A5F8 -- raw so ee-as can't pad the short loop */
    "	addiu $5, $5, 0x14\n"
    "	jal peer_clear_room_slot\n"
    "	daddu $4, $2, $0\n"
    "	lw $2, 0x58($18)\n"
    "	beql $2, $0, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	jal peer_clear_relay_routes\n"
    "	daddu $4, $18, $0\n"
    "	jal peer_request_room_offers\n"
    "	daddu $4, $18, $0\n"
    "	b .L0017A994\n"
    "	daddu $4, $18, $0\n"
    "	nop\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_find_channel\n"
    "	lhu $5, 0x2($19)\n"
    "	bnel $2, $0, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lhu $5, 0x4($20)\n"
    "	jal peer_find_member\n"
    "	lw $4, 0x8($18)\n"
    "	lw $4, 0x8($18)\n"
    "	lhu $5, 0x2($19)\n"
    "	daddu $17, $2, $0\n"
    "	jal peer_add_channel\n"
    "	lhu $6, 0x4($19)\n"
    "	addiu $5, $19, 0x8\n"
    "	daddu $16, $2, $0\n"
    "	addiu $6, $0, 0x40\n"
    "	jal func_00120D28\n"
    "	addiu $4, $16, 0x10\n"
    "	sb $0, 0x4F($16)\n"
    "	daddu $4, $17, $0\n"
    "	jal peer_move_member\n"
    "	lhu $5, 0x2($19)\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_find_channel\n"
    "	lhu $5, 0x0($19)\n"
    "	daddu $17, $2, $0\n"
    "	beqz $17, .L0017A9B0\n"
    "	addiu $4, $sp, 0x18\n"
    "	lhu $7, 0x58($17)\n"
    "	lhu $3, 0xC($17)\n"
    "	addiu $5, $17, 0x10\n"
    "	addiu $6, $0, 0x3C\n"
    "	addiu $2, $0, 0x44\n"
    "	addiu $16, $sp, 0x10\n"
    "	sh $7, 0x16($sp)\n"
    "	sh $7, 0x14($sp)\n"
    "	sh $2, 0x10($sp)\n"
    "	jal func_00120D28\n"
    "	sh $3, 0x12($sp)\n"
    "	daddu $5, $sp, $0\n"
    "	daddu $4, $17, $0\n"
    "	addiu $6, $0, 0xB\n"
    "	addiu $7, $0, 0x44\n"
    "	jal peer_build_header\n"
    "	sb $0, 0x53($sp)\n"
    "	lw $4, 0x8($17)\n"
    "	daddu $6, $sp, $0\n"
    "	lhu $5, 0x4($20)\n"
    "	daddu $7, $16, $0\n"
    "	jal peer_send_packet\n"
    "	addiu $8, $0, 0x44\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	nop\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_find_channel\n"
    "	lhu $5, 0x2($19)\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0017A9B0\n"
    "	addiu $4, $16, 0x10\n"
    "	addiu $5, $19, 0x8\n"
    "	jal func_00120D28\n"
    "	addiu $6, $0, 0x40\n"
    "	lhu $3, 0x4($19)\n"
    "	bnez $3, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $2, 0x58($16)\n"
    "	beql $2, $0, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	sw $0, 0x58($16)\n"
    "	jal peer_grow_room\n"
    "	daddu $4, $16, $0\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lhu $2, 0x0($19)\n"
    "	beql $2, $0, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_find_member\n"
    "	lhu $5, 0x4($20)\n"
    "	daddu $17, $2, $0\n"
    "	beqz $17, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $5, 0x30($17)\n"
    "	blez $5, .L0017A7DC\n"
    "	lhu $2, 0x0($19)\n"
    "	beql $5, $2, .L0017A7E0\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_find_channel\n"
    "	lw $4, 0x8($18)\n"
    "	daddu $16, $2, $0\n"
    "	beql $16, $0, .L0017A7DC\n"
    "	lhu $2, 0x0($19)\n"
    "	lw $5, 0x34($17)\n"
    "	jal peer_detach_member\n"
    "	daddu $4, $16, $0\n"
    "	lhu $2, 0x0($19)\n"
    ".L0017A7DC:\n"
    "	lw $4, 0x8($18)\n"
    ".L0017A7E0:\n"
    "	jal peer_find_channel\n"
    "	daddu $5, $2, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $2, 0x30($17)\n"
    "	lw $5, 0xC($16)\n"
    "	beq $2, $5, .L0017A80C\n"
    "	nop\n"
    "	jal peer_move_member\n"
    "	daddu $4, $17, $0\n"
    ".L0017A80C:\n"
    "	jal peer_current_channel_id\n"
    "	lw $4, 0x8($16)\n"
    "	lw $3, 0xC($16)\n"
    "	bne $2, $3, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $2, 0x58($16)\n"
    "	beqz $2, .L0017A848\n"
    "	daddu $4, $16, $0\n"
    "	lhu $5, 0x4($20)\n"
    "	addiu $6, $0, 0x1\n"
    ".L0017A834:\n"
    "	jal peer_offer_room_slots\n"
    "	nop\n"
    "	b .L0017A9B0\n"
    "	sw $2, 0x68($sp)\n"
    "	nop\n"
    ".L0017A848:\n"
    "	lw $4, 0x8($16)\n"
    "	jal peer_probe_route\n"
    "	lhu $5, 0x4($20)\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	nop\n"
    "	lhu $2, 0x0($19)\n"
    "	beql $2, $0, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lhu $5, 0x4($20)\n"
    "	jal peer_find_member\n"
    "	lw $4, 0x8($18)\n"
    "	lw $4, 0x8($18)\n"
    "	lhu $5, 0x0($19)\n"
    "	jal peer_find_channel\n"
    "	daddu $16, $2, $0\n"
    "	beqz $2, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	beql $16, $0, .L0017A9B8\n"
    "	ld $16, 0x80($sp)\n"
    "	lw $2, 0x84C($16)\n"
    "	beql $2, $0, .L0017A8C0\n"
    "	lw $2, 0x848($16)\n"
    "	jal peer_get_media_pool\n"
    "	lw $4, 0x8($16)\n"
    "	lw $5, 0x84C($16)\n"
    "	jal peer_return_codec\n"
    "	daddu $4, $2, $0\n"
    "	sw $0, 0x84C($16)\n"
    "	lw $2, 0x848($16)\n"
    ".L0017A8C0:\n"
    "	beql $2, $0, .L0017A8E4\n"
    "	daddu $4, $16, $0\n"
    "	jal peer_get_media_pool\n"
    "	lw $4, 0x8($16)\n"
    "	lw $5, 0x848($16)\n"
    "	jal peer_return_audio_queue\n"
    "	daddu $4, $2, $0\n"
    "	sw $0, 0x848($16)\n"
    "	daddu $4, $16, $0\n"
    ".L0017A8E4:\n"
    "	jal peer_move_member\n"
    "	daddu $5, $0, $0\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	nop\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_remove_member\n"
    "	lhu $5, 0x4($20)\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	nop\n"
    "	lw $5, 0x0($19)\n"
    "	andi $2, $5, 0x1\n"
    "	beqz $2, .L0017A930\n"
    "	lw $3, 0x38($21)\n"
    "	lui $2, (0x10000 >> 16)\n"
    "	b .L0017A93C\n"
    "	or $3, $3, $2\n"
    "	nop\n"
    ".L0017A930:\n"
    "	lui $2, (0xFFFEFFFF >> 16)\n"
    "	ori $2, $2, (0xFFFEFFFF & 0xFFFF)\n"
    "	and $3, $3, $2\n"
    ".L0017A93C:\n"
    "	andi $2, $5, 0x2\n"
    "	beqz $2, .L0017A950\n"
    "	lui $2, (0x20000 >> 16)\n"
    "	b .L0017A95C\n"
    "	or $3, $3, $2\n"
    ".L0017A950:\n"
    "	lui $2, (0xFFFDFFFF >> 16)\n"
    "	ori $2, $2, (0xFFFDFFFF & 0xFFFF)\n"
    "	and $3, $3, $2\n"
    ".L0017A95C:\n"
    "	b .L0017A9B0\n"
    "	sw $3, 0x38($21)\n"
    "	nop\n"
    "	lhu $2, 0x0($19)\n"
    "	beql $2, $0, .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	lw $4, 0x8($18)\n"
    "	jal peer_find_channel\n"
    "	daddu $5, $2, $0\n"
    "	lhu $3, 0x2($19)\n"
    "	daddu $4, $2, $0\n"
    "	ori $2, $0, 0xFFFF\n"
    "	bnel $3, $2, .L0017A9A8\n"
    "	lhu $5, 0x4($20)\n"
    ".L0017A994:\n"
    "	jal peer_forget_relay\n"
    "	lhu $5, 0x4($20)\n"
    "	b .L0017A9B4\n"
    "	lw $2, 0x68($sp)\n"
    "	nop\n"
    ".L0017A9A8:\n"
    "	jal peer_exclude_relay\n"
    "	lhu $6, 0x2($19)\n"
    ".L0017A9B0:\n"
    "	lw $2, 0x68($sp)\n"
    ".L0017A9B4:\n"
    "	ld $16, 0x80($sp)\n"
    ".L0017A9B8:\n"
    "	ld $17, 0x88($sp)\n"
    "	ld $18, 0x90($sp)\n"
    "	ld $19, 0x98($sp)\n"
    "	ld $20, 0xA0($sp)\n"
    "	ld $21, 0xA8($sp)\n"
    "	ld $22, 0xB0($sp)\n"
    "	ld $23, 0xB8($sp)\n"
    "	ld $fp, 0xC0($sp)\n"
    "	ld $31, 0xC8($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0xD0\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end peer_receive_control\n"
);
#endif
/* localdecomp:end peer_receive_control */
