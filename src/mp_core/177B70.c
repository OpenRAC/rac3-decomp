#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00177B70 */
typedef s32 (*EntryVisitor_00177B70)(PeerState *, void *, PeerParamsBlock *);

extern u32 func_0017B4D8(const u32 *session);

s32 func_00177B70(PeerState *ctx, EntryVisitor_00177B70 visit, void *context) {
    LobbyNode *first;
    LobbyNode *node;
    PeerParamsBlock params;

    if (visit == 0 || ctx->channels == 0) {
        return -1;
    }
    first = ctx->entries;
    for (node = first; node != 0; ) {
        params = node->payload.params;
        if (func_0017B4D8((u32 *)node) & 0x4000) {
            params.flags |= 0x8000;
        } else {
            params.flags &= ~0x8000;
        }
        if (visit(ctx, context, &params) == 0) {
            break;
        }
        node = node->next;
        if (node == first) {
            node = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_00177B70 */
