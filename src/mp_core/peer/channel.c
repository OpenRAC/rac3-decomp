#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 peer_leave_channel(PeerState *, s32);
extern LobbyNode *peer_lookup_member(LobbyNode *first, u32 id);
extern void peer_move_member(LobbyNode *obj, s32 id);
extern void peer_attach_member();
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_broadcast(void *, u32, u8 *, const void *, u32);
extern LobbyNode *peer_lookup_member(LobbyNode *, u32);
extern void *peer_image_channel(s32 *state);
extern PeerRoom *peer_audio_channel(PeerState *ctx);
/* --- end of declarations from other files --- */

extern void *peer_find_channel(s32 *, s32);
extern s32 peer_check_room_audio(u32 *);

/* localdecomp:start peer_audio_channel */
/* peer_audio_channel: Return the current channel of peer if active or ready to carry audio,
 * otherwise null. */
PeerRoom *peer_audio_channel(PeerState *peer) {
    PeerRoom *channel = 0;

    if (peer->current > 0) {
        channel = peer_find_channel((s32 *)peer, peer->current);
        if (channel && !peer->active) {
            if (peer_check_room_audio((u32 *)channel))
                channel = 0;
        }
    }
    return channel;
}
/* localdecomp:end peer_audio_channel */

extern void *peer_find_channel(s32 *, s32);

/* localdecomp:start peer_image_channel */
/* peer_image_channel: Return the current channel of state or null if none is selected. */
void * peer_image_channel(s32 *state) {
    void *channel = 0;

    if (state[38] > 0) {
        channel = peer_find_channel(state, state[38]);
    }
    return channel;
}
/* localdecomp:end peer_image_channel */

/* localdecomp:start peer_join_channel */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 1 diffs: the channel <= 0 test is blez here where retail has blezl (same
 * delay-slot move); merging 177868.c and 1778D0.c into the file, an early return and
 * __builtin_expect did not give the branch-likely. Retail's instructions, with symbol names. */
#if 0 /* C version (1 diffs) */
extern void *peer_find_channel(s32 *session, s32 index);

/* peer_join_channel: Announce membership of channel and attach the local record of peer on
 * success. Return -1 if absent or the send result. */
