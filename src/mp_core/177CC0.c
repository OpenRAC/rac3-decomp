#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00177F18(PeerState *, u32);
/* --- end of declarations from other files --- */

extern LobbyNode *func_001773A0(void **, u32);
typedef struct {
    u32 words[4];
} PeerMessageHeader;

typedef struct {
    u8 pad00[0x38];
    s32 value;
} PeerMessageValue;

extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00176F48(PeerState *, u32, const void *, const void *, u32);
extern LobbyNode *func_0017B668(LobbyNode *, u32);
extern void func_0017B450(LobbyNode *, s32);
extern LobbyNode *func_0017B318(PeerState *, const PeerParamsBlock *);
extern void func_0017AE08(PeerRoom *, LobbyNode *);
extern void *func_00177330(s32 *, s32);
extern void *func_001772F0(void **, void *, u32);
extern void func_0017AF38(PeerRoom *, s32);
extern u32 func_00175F58(const u32 *);
extern void func_0017C058(u32, void *);
extern void func_0017BDD8(u32, void *);
extern void func_0017B5F0(LobbyNode **, u32);

/* localdecomp:start func_00177CC0 */
s32 func_00177CC0(PeerState *ctx, u32 index, PeerRecord *out) {
    if (!func_001773A0((void **)ctx, index)) {
        return -1;
    }

    *out = ctx->record->payload.record;
    return 0;
}
/* localdecomp:end func_00177CC0 */

/* localdecomp:start func_00177D48 */
s32 func_00177D48(PeerState *session, u32 id, s32 value) {
    PeerMessageHeader header;
    s32 payload;
    PeerMessageValue *peer;

    if (id == 0xFFFF || id == session->localId) {
        return -1;
    }

    peer = (PeerMessageValue *)func_001773A0((void **)session, id);
    if (peer == 0) {
        return -1;
    }

    peer->value = value;
    payload = value;
    func_001794F0(session->channels, (u8 *)&header, 0x11, 4);
    func_00176F48(session, id, &header, &payload, 4);
    return 0;
}
/* localdecomp:end func_00177D48 */

/* localdecomp:start func_00177DF0 */
LobbyNode *func_00177DF0(PeerState *ctx, PeerParamsBlock *entry) {
    LobbyNode *node;
    PeerRoom *group;
    u8 message[16];
    u16 groupId;

    node = func_0017B668(ctx->entries, entry->id);
    if (node) {
        func_0017B450(node, (s32)entry->field10);
    } else {
        node = func_0017B318(ctx, entry);
        if (!ctx->entries)
            ctx->entries = node;
        node->next = ctx->entries;
        node->prev = ctx->entries->prev;
        node->next->prev = node;
        node->prev->next = node;
    }
    func_0017AE08(ctx->channels, node);
    if ((s32)entry->field10 > 0) {
        group = func_00177330((s32 *)ctx, (s32)entry->field10);
        if (!group) {
            group = func_001772F0((void **)ctx, (void *)entry->field10, 3);
            groupId = (u16)(s32)entry->field10;
            func_001794F0(group, message, 7, 2);
            func_00176F48(ctx, entry->id, message, &groupId, 2);
        }
        func_0017AE08(group, node);
    }
    return node;
}
/* localdecomp:end func_00177DF0 */

/* localdecomp:start func_00177F18 */
void func_00177F18(PeerState *ctx, u32 id) {
    LobbyNode *entry;
    void *group;

    entry = func_0017B668(ctx->entries, id);
    if (!entry) {
        return;
    }

    if ((s32)entry->payload.params.field10 > 0) {
        group = func_00177330((s32 *)ctx, (s32)entry->payload.params.field10);
        if (group) {
            func_0017AF38(group, entry->payload.params.id);
        }
    }

    if (ctx->channels) {
        func_0017AF38(ctx->channels, entry->payload.params.id);
    }

    if (entry->attachment) {
        func_0017C058(func_00175F58((u32 *)ctx), entry->attachment);
        entry->attachment = 0;
    }

    if (entry->binding) {
        func_0017BDD8(func_00175F58((u32 *)ctx), entry->binding);
        entry->binding = 0;
    }

    func_0017B5F0(&ctx->entries, entry->payload.params.id);
}
/* localdecomp:end func_00177F18 */
