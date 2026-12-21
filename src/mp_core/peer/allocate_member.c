#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 peer_media_flags(const u32 *session);
extern void peer_mark_media(u32 *session, u32 mask);
extern void peer_unmark_media(u32 *session, u32 mask);
extern void peer_move_member(LobbyNode *obj, s32 id);
extern s32 peer_remember_sender();
extern void peer_move_member(LobbyNode *, s32);
extern LobbyNode *peer_create_member(PeerState *, const PeerParamsBlock *);
/* --- end of declarations from other files --- */

extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start peer_allocate_member */
/* peer_allocate_member: Allocate a self-linked member for context and return it or null. */
LobbyNode *peer_allocate_member(PeerState *context) {
    LobbyNode *link = 0;

    dme_heap_calloc(&link, sizeof(*link));
    if (link) {
        link->next = link->prev = link;
        link->context = context;
        link->field18 = 0;
    }
    return link;
}
/* localdecomp:end peer_allocate_member */

extern LobbyNode *peer_allocate_member(PeerState *);
extern PeerResourceApi *dme_image_api;
extern void peer_free_image_ring(void *);
extern u32 peer_get_media_pool(const u32 *);
extern void peer_return_audio_queue(u32, void *);
extern void peer_return_codec(u32, void *);
extern s32 dme_heap_free(void *);
extern void *peer_find_channel(s32 *, s32);
extern void peer_detach_member(PeerRoom *, s32);
extern void peer_attach_member(PeerRoom *, LobbyNode *);

/* localdecomp:start peer_create_member */
/* peer_create_member: Initialize a member of context from src with both routes eligible. Return
 * its record or null. */
LobbyNode *peer_create_member(PeerState *context, const PeerParamsBlock *src) {
    LobbyNode *entry = peer_allocate_member(context);
    if (entry != 0) {
        entry->payload.params = *src;
        entry->mode = 0;
    }
    return entry;
}
/* localdecomp:end peer_create_member */

/* localdecomp:start peer_free_member */
/* peer_free_member: Release image data, audio queue and codec before freeing member. */
void peer_free_member(LobbyNode *member) {
    if (member == 0) {
        return;
    }

    if (member->resource != 0) {
        dme_image_api->release(member->resource);
        member->resource = 0;
    }
    if (member->component != 0) {
        peer_free_image_ring(member->component);
        member->component = 0;
    }
    if (member->attachment != 0) {
        peer_return_audio_queue(peer_get_media_pool((u32 *)member->context), member->attachment);
        member->attachment = 0;
    }
    if (member->binding != 0) {
        peer_return_codec(peer_get_media_pool((u32 *)member->context), member->binding);
        member->binding = 0;
    }
    dme_heap_free(&member);
}
/* localdecomp:end peer_free_member */

/* localdecomp:start peer_move_member */
/* peer_move_member: Move member to channel id, detaching the old link first. Zero means no
 * channel. */
void peer_move_member(LobbyNode *member, s32 id) {
    s32 oldId = member->payload.params.field10;
    PeerRoom *entry;

    if (oldId != id) {
        if (oldId > 0) {
            entry = peer_find_channel((s32 *)member->context, oldId);
            peer_detach_member(entry, member->payload.params.id);
        }
        member->payload.params.field10 = id;
        if (id > 0) {
            entry = peer_find_channel((s32 *)member->context, id);
            peer_attach_member(entry, member);
        }
    }
}
/* localdecomp:end peer_move_member */

/* localdecomp:start peer_media_flags */
/* peer_media_flags: Return queued media flags from member. */
u32 peer_media_flags(const u32 *member) {
    return member[532];
}
/* localdecomp:end peer_media_flags */

/* localdecomp:start peer_mark_media */
/* peer_mark_media: Set the media flags selected by mask on member. */
void peer_mark_media(u32 *member, u32 mask) {
    member[532] |= mask;
}
/* localdecomp:end peer_mark_media */

/* localdecomp:start peer_unmark_media */
/* peer_unmark_media: Clear the media flags selected by mask on member. */
void peer_unmark_media(u32 *member, u32 mask) {
    member[532] &= ~mask;
}
/* localdecomp:end peer_unmark_media */

typedef struct {
    u16 typeAndChannel;
    u16 length;
    u16 sender;
    u16 sequence;
} ReceiveStamp;
typedef struct {
    u8 pad00[0x40];
    ReceiveStamp entries[256];
} ReceiveHistory;

/* localdecomp:start peer_remember_sender */
/* peer_remember_sender: Check the 256-slot history for the sequence in stamp. Return the previous
 * sender or store sender and return 0xFFFF on first receipt. */
s32 peer_remember_sender(ReceiveHistory *history, const ReceiveStamp *stamp, s32 sender) {
    ReceiveStamp *entry = &history->entries[stamp->sequence & 255];

    if (entry->sequence == stamp->sequence) {
        return entry->sender;
    }
    *entry = *stamp;
    entry->sender = sender;
    return 0xFFFF;
}
/* localdecomp:end peer_remember_sender */
TEXT_FILL(1);
