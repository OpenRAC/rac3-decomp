#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void peer_attach_member();
extern s32 peer_room_member_count(u8 *record);
extern void peer_detach_member(PeerRoom *, s32);
extern void peer_attach_member(PeerRoom *, LobbyNode *);
extern void peer_exclude_relay(ChannelOwner *list, s32 id, s32 key);
/* --- end of declarations from other files --- */

/* localdecomp:start peer_attach_member */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: the free-entry test (request->flags == 0) branches to the loop's
 * count test with the slt stolen from it into its delay slot, where retail branches onto the slt
 * and fills the slot with the count copy (move $a0, $v1); for, while, split tests and goto forms
 * all give the same bytes. Retail's instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
extern s32 peer_get_local_id(const u32 *session, u32 *out);
extern u32 peer_current_channel_id(const u32 *session);
extern s32 peer_grow_room(PeerRoom *room);
extern void peer_init_room_slot(PeerState *session, LobbyRequest *request, u32 flags, u32 id);

/* peer_attach_member: Link node to room. In the current growable room also activate a slot for
 * each remote member. */
void peer_attach_member(PeerRoom *room, LobbyNode *node) {
    extern void peer_append_member(ChannelChain *list, LobbyNode *item);
    u32 localId = 0xFFFF;
    s32 slotIndex;
    u32 id;
    LobbyRequest *request;

    if (room == 0) {
        return;
    }
    peer_get_local_id((u32 *)room->transport, &localId);
    peer_append_member(&room->chain, node);
    if (room->id <= 0) {
        return;
    }
    if (node->payload.params.id == localId) {
        return;
    }
    if (room->id != peer_current_channel_id((u32 *)room->transport)) {
        return;
    }
    if (room->enabled != 0) {
        return;
    }
    slotIndex = 0;
    id = node->payload.params.id;
    request = room->entries;
    while (slotIndex < room->count) {
        if (request->id == id || request->flags == 0) {
            break;
        }
        slotIndex++;
        request++;
    }
    if (slotIndex >= room->count) {
        peer_grow_room(room);
        request = &room->entries[slotIndex];
    }
    peer_init_room_slot(room->transport, request, 2, id);
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_attach_member\n"
    ".ent peer_attach_member\n"
    "peer_attach_member:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	ori $2, $0, 0xFFFF\n"
    "	sd $16, 0x10($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $31, 0x28($sp)\n"
    "	beqz $16, .L0017AF1C\n"
    "	sw $2, 0x0($sp)\n"
    "	lw $4, 0x8($16)\n"
    "	jal peer_get_local_id\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $4, $16, 0x50\n"
    "	jal peer_append_member\n"
    "	daddu $5, $18, $0\n"
    "	lw $2, 0xC($16)\n"
    "	blezl $2, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x34($18)\n"
    "	lw $2, 0x0($sp)\n"
    "	beql $3, $2, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	jal peer_current_channel_id\n"
    "	lw $4, 0x8($16)\n"
    "	lw $3, 0xC($16)\n"
    "	bnel $3, $2, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $2, 0x58($16)\n"
    "	bnel $2, $0, .L0017AF20\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x5C($16)\n"
    "	daddu $17, $0, $0\n"
    "	lw $18, 0x34($18)\n"
    "	blez $3, .L0017AEF0\n"
    "	lw $5, 0x60($16)\n"
    "	lw $2, 0x0($5)\n"
    "	beq $2, $18, .L0017AEE8\n"
    "	slt $2, $17, $3\n"
    "	lw $2, 0x8($5)\n"
    "	beqz $2, .L0017AEE4\n"
    "	daddu $4, $3, $0\n"
    "	addiu $17, $17, 0x1\n"
    "	nop\n"
    ".L0017AEB8:\n"
    "	slt $2, $17, $4\n"
    "	beqz $2, .L0017AEF0\n"
    "	addiu $5, $5, 0x14\n"
    "	lw $2, 0x0($5)\n"
    "	beq $2, $18, .L0017AEE8\n"
    "	slt $2, $17, $3\n"
    "	lw $2, 0x8($5)\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x5440FFF6\n" /* bnel $2, $0, .L0017AEB8 -- raw so ee-as can't pad the short loop */
    "	addiu $17, $17, 0x1\n"
    ".L0017AEE4:\n"
    "	slt $2, $17, $3\n"
    ".L0017AEE8:\n"
    "	bnel $2, $0, .L0017AF10\n"
    "	lw $4, 0x8($16)\n"
    ".L0017AEF0:\n"
    "	jal peer_grow_room\n"
    "	daddu $4, $16, $0\n"
    "	sll $3, $17, 2\n"
    "	addu $3, $3, $17\n"
    "	lw $2, 0x60($16)\n"
    "	sll $3, $3, 2\n"
    "	addu $5, $2, $3\n"
    "	lw $4, 0x8($16)\n"
    ".L0017AF10:\n"
    "	daddu $7, $18, $0\n"
    "	jal peer_init_room_slot\n"
    "	addiu $6, $0, 0x2\n"
    ".L0017AF1C:\n"
    "	ld $16, 0x10($sp)\n"
    ".L0017AF20:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $31, 0x28($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x30\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end peer_attach_member\n"
);
#endif
/* localdecomp:end peer_attach_member */