s32 peer_join_channel(PeerState *peer, s32 channel) {
    extern s32 peer_leave_channel(PeerState *session, s32 id);
    extern void peer_build_header(void *arg, u8 *out, s32 type, s32 size);
    extern s32 peer_broadcast(void *arg0, u32 self, u8 *header, const void *data, u32 size);
    extern LobbyNode *peer_lookup_member(LobbyNode *first, u32 id);
    extern void peer_move_member(LobbyNode *obj, s32 id);
    extern void peer_attach_member(void *channel, LobbyNode *node);
    extern void peer_activate_room_links(void *channel);
    u8 header[16];
    u16 id;
    s32 result = 0;
    void *link;
    LobbyNode *node;

    if (peer->current > 0 && peer->current != channel && (peer->flags & 4)) {
        peer_leave_channel(peer, peer->current);
    }
    if (channel > 0) {
    link = peer_find_channel((s32 *)peer, channel);
    if (link == 0) {
        return -1;
    }
    id = channel;
    peer_build_header(peer->channels, header, 9, sizeof(id));
    result = peer_broadcast(peer->channels, peer->localId, header, &id, sizeof(id));
    if (result == 0) {
        node = peer_lookup_member(peer->entries, peer->localId);
        peer->current = channel;
        peer_move_member(node, channel);
        peer_attach_member(link, node);
    }
    peer_activate_room_links(link);
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_join_channel\n"
    ".ent peer_join_channel\n"
    "peer_join_channel:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $18, 0x30($sp)\n"
    "	daddu $18, $5, $0\n"
    "	sd $20, 0x40($sp)\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $19, 0x38($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	lw $5, 0x98($17)\n"
    "	blez $5, .L00177958\n"
    "	daddu $20, $0, $0\n"
    "	beq $5, $18, .L00177958\n"
    "	nop\n"
    "	lw $2, 0x70($17)\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L00177958\n"
    "	nop\n"
    "	jal peer_leave_channel\n"
    "	nop\n"
    ".L00177958:\n"
    "	blezl $18, .L001779EC\n"
    "	daddu $2, $20, $0\n"
    "	daddu $4, $17, $0\n"
    "	jal peer_find_channel\n"
    "	daddu $5, $18, $0\n"
    "	daddu $19, $2, $0\n"
    "	beqz $19, .L001779EC\n"
    "	addiu $2, $0, -0x1\n"
    "	lw $4, 0x64($17)\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $0, 0x9\n"
    "	addiu $7, $0, 0x2\n"
    "	jal peer_build_header\n"
    "	sh $18, 0x10($sp)\n"
    "	lw $4, 0x64($17)\n"
    "	daddu $6, $sp, $0\n"
    "	lw $5, 0x78($17)\n"
    "	addiu $7, $sp, 0x10\n"
    "	jal peer_broadcast\n"
    "	addiu $8, $0, 0x2\n"
    "	daddu $20, $2, $0\n"
    "	bnez $20, .L001779E0\n"
    "	nop\n"
    "	lw $4, 0x6C($17)\n"
    "	jal peer_lookup_member\n"
    "	lw $5, 0x78($17)\n"
    "	sw $18, 0x98($17)\n"
    "	daddu $16, $2, $0\n"
    "	daddu $5, $18, $0\n"
    "	jal peer_move_member\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $19, $0\n"
    "	jal peer_attach_member\n"
    "	daddu $5, $16, $0\n"
    ".L001779E0:\n"
    "	jal peer_activate_room_links\n"
    "	daddu $4, $19, $0\n"
    "	daddu $2, $20, $0\n"
    ".L001779EC:\n"
    "	ld $16, 0x20($sp)\n"
    "	ld $17, 0x28($sp)\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end peer_join_channel\n"
);
#endif
/* localdecomp:end peer_join_channel */

extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_broadcast(void *, u32, u8 *, const void *, u32);
extern void *peer_find_channel(s32 *, s32);
extern void peer_detach_member(PeerRoom *, s32);
extern void peer_reset_requests(PeerRoom *);
extern void peer_move_member(LobbyNode *, s32);
extern void peer_clear_flags(u32 *, u32);
extern void *peer_previous_room_link(void *);
extern void peer_summarize_room(ChannelOwner *, ChannelSummary *);

/* localdecomp:start peer_leave_channel */
/* peer_leave_channel: Announce departure from the current channel id on session and clear local
 * membership. Return -1 for a mismatch or the send result. */
s32 peer_leave_channel(PeerState *session, s32 id) {
    u8 header[16];
    u16 payload;
    void *entry;
    s32 result;

    if (!id || id != session->current) {
        return -1;
    }

    payload = (u16)id;
    peer_build_header(session->channels, header, 10, 2);
    result = peer_broadcast(session->channels, session->localId, header, &payload, 2);
    entry = peer_find_channel((s32 *)session, session->current);
    if (entry) {
        peer_detach_member(entry, session->localId);
        peer_reset_requests(entry);
    }
    session->current = 0;
    peer_move_member(session->record, 0);
    peer_clear_flags((u32 *)session, 4);
    return result;
}
/* localdecomp:end peer_leave_channel */

/* localdecomp:start peer_visit_channels */
/* peer_visit_channels: Call callback with context and each channel summary in collection until it
 * returns zero. Return 0 or -1 without a callback. */
s32 peer_visit_channels(PeerState *collection, ChannelVisitor callback, PeerSlot *context) {
    ChannelOwner *entry = collection->channels;
    ChannelSummary info;
    s32 result = -1;

    if (callback) {
        while (entry != 0) {
            peer_summarize_room(entry, &info);
            if (!callback(collection, context, &info))
                break;
            entry = peer_previous_room_link(entry);
            entry = entry == collection->channels ? 0 : entry;
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end peer_visit_channels */

/* localdecomp:start peer_visit_members */
typedef s32 (*EntryVisitor_00177B70)(PeerState *, void *, PeerParamsBlock *);

extern u32 peer_media_flags(const u32 *session);

/* peer_visit_members: Call visit with context and each member of peer. Expose active audio in bit
 * 15. Return 0 or -1 without a visitor or channels. */
s32 peer_visit_members(PeerState *peer, EntryVisitor_00177B70 visit, void *context) {
    LobbyNode *first;
    LobbyNode *node;
    PeerParamsBlock params;

    if (visit == 0 || peer->channels == 0) {
        return -1;
    }
    first = peer->entries;
    for (node = first; node != 0; ) {
        params = node->payload.params;
        if (peer_media_flags((u32 *)node) & 0x4000) {
            params.flags |= 0x8000;
        } else {
            params.flags &= ~0x8000;
        }
        if (visit(peer, context, &params) == 0) {
            break;
        }
        node = node->next;
        if (node == first) {
            node = 0;
        }
    }
    return 0;
}
/* localdecomp:end peer_visit_members */

LINKER_REMNANT("asm/mp_core/remnants", func_00177C80);

/* localdecomp:start peer_set_local_id */
/* peer_set_local_id: Set clientId in session and its local participant record. Return 0. */
s32 peer_set_local_id(u32 *session, u32 clientId) {
    session[30] = clientId;
    ((u32 *)session[26])[13] = clientId;
    return 0;
}
/* localdecomp:end peer_set_local_id */

/* localdecomp:start peer_get_local_id */
/* peer_get_local_id: Copy the local ID of session to out. Return 0. */
s32 peer_get_local_id(const u32 *session, u32 *out) {
    *out = session[30];
    return 0;
}
/* localdecomp:end peer_get_local_id */

/* localdecomp:start peer_current_channel_id */
/* peer_current_channel_id: Return the current channel number of session. */
u32 peer_current_channel_id(const u32 *session) {
    return session[38];
}
/* localdecomp:end peer_current_channel_id */

/* localdecomp:start peer_channel_list */
/* peer_channel_list: Return the channel list head of session. */
u32 peer_channel_list(const u32 *session) {
    return session[25];
}
/* localdecomp:end peer_channel_list */
