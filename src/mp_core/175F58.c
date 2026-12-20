#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_0017B4D8(const u32 *session);
extern s32 func_001773E0(void *ctx, void *packet, s32 size, void *buffer, s32 length);
extern u32 func_00175F58(const u32 *);
extern void func_0017B4E0(u32 *session, u32 mask);
extern void func_0017B4F0(u32 *session, u32 mask);
extern void func_00176300(PeerState *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00175F58 */
u32 func_00175F58(const u32 *state) {
    return state[23];
}
/* localdecomp:end func_00175F58 */

/* localdecomp:start func_00175F60 */
void func_00175F60(u32 *state) {
    state[1] = 0;
}
/* localdecomp:end func_00175F60 */

/* localdecomp:start func_00175F68 */
void func_00175F68(u32 *state) {
    state[2] = 0;
}
/* localdecomp:end func_00175F68 */

/* localdecomp:start func_00175F70 */
u32 func_00175F70(u32 *state) {
    return state[1]++;
}
/* localdecomp:end func_00175F70 */

/* localdecomp:start func_00175F88 */
u32 func_00175F88(u32 *state) {
    return state[2]++;
}
/* localdecomp:end func_00175F88 */

/* localdecomp:start func_00175FA0 */
u32 func_00175FA0(u32 *state) {
    return state[0]++;
}
/* localdecomp:end func_00175FA0 */

/* localdecomp:start func_00175FB8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 75 diffs: the second buffer test fills its delay slot with config's address
 * from the memset after it (retail: the lui of D_001A1B88 from inside the block), which shifts the
 * rest by two words; the memset's and the open loop's setup are scheduled in a different order,
 * and retail has a dead nop after the first retry branch. The stores, buffer allocations and
 * everything after the loop match. Retail's instructions, with symbol names. */
#if 0 /* C version (75 diffs) */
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
    u32 ready : 1;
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
} PeerParams_175FB8;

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
extern void *func_0011D534(void *, s32, u32);