extern u32 peer_current_channel_id(const u32 *);
extern LobbyRequest *peer_find_room_slot(PeerRoom *, s32);
extern void peer_clear_room_slot(u32 *);
extern void peer_clear_relay_routes(PeerRoom *);
extern s32 peer_request_room_offers(PeerRoom *);
extern void peer_forget_relay(ChannelOwner *, u32);
extern void peer_remove_link(ChannelChain *, s32);

/* localdecomp:start peer_detach_member */
/* peer_detach_member: Remove memberId from room. When a fixed slot opens, refresh offers and
 * remove duplicate routes. */
void peer_detach_member(PeerRoom *room, s32 memberId) {
    void *entry;

    if (room == 0) {
        return;
    }

    if (peer_current_channel_id((u32 *)room->transport) == room->id) {
        entry = peer_find_room_slot(room, memberId);
        if (entry != 0) {
            peer_clear_room_slot(entry);
            if (room->enabled != 0) {
                peer_clear_relay_routes(room);
                peer_request_room_offers(room);
                peer_forget_relay((ChannelOwner *)room, memberId);
            }
        }
    }
    peer_remove_link(&room->chain, memberId);
}
/* localdecomp:end peer_detach_member */

extern s32 peer_chain_count(void *);

/* localdecomp:start peer_room_member_count */
/* peer_room_member_count: Return the number of members linked to room. */
s32 peer_room_member_count(u8 *room) {
    return peer_chain_count(room + 0x50);
}
/* localdecomp:end peer_room_member_count */

/* localdecomp:start peer_activate_room_links */
extern s32 peer_get_local_id(const u32 *session, u32 *out);
extern s32 peer_grow_room(PeerRoom *room);
extern void peer_init_room_slot(PeerState *session, LobbyRequest *request, u32 flags, u32 id);

/* peer_activate_room_links: Populate the active slots of a growable room from its remote members. */
void peer_activate_room_links(PeerRoom *room) {
    u32 localId = 0xFFFF;
    s32 slotIndex = 0;
    PeerState *transport;
    ChannelLink *link;
    ChannelLink *first;
    LobbyRequest *request;
    u32 id;

    if (room == 0 || room->enabled != 0) {
        return;
    }
    transport = room->transport;
    peer_get_local_id((u32 *)transport, &localId);
    link = room->chain.head;
    request = room->entries;
    first = link;
    while (link != 0) {
        id = link->info->payload.params.id;
        if (id != localId) {
            if (slotIndex >= room->count) {
                peer_grow_room(room);
                request = &room->entries[slotIndex];
            }
            slotIndex++;
            peer_init_room_slot(transport, request, 2, id);
            request++;
        }
        link = link->next;
        if (link == first) {
            link = 0;
        }
    }
}
/* localdecomp:end peer_activate_room_links */

/* localdecomp:start peer_forget_relay */
/* peer_forget_relay: Remove id from all four relay exclusions of each member in owner. */
void peer_forget_relay(ChannelOwner *owner, u32 id) {
    ChannelLink *link = owner->chain.head;
    ChannelLink *first = link;

    while (link) {
        u32 routeIndex;

        for (routeIndex = 0; routeIndex < 4; routeIndex++) {
            if (link->slots[routeIndex] == id) {
                link->slots[routeIndex] = 0xFFFF;
            }
        }
        link = link->next;
        if (link == first) {
            link = 0;
        }
    }
}
/* localdecomp:end peer_forget_relay */

typedef struct {
    u16 id;
    s16 sourceId;
} RelayNotice;

extern u32 peer_channel_list(const u32 *);
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_send_packet(PeerState *, u32, const void *, const void *, u32);

/* localdecomp:start peer_exclude_relay */
/* peer_exclude_relay: Record id once in the four relay exclusions for source in room. This
 * prevents repeated forwarding. */
void peer_exclude_relay(ChannelOwner *room, s32 id, s32 source) {
    ChannelLink *entry = room->chain.head;
    ChannelLink *head = entry;
    s32 routeIndex;
    s32 firstFree;

    while (entry) {
        if (entry->info->payload.params.id == source)
            break;
        entry = entry->next;
        if (entry == head)
            entry = 0;
    }
    if (!entry) {
        return;
    }

    firstFree = -1;
    for (routeIndex = 0; routeIndex < 4; routeIndex++) {
        if (entry->slots[routeIndex] == id)
            entry->slots[routeIndex] = 0xFFFF;
        if (entry->slots[routeIndex] == 0xFFFF && firstFree < 0) {
            entry->slots[routeIndex] = id;
            firstFree = routeIndex;
        }
    }
}
/* localdecomp:end peer_exclude_relay */

/* localdecomp:start peer_clear_relay_routes */
/* peer_clear_relay_routes: Ask active members of session to forget this sender as a relay.
 * Message 18 uses -1 for all sources. */
void peer_clear_relay_routes(PeerRoom *session) {
    u8 header[16];
    RelayNotice payload;
    s32 slotIndex;
    LobbyNode *peer;

    if (!session) {
        return;
    }
    if (!session->enabled) {
        return;
    }
    payload.id = session->id;
    payload.sourceId = -1;
    peer_build_header((void *)peer_channel_list((u32 *)session->transport), header, 18, sizeof(RelayNotice));
    for (slotIndex = 0; slotIndex < session->count; slotIndex++) {
        peer = session->entries[slotIndex].entry;
        if (!peer)
            continue;
        if (session->entries[slotIndex].flags != 2)
            continue;
        peer_send_packet(session->transport, peer->payload.params.id, header, &payload, sizeof(RelayNotice));
    }
}
/* localdecomp:end peer_clear_relay_routes */
TEXT_FILL(1);
