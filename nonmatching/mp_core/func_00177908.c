/* PAL mp_core near miss for src/mp_core/177908.c. With the file's flags (its SN placeholder
 * line) 44 differing words (tools/check.py); its code is ee-gcc 2.96's, and with
 * `@ee296 @newas -O2 -G0` 1 differing word: the `channel <= 0` test at 00177958 is
 * `blezl` in retail and `blez` here (the branch-likely class of 001773E0 and 00177580, the
 * other way round). The line is left unchanged as the function does not match. */
#include "structs/mp_dme_item.h"

extern s32 func_00177A10(PeerState *session, s32 id);
extern void *func_00177330(s32 *session, s32 index);
extern void func_001794F0(void *arg, u8 *out, s32 type, s32 size);
extern s32 func_00179128(void *arg0, u32 self, u8 *header, const void *data, u32 size);
extern LobbyNode *func_0017B668(LobbyNode *first, u32 id);
extern void func_0017B450(LobbyNode *obj, s32 id);
extern void func_0017AE08(void *channel, LobbyNode *node);
extern void func_0017AFF8(void *channel);

s32 func_00177908(PeerState *ctx, s32 channel) {
    u8 header[16];
    u16 id;
    s32 result = 0;
    void *link;
    LobbyNode *node;

    if (ctx->current > 0 && ctx->current != channel && (ctx->flags & 4)) {
        func_00177A10(ctx, ctx->current);
    }
    if (channel > 0) {
    link = func_00177330((s32 *)ctx, channel);
    if (link == 0) {
        return -1;
    }
    id = channel;
    func_001794F0(ctx->channels, header, 9, sizeof(id));
    result = func_00179128(ctx->channels, ctx->localId, header, &id, sizeof(id));
    if (result == 0) {
        node = func_0017B668(ctx->entries, ctx->localId);
        ctx->current = channel;
        func_0017B450(node, channel);
        func_0017AE08(link, node);
    }
    func_0017AFF8(link);
    }
    return result;
}
