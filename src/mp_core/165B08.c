#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165B08();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00165B08 */
/* The settings the transport is created from (func_00162B28 passes them). */
typedef struct {
    u32 port;
    void *slot;
    u32 count;
    u32 capacity;
    u32 queueSize;
    u32 collectionSize;
    u32 interval;
    u32 config;
    s32 useQueue;
    void (*callback)(DmeEndpointState *, s32, s32, s32, void *);
    void *context;
} DmeEndpointConfig_165B08;

/* DmeEndpointState as this function fills it. 0x7C keeps the caller's value as a pointer: its
   store need not wait for the loads of the u32 settings, as in retail. The other files read it
   as DmeEndpointState's slot (playerId, index). */
typedef struct {
    DmeItem *handle;
    DmeRemote *entries;
    DmeRequest *request;
    DmeWriteCursor collection;
    DmeWriteCursor queue;
    DmeTime timer;
    u8 *buffer;
    u8 *receiveBuffer;
    u32 count;
    u32 queueSize;
    u32 collectionSize;
    u32 capacity;
    u32 interval;
    u32 config;
    u32 id;
    u32 sequence;
    u8 pad6c[4];
    s32 active;
    u32 address;
    u32 port;
    void *slot;
    void (*callback)(DmeEndpointState *, s32, s32, s32, void *);
    void *context;
} DmeEndpoint_165B08;

extern s32 func_00152150(void *, unsigned long);
extern s32 func_00165910(void);
extern s32 func_00161E28(DmeWriteCursor *, u32);
extern s32 func_001698A8();
extern s32 func_001532C8(DmeTime *);
extern void func_00165CF8(void *);

/* Create a peer transport endpoint from CFG into *OUT: 0, or 1 (no OUT or no callback),
   9 (out of memory), 10 (a buffer could not be set up) or func_001698A8's error. */
s32 func_00165B08(DmeEndpoint_165B08 **out, DmeEndpointConfig_165B08 *cfg) {
    DmeEndpoint_165B08 *ctx = 0;
    s32 result;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    if (cfg->callback == 0) {
        return 1;
    }
    do {
        func_00152150(&ctx, sizeof(*ctx));
        if (ctx == 0) {
            result = 9;
            break;
        }
        ctx->count = cfg->count;
        ctx->queueSize = cfg->queueSize;
        ctx->collectionSize = cfg->collectionSize;
        ctx->callback = cfg->callback;
        ctx->slot = cfg->slot;
        ctx->context = cfg->context;
        ctx->capacity = cfg->capacity;
        ctx->interval = cfg->interval;
        ctx->config = cfg->config;
        ctx->port = cfg->port;
        if (ctx->count == 0) {
            ctx->count = 1;
        }
        if (ctx->queueSize == 0) {
            ctx->queueSize = 0x1000;
        }
        if (ctx->collectionSize == 0) {
            ctx->collectionSize = 0x1000;
        }
        if (ctx->capacity == 0) {
            ctx->capacity = 0x59E;
        }
        if (ctx->interval == 0) {
            ctx->interval = 30;
        }
        ctx->id = func_00165910();
        ctx->sequence = func_00165910();
        func_00152150(&ctx->entries, ctx->count * sizeof(DmeRemote));
        if (ctx->entries == 0) {
            result = 9;
            break;
        }
        if (func_00161E28(&ctx->collection, ctx->collectionSize)) {
            result = 10;
            break;
        }
        if (cfg->useQueue) {
            if (func_00161E28(&ctx->queue, ctx->queueSize)) {
                result = 10;
                break;
            }
        }
        result = func_001698A8(ctx);
        if (result) {
            break;
        }
        *out = ctx;
        func_001532C8(&ctx->timer);
        return 0;
    } while (0);
    func_00165CF8(ctx);
    return result;
}
/* localdecomp:end func_00165B08 */
