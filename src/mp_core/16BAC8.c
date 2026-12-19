#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016BAC8(u32, s32);
/* --- end of declarations from other files --- */

extern void *func_0016C668(u32);
extern s32 func_0016BBB8(TransportConnection *, s32);
extern s32 func_0016C5D8(u32);
extern AddressOps *D_001A1B6C;
extern s32 func_0016BD10(TransportConnection *);
extern s32 func_0016BE08(TransportConnection *, TransportPeer *);
extern s32 func_0016E3A8(TransportPeer *);
extern s32 func_0016CC58(TransportConnection *, TransportPeer *);
extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_0016E578(s32);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0016EA30(u32);
extern s32 func_0016C6C8(void *);
extern s32 func_0016C710(TransportConnection *);

/* localdecomp:start func_0016BAC8 */
s32 func_0016BAC8(u32 handle, s32 flag) {
    TransportConnection *entry;
    s32 result;
    s32 state;
    EntryCallback callback;

    entry = func_0016C668(handle);
    if (!entry) {
        return 2;
    }

    result = func_0016BBB8(entry, flag);
    if (result && flag) {
        state = entry->state;
        if (state == 2 || state == 4 || state == 3 || state == 5 ||
            state == 6 || state == 7 || state == 9 || state == 10) {
            callback = entry->callback;
            if (callback != 0) {
                s32 savedId = entry->id;
                callback(entry->context, 0, 0, 0, 1);
                if (!func_0016C5D8(savedId)) {
                    return 11;
                }
            }
            entry->state = 11;
        }
    }
    return result;
}
/* localdecomp:end func_0016BAC8 */

/* localdecomp:start func_0016BBB8 */
s32 func_0016BBB8(TransportConnection *ctx, s32 check) {
    s32 result;
    u32 i;
    TransportPeer *peer;
    u32 elapsed;

    if (ctx->state == 2) {
        result = func_0016BD10(ctx);
        if (result || ctx->state == 2) {
            return result;
        }
    }

    for (i = 0; i < 2U; ++i) {
        peer = ctx->peers[i];
        if (peer && peer->active) {
            result = func_0016BE08(ctx, peer);
            if (result) {
                return result;
            }
        }
    }

    D_001A1B6C->update();

    for (i = 0; i < 2U; ++i) {
        peer = ctx->peers[i];
        if (peer && peer->active) {
            result = func_0016E3A8(peer);
            if (result) {
                return result;
            }
            if (check) {
                result = func_0016CC58(ctx, peer);
                if (result) {
                    return result;
                }
            }
        }
    }

    if (ctx->state == 8) {
        if (ctx->session->running) {
            elapsed = 0;
            func_001532E0(&ctx->session->timer, &elapsed);
            if (elapsed > 30000U) {
                return 25;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_0016BBB8 */

/* localdecomp:start func_0016BD10 */
s32 func_0016BD10(TransportConnection *ctx) {
    s32 ready = 0;
    s32 result;
    u32 i;
    TransportPeer *entry;

    result = func_0016E578(D_001A1B6C->poll(ctx->session->handle, &ready));
    if (result != 0) {
        return result;
    }
    if (ready != 0) {
        for (i = 0; i < 2; i++) {
            entry = ctx->peers[i];
            if (entry != 0) {
                func_001532B0(&entry->first);
                func_001532B0(&entry->second);
                func_001532B0(&entry->third);
            }
        }
        if (func_0016EA30(ctx->id)) {
            result = func_0016C6C8(ctx->session);
            if (result != 0) {
                return result;
            }
            ctx->state = 3;
        } else {
            result = func_0016C710(ctx);
            if (result != 0) {
                return result;
            }
            ctx->state = 4;
        }
    }
    return 0;
}
/* localdecomp:end func_0016BD10 */
