#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_001750C8(void *);
extern s32 func_00175AC0(s32, s32);
extern s32 func_0017C270(PeerState *, s32);
extern s32 func_0017C288(PeerState *, s32);
extern s32 func_001755A0(void *, PeerSlot *, const ChannelSummary *);
extern s32 func_0017C310(PeerState *, ChannelVisitor, PeerSlot *);
extern DmeClient *func_0014F8E8(DmeConnection *, s32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_001755F0(void *, PeerSlot *, const void *);
extern s32 func_0017C328(PeerState *, ClientVisitor, PeerSlot *);

/* localdecomp:start func_001746E8 */
s32 func_001746E8(DmeConnection *handle, u32 index) {
    PeerSlot *state;
    s32 result;

    state = func_001750C8(handle);
    if (!state) {
        return 0x17;
    }
    if (index >= state->count) {
        return 0x17;
    }

    state->selectedIndex = index;
    result = func_00175AC0(func_0017C270(state->handle, state->keys[index]), 0x2A);
    if (result != 0) {
        return result;
    }

    state->selected = 1;
    return result;
}
/* localdecomp:end func_001746E8 */

/* localdecomp:start func_00174768 */
s32 func_00174768(DmeConnection *id, u32 index) {
    PeerSlot *table;
    s32 result;

    table = func_001750C8(id);
    if (table == 0) {
        return 0x17;
    }
    if (index >= table->count) {
        return 0x17;
    }
    result = func_00175AC0(func_0017C288(table->handle, table->keys[index]), 0x2A);
    if (result == 0)
        table->selected = 0;
    return result;
}
/* localdecomp:end func_00174768 */

/* localdecomp:start func_001747D8 */
s32 func_001747D8(DmeConnection *id, u32 index, PeerSelection *out) {
    PeerSlot *ctx;
    s32 request;
    s32 result;

    if (!out) {
        return 23;
    }
    ctx = func_001750C8(id);
    if (!ctx || index >= ctx->count) {
        return 23;
    }

    ctx->selection.connection = id;
    ctx->selection.index = index;
    ctx->pending = 1;
    request = func_0017C310(ctx->handle, func_001755A0, ctx);
    if (ctx->pending) {
        return 41;
    }

    ctx->pending = 0;
    result = func_00175AC0(request, 42);
    if (result) {
        return result;
    }
    *out = ctx->selection;
    return result;
}
/* localdecomp:end func_001747D8 */

/* localdecomp:start func_001748A8 */
s32 func_001748A8(DmeConnection *id, u32 index, PeerLookup *out) {
    PeerSlot *ctx;

    if (out == 0) {
        return 0x17;
    }
    out->connection = id;
    out->index = index;
    out->value = 0;
    out->status = 0;
    if (index >= 0x100) {
        return 0x17;
    }
    ctx = func_001750C8(id);
    if (ctx == 0) {
        return 0x17;
    }
    if (func_0014F8E8(id, index)) {
        ctx->pending = 1;
        func_0011D380(&ctx->lookup, out, sizeof(PeerLookup));
        if (func_0017C328(ctx->handle, func_001755F0, ctx) == 0 && ctx->pending == 0) {
            func_0011D380(out, &ctx->lookup, sizeof(PeerLookup));
        }
        ctx->pending = 0;
    }
    return 0;
}
/* localdecomp:end func_001748A8 */
