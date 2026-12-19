/* PAL mp_core near miss for src/mp_core/175FB8.c. The file's committed flags are the
 * SN line `-O2 -G8 -fopt-stack -mno-check-zero-division`: 206 differing words (tools/check.py). With
 * `@ee296 @newas -O2 -G0` (the compiler the assembly shows) the same C gives 75: retail
 * loads the high half of D_001A1B88 before the optional buffer allocations and puts
 * `move $a0, $sp` after them, and its open/retry loop has a different branch layout
 * (a `nop` after the first retry branch); everything after the loop matches. The flags
 * line was not changed, since the function does not match either way. */
#include "common.h"

typedef void (*PeerHookA)(void *);
typedef void (*PeerHookB)(void *, void *);
typedef void (*PeerHookC)(void *, s32);
typedef void (*PeerHookD)(void *, void *, s32);

typedef struct PeerNode {
    struct PeerNode *next;
    struct PeerNode *prev;
} PeerNode;

typedef struct {
    u8 pad00[0xC];
    s32 channels;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
    s32 field20;
    s32 field24;
    u8 pad28[0x20];
    PeerHookA field48;
    PeerHookB field4C;
    PeerHookC hasBuffers;
    PeerHookD hasExtraBuffers;
    u8 pad58[4];
    void *streams;
    u8 pad60[4];
    void *room;
    PeerNode *first;
    PeerNode *last;
    u32 initialized : 1;
    u32 flags : 31;
    s32 field74;
    s32 localId;
    u32 address;
    u32 port;
    u8 pad84[8];
    void *handle;
    u8 pad90[0xC];
    s32 width;
    s32 height;
    void *buffers[6];
} PeerContext;

typedef struct {
    u16 port;
    u8 pad02[2];
    s32 field04;
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 field14;
    s32 field18;
    s32 width;
    s32 height;
    s32 field24;
    s32 channels;
    s32 field2C;
    PeerHookA field30;
    PeerHookB field34;
    PeerHookC hasBuffers;
    PeerHookD hasExtraBuffers;
} PeerParams;

typedef struct {
    s32 port;
    s32 attempt;
    s32 field08;
    s32 field0C;
    s32 field10;
    s32 field14;
    u8 pad18[4];
    s32 field1C;
    u8 pad20[4];
    void (*callback)(void *, void *, s32, s32, void *);
    PeerContext *context;
} PeerSocketConfig;

typedef struct {
    u8 pad00[4];
    u32 address;
    u8 pad08[4];
    u32 port;
    u8 pad10[4];
    s32 id;
    s32 field18;
    u8 pad1c[4];
} PeerNodeInfo;

typedef struct {
    u8 pad00[4];
    s32 (*open)(void **handle, PeerSocketConfig *config);
    u8 pad08[0x20];
    void (*getAddress)(void *, u32 *, u32 *);
} PeerSocketApi;

typedef struct {
    u8 pad00[8];
    void *(*allocate)(s32 width, s32 height);
} PeerBufferApi;

extern PeerSocketApi *D_001A1B78;
extern PeerBufferApi *D_001A1B88;
extern void *func_001772F0(void **session, void *record, u32 index);
extern void *func_0017B840(s32 first, s32 second);
extern void *func_0011D534(void *, s32, u32);
extern PeerNode *func_0017B318(PeerContext *, PeerNodeInfo *);
extern void func_0017AE08(void *, PeerNode *);
extern void func_00178120(void *arg0, void *arg1, s32 event, s32 status, void *socket);

s32 func_00175FB8(PeerContext *ctx, PeerParams *params) {
    PeerSocketConfig config;
    PeerNodeInfo info;
    PeerNode *node;
    s32 result;
    void **handle;

    if (ctx->initialized) {
        return 1;
    }
    func_001772F0((void **)ctx, 0, 3);
    ctx->channels = params->channels;
    ctx->field48 = params->field30;
    ctx->field74 = params->field24;
    ctx->field10 = params->field08;
    ctx->field4C = params->field34;
    ctx->field14 = params->field14;
    ctx->hasBuffers = params->hasBuffers;
    ctx->hasExtraBuffers = params->hasExtraBuffers;
    ctx->field20 = params->field04;
    ctx->field24 = params->field10;
    ctx->field18 = params->field0C;
    ctx->field1C = params->field18;
    if (ctx->channels <= 0) {
        ctx->channels = 1;
    }
    ctx->streams = func_0017B840((s32)ctx, ctx->channels);
    ctx->width = params->width;
    ctx->height = params->height;
    if (ctx->hasBuffers) {
        ctx->buffers[0] = D_001A1B88->allocate(ctx->width, ctx->height);
        ctx->buffers[1] = D_001A1B88->allocate(ctx->width / 2, ctx->height / 2);
        ctx->buffers[2] = D_001A1B88->allocate(ctx->width / 2, ctx->height / 2);
    }
    if (ctx->hasExtraBuffers) {
        ctx->buffers[3] = D_001A1B88->allocate(ctx->width, ctx->height);
        ctx->buffers[4] = D_001A1B88->allocate(ctx->width / 2, ctx->height / 2);
        ctx->buffers[5] = D_001A1B88->allocate(ctx->width / 2, ctx->height / 2);
    }
    func_0011D534(&config, 0, sizeof(config));
    config.port = params->port;
    config.attempt = 1;
    config.field0C = 0x500;
    config.field08 = 0x100;
    config.callback = func_00178120;
    config.field1C = params->field2C;
    config.field10 = 0x1000;
    config.context = ctx;
    config.field14 = 0x1000;
    handle = &ctx->handle;
retry:
    result = D_001A1B78->open(handle, &config);
    if (result != 0) {
        if (result == 0x11) {
            if (config.attempt == 1) {
                config.attempt = 2;
                goto retry;
            }
            if (config.attempt == 2) {
                config.attempt = 3;
                goto retry;
            }
            if (config.attempt == 3) {
                config.attempt = 4;
                goto retry;
            }
        } else {
            return -1;
        }
    }
    D_001A1B78->getAddress(ctx->handle, &ctx->address, &ctx->port);
    func_0011D534(&info, 0, sizeof(info));
    info.id = ctx->localId;
    info.address = ctx->address;
    info.port = ctx->port;
    info.field18 = 0;
    node = func_0017B318(ctx, &info);
    ctx->first = node;
    ctx->last = node;
    ctx->first->prev = ctx->first;
    ctx->last->next = ctx->last;
    func_0017AE08(ctx->room, ctx->first);
    ctx->initialized = 1;
    return 0;
}