s32 func_00175FB8(PeerContext *ctx, PeerParams_175FB8 *params) {
    extern void *func_0017B840(s32 first, s32 second);
    extern PeerNode *func_0017B318(PeerContext *, PeerNodeInfo *);
    extern void func_0017AE08(void *, PeerNode *);
    extern void func_00178120(void *arg0, void *arg1, s32 event, s32 status, void *socket);
    PeerSocketConfig config;
    PeerNodeInfo info;
    PeerNode *node;
    s32 result;
    void **handle;

    if (ctx->ready) {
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
    ctx->ready = 1;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_00175FB8\n"
    ".ent func_00175FB8\n"
    "func_00175FB8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x80\n"
    "	addiu $2, $0, 0x1\n"
    "	sd $17, 0x58($sp)\n"
    "	sd $19, 0x68($sp)\n"
    "	daddu $19, $4, $0\n"
    "	sd $16, 0x50($sp)\n"
    "	sd $18, 0x60($sp)\n"
    "	sd $31, 0x70($sp)\n"
    "	lw $3, 0x70($19)\n"
    "	andi $3, $3, 0x1\n"
    "	bnez $3, .L001762E4\n"
    "	daddu $17, $5, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_001772F0\n"
    "	addiu $6, $0, 0x3\n"
    "	lw $7, 0x28($17)\n"
    "	lw $3, 0x30($17)\n"
    "	sw $7, 0xC($19)\n"
    "	sw $3, 0x48($19)\n"
    "	lw $2, 0x24($17)\n"
    "	lw $4, 0x34($17)\n"
    "	sw $2, 0x74($19)\n"
    "	lw $5, 0x38($17)\n"
    "	lw $2, 0x8($17)\n"
    "	lw $6, 0x3C($17)\n"
    "	sw $2, 0x10($19)\n"
    "	sw $4, 0x4C($19)\n"
    "	lw $2, 0x14($17)\n"
    "	sw $5, 0x50($19)\n"
    "	sw $2, 0x14($19)\n"
    "	sw $6, 0x54($19)\n"
    "	lw $2, 0x4($17)\n"
    "	sw $2, 0x20($19)\n"
    "	lw $3, 0x10($17)\n"
    "	sw $3, 0x24($19)\n"
    "	lw $2, 0xC($17)\n"
    "	sw $2, 0x18($19)\n"
    "	lw $3, 0x18($17)\n"
    "	bgtz $7, .L00176060\n"
    "	sw $3, 0x1C($19)\n"
    "	addiu $2, $0, 0x1\n"
    "	sw $2, 0xC($19)\n"
    ".L00176060:\n"
    "	lw $5, 0xC($19)\n"
    "	jal func_0017B840\n"
    "	daddu $4, $19, $0\n"
    "	lw $4, 0x1C($17)\n"
    "	lw $3, 0x50($19)\n"
    "	sw $4, 0x9C($19)\n"
    "	sw $2, 0x5C($19)\n"
    "	lw $5, 0x20($17)\n"
    "	beqz $3, .L00176104\n"
    "	sw $5, 0xA0($19)\n"
    "	lui $16, %hi(D_1A1B88)\n"
    "	addiu $16, $16, %lo(D_1A1B88)\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	nop\n"
    "	lw $6, 0x0($16)\n"
    "	lw $4, 0x9C($19)\n"
    "	lw $5, 0xA0($19)\n"
    "	srl $3, $4, 31\n"
    "	sw $2, 0xA4($19)\n"
    "	srl $2, $5, 31\n"
    "	addu $4, $4, $3\n"
    "	addu $5, $5, $2\n"
    "	lw $2, 0x8($6)\n"
    "	sra $4, $4, 1\n"
    "	jalr $2\n"
    "	sra $5, $5, 1\n"
    "	lw $6, 0x0($16)\n"
    "	lw $4, 0x9C($19)\n"
    "	lw $5, 0xA0($19)\n"
    "	srl $3, $4, 31\n"
    "	sw $2, 0xA8($19)\n"
    "	srl $2, $5, 31\n"
    "	addu $4, $4, $3\n"
    "	addu $5, $5, $2\n"
    "	lw $2, 0x8($6)\n"
    "	sra $4, $4, 1\n"
    "	jalr $2\n"
    "	sra $5, $5, 1\n"
    "	sw $2, 0xAC($19)\n"
    ".L00176104:\n"
    "	lw $2, 0x54($19)\n"
    "	beqz $2, .L0017618C\n"
    "	lui $16, %hi(D_1A1B88)\n"
    "	lw $4, 0x9C($19)\n"
    "	addiu $16, $16, %lo(D_1A1B88)\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	lw $5, 0xA0($19)\n"
    "	lw $6, 0x0($16)\n"
    "	lw $4, 0x9C($19)\n"
    "	lw $5, 0xA0($19)\n"
    "	srl $3, $4, 31\n"
    "	sw $2, 0xB0($19)\n"
    "	srl $2, $5, 31\n"
    "	addu $4, $4, $3\n"
    "	addu $5, $5, $2\n"
    "	lw $2, 0x8($6)\n"
    "	sra $4, $4, 1\n"
    "	jalr $2\n"
    "	sra $5, $5, 1\n"
    "	lw $6, 0x0($16)\n"
    "	lw $4, 0x9C($19)\n"
    "	lw $5, 0xA0($19)\n"
    "	srl $3, $4, 31\n"
    "	sw $2, 0xB4($19)\n"
    "	srl $2, $5, 31\n"
    "	addu $4, $4, $3\n"
    "	addu $5, $5, $2\n"
    "	lw $2, 0x8($6)\n"
    "	sra $4, $4, 1\n"
    "	jalr $2\n"
    "	sra $5, $5, 1\n"
    "	sw $2, 0xB8($19)\n"
    ".L0017618C:\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x2C\n"
    "	lhu $6, 0x0($17)\n"
    "	lw $8, 0x2C($17)\n"
    "	lui $2, %hi(func_00178120)\n"
    "	addiu $7, $0, 0x1000\n"
    "	addiu $2, $2, %lo(func_00178120)\n"
    "	addiu $3, $0, 0x1\n"
    "	addiu $4, $0, 0x500\n"
    "	addiu $5, $0, 0x100\n"
    "	sw $6, 0x0($sp)\n"
    "	sw $3, 0x4($sp)\n"
    "	sw $4, 0xC($sp)\n"
    "	sw $5, 0x8($sp)\n"
    "	sw $2, 0x24($sp)\n"
    "	sw $8, 0x1C($sp)\n"
    "	sw $7, 0x10($sp)\n"
    "	sw $19, 0x28($sp)\n"
    "	sw $7, 0x14($sp)\n"
    "	lui $17, %hi(D_1A1B78)\n"
    "	addiu $16, $19, 0x8C\n"
    ".L001761E8:\n"
    "	lw $3, %lo(D_1A1B78)($17)\n"
    "	daddu $4, $16, $0\n"
    "	lw $2, 0x4($3)\n"
    "	jalr $2\n"
    "	daddu $5, $sp, $0\n"
    "	addiu $6, $0, 0x2\n"
    "	addiu $3, $0, 0x11\n"
    "	addiu $4, $0, 0x1\n"
    "	beqz $2, .L00176258\n"
    "	addiu $5, $0, 0x2\n"
    "	bne $2, $3, .L001762E4\n"
    "	addiu $2, $0, -0x1\n"
    "	lw $3, 0x4($sp)\n"
    "	bne $3, $4, .L00176230\n"
    "	nop\n"
    "	.word 0x1000FFF0\n" /* b .L001761E8 -- raw so ee-as can't pad the short loop */
    "	sw $6, 0x4($sp)\n"
    "	nop\n"
    ".L00176230:\n"
    "	bne $3, $5, .L00176240\n"
    "	addiu $2, $0, 0x3\n"
    "	b .L001761E8\n"
    "	sw $2, 0x4($sp)\n"
    ".L00176240:\n"
    "	bne $3, $2, .L0017625C\n"
    "	lw $3, %lo(D_1A1B78)($17)\n"
    "	addiu $2, $0, 0x4\n"
    "	b .L001761E8\n"
    "	sw $2, 0x4($sp)\n"
    "	nop\n"
    ".L00176258:\n"
    "	lw $3, %lo(D_1A1B78)($17)\n"
    ".L0017625C:\n"
    "	addiu $17, $19, 0x7C\n"
    "	addiu $18, $19, 0x80\n"
    "	lw $4, 0x8C($19)\n"
    "	lw $2, 0x28($3)\n"
    "	daddu $5, $17, $0\n"
    "	jalr $2\n"
    "	daddu $6, $18, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $16, $sp, 0x30\n"
    "	addiu $6, $0, 0x20\n"
    "	jal func_0011D534\n"
    "	daddu $4, $16, $0\n"
    "	lw $3, 0x78($19)\n"
    "	lw $6, 0x0($17)\n"
    "	daddu $5, $16, $0\n"
    "	lw $2, 0x0($18)\n"
    "	daddu $4, $19, $0\n"
    "	sw $3, 0x44($sp)\n"
    "	sw $6, 0x34($sp)\n"
    "	sw $2, 0x3C($sp)\n"
    "	jal func_0017B318\n"
    "	sw $0, 0x48($sp)\n"
    "	sw $2, 0x68($19)\n"
    "	sw $2, 0x6C($19)\n"
    "	sw $2, 0x4($2)\n"
    "	lw $4, 0x64($19)\n"
    "	lw $2, 0x6C($19)\n"
    "	sw $2, 0x0($2)\n"
    "	jal func_0017AE08\n"
    "	lw $5, 0x68($19)\n"
    "	lw $3, 0x70($19)\n"
    "	daddu $2, $0, $0\n"
    "	ori $3, $3, 0x1\n"
    "	sw $3, 0x70($19)\n"
    ".L001762E4:\n"
    "	ld $16, 0x50($sp)\n"
    "	ld $17, 0x58($sp)\n"
    "	ld $18, 0x60($sp)\n"
    "	ld $19, 0x68($sp)\n"
    "	ld $31, 0x70($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x80\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_00175FB8\n"
);
#endif
/* localdecomp:end func_00175FB8 */

extern PeerTransportApi *D_001A1B78;
extern PeerResourceApi *D_001A1B88;
extern PeerLink *func_00179080(void *);
extern PeerLink *func_00177348(PeerState *, PeerLink *);
extern void func_00179028(PeerLink *);
extern void func_00177F18(PeerState *, u32);
extern void func_0017B898();
extern s32 func_001521C0(void *);

/* localdecomp:start func_00176300 */
void func_00176300(PeerState *ctx) {
    if (!ctx) {
        return;
    }

    while (ctx->channels) {
        func_00179028(func_00177348(ctx, func_00179080(ctx->channels)));
    }
    while (ctx->entries) {
        func_00177F18(ctx, ctx->entries->payload.params.id);
    }
    if (ctx->resource) {
        func_0017B898(ctx->resource);
        ctx->resource = 0;
    }
    if (ctx->handle) {
        D_001A1B78->release(ctx->handle);
        ctx->handle = 0;
    }
    if (ctx->buffers[0]) {
        D_001A1B88->releaseBuffer(ctx->buffers[0]);
        ctx->buffers[0] = 0;
    }
    if (ctx->buffers[1]) {
        D_001A1B88->releaseBuffer(ctx->buffers[1]);
        ctx->buffers[1] = 0;
    }
    if (ctx->buffers[2]) {
        D_001A1B88->releaseBuffer(ctx->buffers[2]);
        ctx->buffers[2] = 0;
    }
    if (ctx->buffers[3]) {
        D_001A1B88->releaseBuffer(ctx->buffers[3]);
        ctx->buffers[3] = 0;
    }
    if (ctx->buffers[4]) {
        D_001A1B88->releaseBuffer(ctx->buffers[4]);
        ctx->buffers[4] = 0;
    }
    if (ctx->buffers[5]) {
        D_001A1B88->releaseBuffer(ctx->buffers[5]);
        ctx->buffers[5] = 0;
    }
    ctx->flags = 0;
    func_001521C0(&ctx);
}
/* localdecomp:end func_00176300 */

/* localdecomp:start func_001764C8 */
/* The connect fields of a PeerState: the state at 0xBC (1 while connecting) and, after the
   host name and port, whether the caller waits for the result (0) or not. */
typedef struct {
    u8 pad00[0x8C];
    void *handle;
    u8 pad90[0x2C];
    s32 state;
    char address[16];
    u32 port;
    s32 async;
} PeerConnect_1764C8;

/* Aligned to 8 (like GameOptions in 19AE60.c): retail clears it with one sd. */
typedef struct {
    u32 address;
    u32 port;
} PeerAddress_1764C8 __attribute__((aligned(8)));

extern s32 func_00120884();
extern char *func_00120D28(char *, const char *, u32);
extern u32 func_00151FA8(const char *);
extern void func_0017C480(u32);
/* s32 as in 17C2B8.c: the call then sets $v0, which steers the loop load to $v1. */
extern s32 func_001767C8(void *);

/* Connect `peer` to host:port; unless `async`, poll every 20 ms until the connect settles. */
s32 func_001764C8(PeerConnect_1764C8 *peer, const char *host, u32 port, s32 async) {
    PeerAddress_1764C8 address;

    if (peer == 0 || host == 0 || func_00120884(host) == 0 || port == 0) {
        return -1;
    }
    func_00120D28(peer->address, host, sizeof(peer->address));
    peer->port = port;
    peer->async = async;
    peer->state = 1;
    address = (PeerAddress_1764C8){0, 0};
    address.address = func_00151FA8(host);
    address.port = (u16)port;
    if (D_001A1B78->connect(peer->handle, &address) != 0) {
        return -1;
    }
    while (peer->state == 1 && peer->async == 0) {
        func_0017C480(20);
        func_001767C8(peer);
    }
    return 0;
}
/* localdecomp:end func_001764C8 */

extern s32 func_00177A10(PeerState *, s32);
extern void func_0017ACE8(PeerRoom *);

/* localdecomp:start func_001765D8 */
void func_001765D8(PeerState *peer) {
    if (peer->current > 0) {
        func_00177A10(peer, peer->current);
    }
    if (peer->channels) {
        func_0017ACE8(peer->channels);
    }
    peer->flags &= ~2;
}
/* localdecomp:end func_001765D8 */

extern s32 func_001771D0(PeerState *ctx, void *buffer, s32 capacity, u32 *outAddress, u32 *outPort);
extern s32 func_00176BE0(PeerState *ctx, u32 address, u32 port, u8 *buffer, s32 length);

/* localdecomp:start func_00176630 */
s32 func_00176630(PeerState *ctx) {
    u8 buffer[0x500];
    u32 address;
    u32 port = 0;
    s32 length;
    s32 result = 0;

    for (;;) {
        length = func_001771D0(ctx, buffer, sizeof(buffer), &address, &port);
        if (length < 0) {
            result = -1;
            break;
        }
        if (length == 0) {
            break;
        }
        if (func_00176BE0(ctx, address, port, buffer, length) != 0) {
            result = -1;
            break;
        }
    }
    return result;
}
/* localdecomp:end func_00176630 */

extern s32 func_00177580(PeerState *, s32, void *, s32);

/* localdecomp:start func_001766A8 */
s32 func_001766A8(PeerState *receiver, u32 now) {
    u8 buffer[0x800];
    s32 source = 0;
    s32 count;
    s32 total = 0;

    do {
        count = receiver->receive(receiver, &source, buffer, 0x800);
        total = (s32)((u32)total + (u32)count);
        if (count > 0) {
            func_00177580(receiver, source, buffer, count);
            receiver->lastReceive = now;
        } else if (total == 0 && receiver->active) {
            func_00177580(receiver, source, buffer, -1);
        }
        if (count < 0x800 && (count <= 0 || source != 0x3F))
            break;
    } while (count > 0);

    if (total == 0 && receiver->active && (s32)(now - receiver->lastReceive) > 1500) {
        func_00177580(receiver, receiver->peer, buffer, 0);
    }
    return total;
}
/* localdecomp:end func_001766A8 */

typedef struct PeerEntry {
    struct PeerEntry *prev;
    struct PeerEntry *next;
    void *context;
    s32 state;
    u32 time;
    s32 count;
    u8 pad18[8];
    u32 address;
    u32 altAddress;
    u32 port;
    u32 altPort;
    u32 channel;
    u32 id;
} PeerEntry;

typedef struct {
    u8 pad[0x74];
    s32 notify;
} PeerNotify;

typedef struct {
    u8 type;
    u8 channel;
    u16 length;
    u16 id;
    u16 sequence;
} PeerHeader;

extern u32 func_0017C370(void);
extern LobbyNode *func_0017B668(LobbyNode *first, u32 id);
extern void func_00178228(PeerState *ctx, u32 id);
extern void func_0017B450(LobbyNode *obj, s32 id);
extern void *func_00177330(s32 *session, s32 index);
extern s32 func_0017B508();
extern s32 func_001781C8(PeerState *peer, u16 first, s32 target, u16 second);
extern s32 func_001799C8();
extern s32 func_00179CB0();
extern s32 func_00179F80();

/* localdecomp:start func_001767C8 */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: with the two marked barriers (4 diffs) the argument moves of the
 * func_00175D40 and func_0017B4F0(e, 0x4000) calls come in the other order; without them (40
 * diffs) sched1's interblock pass moves func_0017B4D8's argument move into the loop test and the
 * 0x3000 test fills its slot from the 0x4000 test as a beql. for, while and else-if loop forms are
 * no closer. Retail's instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
typedef struct Entry_1767C8 {
    struct Entry_1767C8 *prev;
    struct Entry_1767C8 *next;
    u8 pad08[0x14];
    u32 sent;
} Entry_1767C8;

typedef struct {
    u8 pad00[0x50];
    s32 pending;
} PeerView_1767C8;

s32 func_001767C8(void *arg) {
    extern u32 func_0017C370(void);
    extern s32 func_00176630(PeerState *ctx);
    extern s32 func_00176950(PeerState *ctx);
    extern void *func_00177330(s32 *session, s32 index);
    extern s32 func_001796D0(void *room);
    extern s32 func_001766A8(PeerState *receiver, u32 now);
    extern void func_00175E60(void *peer);
    extern u32 func_0017B4D8(const u32 *session);
    extern void func_0017B4F0(u32 *session, u32 mask);
    extern void func_0017B4E0(u32 *session, u32 mask);
    extern s32 func_00175C18(PeerState *ctx, Entry_1767C8 *entry);
    extern s32 func_00175D40(PeerState *ctx, Entry_1767C8 *entry);
    PeerState *ctx = arg;
    u32 now = func_0017C370();
    u32 r;
    void *link;
    Entry_1767C8 *e;
    u32 flags;

    if (func_00176630(ctx) == 0 && func_00176950(ctx) == 0 && ctx->current > 0) {
        link = func_00177330((s32 *)ctx, ctx->current);
        if (link != 0) {
            func_001796D0(link);
        }
    }
    r = 0;
    if (ctx->receive != 0) {
        r = func_001766A8(ctx, now);
    }
    if (r <= 8000 && ((PeerView_1767C8 *)ctx)->pending != 0) {
        func_00175E60(ctx);
    }
    if (ctx->current != 0 && func_00177330((s32 *)ctx, ctx->current) != 0) {
        e = (Entry_1767C8 *)ctx->entries;
        goto next;
loop:
        /* FAKEMATCH: barrier: keeps the argument move of func_0017B4D8 out of the loop test */
        __asm__ volatile("");
        flags = func_0017B4D8((u32 *)e);
        if (flags & 0x40000000) {
            func_00175C18(ctx, e);
            func_0017B4F0((u32 *)e, 0x40000000);
        }
        if (flags & 0x3000) {
            func_00175D40(ctx, e);
            goto next;
        }
        /* FAKEMATCH: barrier: stops the 0x3000 test taking its delay slot from this test */
        __asm__ volatile("");
        if ((flags & 0x4000) && (s32)(now - e->sent) > 1500) {
            func_0017B4F0((u32 *)e, 0x4000);
            func_0017B4E0((u32 *)e, 0x2000);
        }
next:
        e = e->next;
        if (e != 0 && e != (Entry_1767C8 *)ctx->record) {
            goto loop;
        }
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl func_001767C8\n"
    ".ent func_001767C8\n"
    "func_001767C8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	sd $18, 0x10($sp)\n"
    "	sd $19, 0x18($sp)\n"
    "	sd $16, 0x0($sp)\n"
    "	sd $17, 0x8($sp)\n"
    "	sd $31, 0x20($sp)\n"
    "	jal func_0017C370\n"
    "	daddu $18, $4, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_00176630\n"
    "	daddu $19, $2, $0\n"
    "	bnel $2, $0, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	jal func_00176950\n"
    "	daddu $4, $18, $0\n"
    "	bnel $2, $0, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	lw $5, 0x98($18)\n"
    "	blezl $5, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	jal func_00177330\n"
    "	daddu $4, $18, $0\n"
    "	beql $2, $0, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	jal func_001796D0\n"
    "	daddu $4, $2, $0\n"
    "	lw $2, 0x48($18)\n"
    ".L00176834:\n"
    "	beqz $2, .L0017684C\n"
    "	daddu $3, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal func_001766A8\n"
    "	daddu $5, $19, $0\n"
    "	daddu $3, $2, $0\n"
    ".L0017684C:\n"
    "	sltiu $2, $3, 0x1F41\n"
    "	beql $2, $0, .L00176870\n"
    "	lw $5, 0x98($18)\n"
    "	lw $2, 0x50($18)\n"
    "	beql $2, $0, .L00176870\n"
    "	lw $5, 0x98($18)\n"
    "	jal func_00175E60\n"
    "	daddu $4, $18, $0\n"
    "	lw $5, 0x98($18)\n"
    ".L00176870:\n"
    "	beqz $5, .L00176934\n"
    "	ld $16, 0x0($sp)\n"
    "	jal func_00177330\n"
    "	daddu $4, $18, $0\n"
    "	beql $2, $0, .L00176934\n"
    "	ld $16, 0x0($sp)\n"
    "	b .L00176918\n"
    "	lw $16, 0x6C($18)\n"
    ".L00176890:\n"
    "	jal func_0017B4D8\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $17, $2, $0\n"
    "	lui $2, (0x40000000 >> 16)\n"
    "	and $2, $17, $2\n"
    "	beqz $2, .L001768C4\n"
    "	daddu $5, $16, $0\n"
    "	jal func_00175C18\n"
    "	nop\n"
    "	daddu $4, $16, $0\n"
    "	jal func_0017B4F0\n"
    "	lui $5, (0x40000000 >> 16)\n"
    ".L001768C4:\n"
    "	andi $2, $17, 0x3000\n"
    "	beqz $2, .L001768E0\n"
    "	daddu $5, $16, $0\n"
    "	jal func_00175D40\n"
    "	daddu $4, $18, $0\n"
    "	b .L0017691C\n"
    "	lw $16, 0x4($16)\n"
    ".L001768E0:\n"
    "	andi $2, $17, 0x4000\n"
    "	beql $2, $0, .L0017691C\n"
    "	lw $16, 0x4($16)\n"
    "	lw $2, 0x1C($16)\n"
    "	subu $2, $19, $2\n"
    "	slti $2, $2, 0x5DD\n"
    "	bnel $2, $0, .L0017691C\n"
    "	lw $16, 0x4($16)\n"
    "	daddu $4, $16, $0\n"
    "	jal func_0017B4F0\n"
    "	addiu $5, $0, 0x4000\n"
    "	daddu $4, $16, $0\n"
    "	jal func_0017B4E0\n"
    "	addiu $5, $0, 0x2000\n"
    ".L00176918:\n"
    "	lw $16, 0x4($16)\n"
    ".L0017691C:\n"
    "	beql $16, $0, .L00176934\n"
    "	ld $16, 0x0($sp)\n"
    "	lw $2, 0x68($18)\n"
    "	bne $16, $2, .L00176890\n"
    "	nop\n"
    "	ld $16, 0x0($sp)\n"
    ".L00176934:\n"
    "	daddu $2, $0, $0\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $31, 0x20($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x30\n"
    ".set at\n"
    ".set reorder\n"
    ".end func_001767C8\n"
);
#endif
/* localdecomp:end func_001767C8 */
/* localdecomp:start func_00176950 */
/* Resends to the peers whose timer ran out (1500 ticks once connected, 200 before), and sets flag 2
 * once every peer is connected. The two arms are the same code: retail keeps the count test (its
 * sltiu stays) after gcc merges them. */
s32 func_00176950(PeerState *ctx) {
    PeerEntry *e = (PeerEntry *)ctx->entries;
    s32 busy = 0;
    s32 idle = 0;
    u32 now = func_0017C370();
    u32 diff;

    for (e = e->next; e != 0 && e != (PeerEntry *)ctx->record; e = e->next) {
        if (e->state == 0) {
            idle = 1;
        } else {
            busy = 1;
        }
        diff = now - e->time;
        if ((e->state && diff < 1500) || (!e->state && diff < 200)) {
            continue;
        }
        if ((e->state && (u32)e->count < 30) || (!e->state && (u32)e->count < 100)) {
            func_00178228(ctx, e->id);
            e->time = now;
            e->count++;
        } else {
            func_00178228(ctx, e->id);
            e->time = now;
            e->count++;
        }
    }
    if (!(ctx->flags & 2) && busy && !idle) {
        ctx->flags |= 2;
    }
    return 0;
}
/* localdecomp:end func_00176950 */
/* localdecomp:start func_00176A68 */
typedef struct {
    u8 bytes[16];
} ChannelHeader_176A68;

typedef struct {
    u16 field00;
    u16 index;
    u8 data[0x40];
} ChannelInfo_176A68;

extern void *func_00179088(void *);
extern u8 *func_00179118(u8 *);
extern s32 func_001205B0(const char *, const char *);
extern void *func_001772F0();
extern void func_001790E8(char *, const char *);
extern void func_0017AE08();
extern void func_00179448();
extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00179128(void *, u32, u8 *, const void *, u32);

s32 func_00176A68(PeerState *ctx, u32 arg, s32 *id, char *name) {
    ChannelHeader_176A68 header;
    ChannelInfo_176A68 info;
    void *link = ctx->channels;
    LobbyNode *node;

    if (id == 0 || name == 0 || name[0] == 0) {
        return 1;
    }
    *id = 1;
    while (func_00177330((s32 *)ctx, *id) != 0) {
        *id = *id + 1;
    }
    while ((link = func_00179088(link)) != 0 && link != ctx->channels) {
        if (func_001205B0((char *)func_00179118(link), name) == 0) {
            return 1;
        }
    }
    if (ctx->current > 0) {
        func_00177A10(ctx, ctx->current);
        ctx->current = 0;
    }
    link = func_001772F0(ctx, *id, arg);
    func_001790E8(link, name);
    node = func_0017B668(ctx->entries, ctx->localId);
    func_0017AE08(link, node);
    func_00179448(link, &info);
    func_001794F0(ctx->channels, header.bytes, 6, sizeof(info));
    ctx->current = info.index;
    func_0017B450(node, ctx->current);
    return func_00179128(ctx->channels, ctx->localId, header.bytes, &info, sizeof(info));
}
/* localdecomp:end func_00176A68 */
/* localdecomp:start func_00176BE0 */
s32 func_00176BE0(PeerState *ctx, u32 address, u32 port, u8 *buffer, s32 length) {
    PeerHeader header;
    PeerEntry *peer;
    PeerEntry *start;
    PeerEntry *target;
    void *channel;
    u32 now;
    u32 id;
    s32 result;

    now = func_0017C370();
    if ((u32)length < 8) {
        return -1;
    }
    header = *(PeerHeader *)buffer;
    if (header.type & 0x80) {
        header.type &= 0x7F;
        __builtin_memcpy(buffer, &header, sizeof(header));
        peer = (PeerEntry *)func_0017B668(ctx->entries, header.id);
        if (peer != 0 && peer->state == 0) {
            if (peer->address == address) {
                peer->port = port;
                peer->state = 2;
            } else if (peer->altAddress == address) {
                peer->altPort = port;
                peer->state = 1;
            } else {
                peer = 0;
            }
        }
    } else {
        start = (PeerEntry *)ctx->entries;
        peer = start;
        while (peer != 0) {
            if (peer->address == address && peer->port == port) {
                if (peer->state == 0) {
                    peer->state = 2;
                }
                break;
            }
            if (peer->altAddress == address && peer->altPort == port) {
                if (peer->state == 0) {
                    peer->state = 1;
                }
                break;
            }
            peer = peer->next;
            if (peer == start) {
                peer = 0;
            }
        }
    }
    if (peer == 0) {
        return 0;
    }
    peer->time = now;
    peer->count = 0;
    id = peer->id;
    target = (PeerEntry *)func_0017B668(ctx->entries, header.id);
    if (target == 0) {
        return 0;
    }
    switch (header.type) {
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x2F:
    case 0x30:
        if (header.length != length - 12) {
            return -1;
        }
        break;
    default:
        if (header.length != length - 8) {
            return -1;
        }
        break;
    }
    if (header.id == ctx->localId) {
        return 0;
    }
    if (header.channel != 0) {
        if (header.channel != target->channel || header.channel != ctx->current) {
            func_00178228(ctx, target->id);
            target->time = now;
            target->count++;
            if (header.channel != ctx->current) {
                return 0;
            }
            func_0017B450((LobbyNode *)target, header.channel);
        }
    }
    channel = func_00177330((s32 *)ctx, header.channel);
    if (channel == 0) {
        return 0;
    }
    result = func_0017B508(target, &header, id);
    if (result != 0xFFFF && result != id) {
        if (((PeerNotify *)ctx)->notify != 0) {
            func_001781C8(ctx, header.channel, id, header.id);
        }
        return 0;
    }
    if (header.channel != 0) {
        if ((u8)(header.type - 0x20) < 4 || header.type == 0x2F) {
            return func_001799C8(channel, &header, peer, buffer, length);
        }
        if (header.type == 0x30) {
            return func_00179CB0(channel, &header, peer, buffer, length);
        }
    }
    return func_00179F80(channel, &header, peer, buffer, length);
}
/* localdecomp:end func_00176BE0 */

extern LobbyNode *func_0017B668(LobbyNode *, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00177080(PeerState *, const void *, s32, u32, u32);
extern u32 D_0023FFE8;
extern u32 D_0023FFEC;

/* localdecomp:start func_00176F48 */
s32 func_00176F48(PeerState *ctx, u32 id, const void *header, const void *data, u32 size) {
    u8 buffer[0x500];
    LobbyNode *state;
    u32 length;
    s32 result = 0;

    state = func_0017B668(ctx->entries, id);
    if (size + 8 > sizeof(buffer)) {
        return -1;
    }
    if (!state) {
        return -1;
    }

    length = 8;
    __builtin_memcpy(buffer, header, 8);
    func_0011D380(buffer + length, data, size);
    length += size;

    if (state->payload.params.field04 && state->mode < 2) {
        if (!state->payload.params.field0C) {
            return -1;
        }
        if (length != func_00177080(ctx, buffer, length, state->payload.params.field04, state->payload.params.field0C))
            result = -1;
    }
    if (state->payload.params.field00 && (state->mode == 2 || state->mode == 0)) {
        if (!state->payload.params.field08) {
            return -1;
        }
        if (length != func_00177080(ctx, buffer, length, state->payload.params.field00, state->payload.params.field08))
            result = -1;
    }
    return result;
}
/* localdecomp:end func_00176F48 */

/* localdecomp:start func_00177080 */
s32 func_00177080(PeerState *connection, const void *data, s32 length, u32 address, u32 port) {
    if (D_001A1B78->send(connection->handle, address, port, data, (u16)length)) {
        D_0023FFEC += length;
        return -1;
    }
    D_0023FFE8 += length;
    return length;
}
/* localdecomp:end func_00177080 */

/* localdecomp:start func_00177100 */
s32 func_00177100(void *arg0, void *arg1, s32 initial, LobbyNode *entry) {
    s32 result = initial;
    u32 mode = entry->mode;
    s32 value;

    if (entry->payload.params.field00 && (mode == 2 || mode == 0)) {
        if (entry->payload.params.field08) {
            result = func_00177080(arg0, arg1, initial, entry->payload.params.field00, entry->payload.params.field08);
        } else {
            return -1;
        }
    }
    if (entry->payload.params.field04 && mode < 2) {
        if (!entry->payload.params.field0C) {
            return -1;
        }
        value = func_00177080(arg0, arg1, initial, entry->payload.params.field04, entry->payload.params.field0C);
        if (value != initial)
            result = value;
    }
    return result;
}
/* localdecomp:end func_00177100 */

extern u32 D_0023FFF8;

/* localdecomp:start func_001771D0 */
s32 func_001771D0(PeerState *ctx, void *buffer, s32 capacity, u32 *outAddress, u32 *outPort) {
    PeerReceiveInfo info;

    *outAddress = 0;
    *outPort = 0;
    info.size = 0;
    D_001A1B78->refresh(ctx->handle);
    D_001A1B78->getAddress(ctx->handle, 0, &info.address, &info.port);
    if (D_001A1B78->receive(ctx->handle, 0, buffer, capacity, &info.size)) {
        return -1;
    }
    if (info.size != 0) {
        if (ctx->port == *outPort) {
            if (info.address == func_00151FA8(ctx->address)) {
                return 0;
            }
        }
        D_0023FFF8 += info.size;
        *outAddress = info.address;
        *outPort = info.port;
    }
    return info.size;
}
/* localdecomp:end func_001771D0 */

extern void *func_00178E70(void **, void *, void *, u32);

/* localdecomp:start func_001772F0 */
void * func_001772F0(void **session, void *record, u32 index) {
    void *entry = func_00178E70(session, session[25], record, index);

    if (!session[25]) {
        session[25] = entry;
    }
    return entry;
}
/* localdecomp:end func_001772F0 */

extern void *func_00179090(void *, s32);

/* localdecomp:start func_00177330 */
void *func_00177330(s32 *session, s32 index) {
    return func_00179090((void *)session[25], index);
}
/* localdecomp:end func_00177330 */

extern void func_001790C8(PeerLink *item);

/* localdecomp:start func_00177348 */
PeerLink *func_00177348(PeerState *peer, PeerLink *item) {
    if (item) {
        if (item == peer->channels) {
            peer->channels = 0;
        } else {
            func_001790C8(item);
        }
    }
    return item;
}
/* localdecomp:end func_00177348 */

/* localdecomp:start func_00177390 */
u32 func_00177390(const u32 *session) {
    return session[26];
}
/* localdecomp:end func_00177390 */

/* localdecomp:start func_00177398 */
u32 func_00177398(const u32 *session) {
    return session[27];
}
/* localdecomp:end func_00177398 */

/* localdecomp:start func_001773A0 */
LobbyNode *func_001773A0(void **session, u32 id) {
    return func_0017B668(session[27], id);
}
/* localdecomp:end func_001773A0 */

/* localdecomp:start func_001773B8 */
void func_001773B8(u32 *session, u32 mask) {
    session[28] |= mask;
}
/* localdecomp:end func_001773B8 */

/* localdecomp:start func_001773C8 */
void func_001773C8(u32 *session, u32 mask) {
    session[28] &= ~mask;
}
/* localdecomp:end func_001773C8 */

typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_1777C0;

extern void *func_001778D0(s32 *state);
extern s32 func_00179120(void *p);
extern void func_00175F68(u32 *state);
extern u32 func_00175FA0(u32 *state);
extern s32 func_001777C0(PeerState *peer, u8 *data, s32 size);

/* localdecomp:start func_001773E0 */
typedef struct Peer_1773E0 {
    u8 pad00[0x4C];
    void (*deliver)(struct Peer_1773E0 *peer, s32 id, s32 tag, void *data, s32 size);
} Peer_1773E0;

typedef struct {
    u8 pad00[0x34];
    s32 tag;
    u8 pad38[0x84C - 0x38];
    void *binding;
} Packet_1773E0;

extern u32 func_00175F58(const u32 *state);
extern s32 func_001785D0(void *p);
extern void func_0017BDD8(u32 address, void *item);
extern void *func_0017BBA8(void *cache, s32 type);
extern s32 func_00178960(void *binding, u8 *src, s32 srcLen, u8 *dst, s32 dstLen);
extern u32 func_0017B4D8(const u32 *session);
extern void func_0017B4F0(u32 *session, u32 mask);

s32 func_001773E0(void *ctx, void *packet, s32 id, void *data, s32 length) {
    u8 buffer[0x800];
    Peer_1773E0 *peer = ctx;
    Packet_1773E0 *entry = packet;
    s32 received = 0;
    s32 result = 0;
    void *binding;

    binding = entry->binding;
    if (binding != 0) {
        if (length != 0) {
            if (func_001785D0(binding) != id) {
                func_0017BDD8(func_00175F58((u32 *)ctx), entry->binding);
                entry->binding = 0;
            }
        } else {
            id = func_001785D0(binding);
        }
        binding = entry->binding;
    }
    if (binding == 0 && length != 0) {
        binding = func_0017BBA8((void *)func_00175F58((u32 *)ctx), id);
        entry->binding = binding;
    }
    if (binding != 0) {
        received = func_00178960(binding, data, length, buffer, sizeof(buffer));
    }
    if (received != 0) {
        result = received;
        if (peer->deliver != 0) {
            peer->deliver(peer, id, entry->tag, buffer, result);
        }
    } else if (length == 0) {
        if (func_0017B4D8((u32 *)packet) & 0x1000) {
            func_0017BDD8(func_00175F58((u32 *)ctx), entry->binding);
            entry->binding = 0;
            func_0017B4F0((u32 *)packet, 0x1000);
            if (peer->deliver != 0) {
                peer->deliver(peer, id, entry->tag, buffer, 0);
            }
        }
    }
    return result;
}
/* localdecomp:end func_001773E0 */
/* localdecomp:start func_00177580 */
typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerHeader_177580;

typedef struct {
    u8 pad00[0x5C];
    u32 owner;
    LobbyNode *stream;
    u8 pad64[0x78 - 0x64];
    u32 localId;
    u8 pad7c[0x90 - 0x7C];
    s32 type;
} Session_177580;

extern s32 func_0017AFE0(u8 *record);
extern void *func_0017BAD8(void *pool, s32 type, s32 size);
extern void func_00175F60(u32 *state);
extern s32 func_001785E0(void *p);
extern s32 func_001785E8(void *stream, u8 *in, s32 inLen, u8 *out, s32 outLen);
extern PeerRoom *func_00177868(PeerState *ctx);

s32 func_00177580(PeerState *ctx, s32 type, void *data, s32 size) {
    Session_177580 *session = (Session_177580 *)ctx;
    PeerHeader_177580 header;
    u8 buffer[0x1E0];
    void *channel;
    LobbyNode *stream;
    s32 total = 0;
    s32 capacity;
    s32 n;
    u16 sequence;

    channel = func_00177868(ctx);
    if (channel == 0) {
        return 0;
    }
    stream = session->stream;
    if (size != 0) {
        if (session->type != type) {
            if (stream != 0) {
                func_0017BDD8(session->owner, stream);
                session->stream = 0;
                stream = 0;
            }
            session->type = 0;
        }
        if (stream == 0) {
            session->stream = func_0017BAD8((void *)session->owner, type, func_0017AFE0((u8 *)channel));
            if (session->stream == 0) {
                session->type = 0;
                return 0;
            }
            session->type = type;
            func_00175F60((u32 *)ctx);
            stream = session->stream;
        }
    }
    capacity = 0x88;
    if (stream != 0) {
        capacity = func_001785E0(stream) * 4;
    }
    switch (type) {
    case 0x21:
        header.type = 0x20;
        capacity = 0xF0;
        break;
    case 0x22:
        header.type = 0x21;
        break;
    case 0x24:
        header.type = 0x23;
        break;
    case 0x23:
        header.type = 0x22;
        break;
    case 0x3F:
    default:
        header.type = 0x2F;
        capacity = 0x1E0;
        break;
    }
    header.type |= 0x80;
    header.source = session->localId;
    header.flags = func_00179120(channel);
    if (size == 0) {
        header.sequence = func_00175FA0((u32 *)ctx);
        header.size = 0;
        func_00179128(channel, session->localId, (u8 *)&header, buffer, 0);
        if (session->stream != 0) {
            func_0017BDD8(session->owner, session->stream);
            session->stream = 0;
        }
        session->type = 0;
        return 0;
    }
    if (size == -1) {
        size = 0;
    }
    while (1) {
        n = func_001785E8(session->stream, data, size, buffer, capacity);
        size = 0;
        if (n <= 0) {
            return total;
        }
        total += n;
        sequence = func_00175FA0((u32 *)ctx);
        header.size = n;
        header.sequence = sequence;
        func_00179128(channel, session->localId, (u8 *)&header, buffer, header.size);
    }
}
/* localdecomp:end func_00177580 */
/* localdecomp:start func_001777C0 */
s32 func_001777C0(PeerState *peer, u8 *data, s32 size) {
    PeerHeader_1777C0 header;
    void *channel;
    u32 type = 0xB0;

    channel = func_001778D0((s32 *)peer);
    if (channel == 0) {
        return 0;
    }
    header.type = type;
    header.source = peer->localId;
    header.flags = func_00179120(channel);
    header.size = size;
    header.sequence = func_00175FA0((u32 *)peer);
    func_00179128(channel, peer->localId, (u8 *)&header, data, header.size);
    if (size == 0) {
        func_00175F68((u32 *)peer);
    }
    return size;
}
/* localdecomp:end func_001777C0 */
