#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 peer_media_flags(const u32 *session);
extern s32 peer_decode_audio(void *ctx, void *packet, s32 size, void *buffer, s32 length);
extern u32 peer_get_media_pool(const u32 *);
extern void peer_mark_media(u32 *session, u32 mask);
extern void peer_unmark_media(u32 *session, u32 mask);
extern void peer_free_state(PeerState *);
/* --- end of declarations from other files --- */

/* localdecomp:start peer_get_media_pool */
/* peer_get_media_pool: Return the media resource pool held by state. */
u32 peer_get_media_pool(const u32 *state) {
    return state[23];
}
/* localdecomp:end peer_get_media_pool */

/* localdecomp:start peer_reset_audio_sequence */
/* peer_reset_audio_sequence: Restart the audio sequence in state for a new codec. */
void peer_reset_audio_sequence(u32 *state) {
    state[1] = 0;
}
/* localdecomp:end peer_reset_audio_sequence */

/* localdecomp:start peer_reset_image_sequence */
/* peer_reset_image_sequence: Restart image numbering in state after the last frame. */
void peer_reset_image_sequence(u32 *state) {
    state[2] = 0;
}
/* localdecomp:end peer_reset_image_sequence */

/* localdecomp:start peer_next_audio_sequence */
/* peer_next_audio_sequence: Return the current audio number in state and advance it. */
u32 peer_next_audio_sequence(u32 *state) {
    return state[1]++;
}
/* localdecomp:end peer_next_audio_sequence */

/* localdecomp:start peer_next_image_sequence */
/* peer_next_image_sequence: Return the current image number in state and advance it. */
u32 peer_next_image_sequence(u32 *state) {
    return state[2]++;
}
/* localdecomp:end peer_next_image_sequence */

/* localdecomp:start peer_next_packet_sequence */
/* peer_next_packet_sequence: Return the packet number in state and advance it for the next
 * datagram. */
u32 peer_next_packet_sequence(u32 *state) {
    return state[0]++;
}
/* localdecomp:end peer_next_packet_sequence */

/* localdecomp:start peer_open_transport */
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
    s32 inputBits;
    s32 outputBits;
    s32 inputRate;
    s32 outputRate;
    s32 inputChannels;
    s32 outputChannels;
    u8 pad28[0x20];
    PeerHookA readAudio;
    PeerHookB deliverAudio;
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
    s32 notifyDuplicates;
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
    s32 inputChannels;
    s32 inputBits;
    s32 inputRate;
    s32 outputChannels;
    s32 outputBits;
    s32 outputRate;
    s32 width;
    s32 height;
    s32 notifyDuplicates;
    s32 channels;
    s32 socketOptions;
    PeerHookA readAudio;
    PeerHookB deliverAudio;
    PeerHookC hasBuffers;
    PeerHookD hasExtraBuffers;
} PeerTransportParams;

typedef struct {
    s32 port;
    s32 attempt;
    s32 maxPeers;
    s32 packetSize;
    s32 sendCapacity;
    s32 receiveCapacity;
    u8 pad18[4];
    s32 socketOptions;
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
    s32 flags;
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

extern PeerSocketApi *dme_transport_api;
extern PeerBufferApi *dme_image_api;

extern void *peer_add_channel(void **session, void *record, u32 index);
extern void *func_0011D534(void *, s32, u32);

/* peer_open_transport: Initialize peer from params, allocate image planes and open the socket.
 * Add the local peer to channel zero. Return 1 if already open, -1 on hard failure or 0 after
 * setup. */
s32 peer_open_transport(PeerContext *peer, PeerTransportParams *params) {
    extern void *peer_allocate_media_pool(s32 first, s32 second);
    extern PeerNode *peer_create_member(PeerContext *, PeerNodeInfo *);
    extern void peer_attach_member(void *, PeerNode *);
    extern void peer_socket_event(void *arg0, void *arg1, s32 event, s32 status, void *socket);
    PeerSocketConfig config;
    PeerNodeInfo info;
    PeerNode *node;
    s32 result;
    void **handle;

    if (peer->ready) {
        return 1;
    }
    peer_add_channel((void **)peer, 0, 3);
    peer->channels = params->channels;
    peer->readAudio = params->readAudio;
    peer->notifyDuplicates = params->notifyDuplicates;
    peer->inputBits = params->inputBits;
    peer->deliverAudio = params->deliverAudio;
    peer->outputBits = params->outputBits;
    peer->hasBuffers = params->hasBuffers;
    peer->hasExtraBuffers = params->hasExtraBuffers;
    peer->inputChannels = params->inputChannels;
    peer->outputChannels = params->outputChannels;
    peer->inputRate = params->inputRate;
    peer->outputRate = params->outputRate;
    if (peer->channels <= 0) {
        peer->channels = 1;
    }
    peer->streams = peer_allocate_media_pool((s32)peer, peer->channels);
    peer->width = params->width;
    peer->height = params->height;
    if (peer->hasBuffers) {
        peer->buffers[0] = dme_image_api->allocate(peer->width, peer->height);
        peer->buffers[1] = dme_image_api->allocate(peer->width / 2, peer->height / 2);
        peer->buffers[2] = dme_image_api->allocate(peer->width / 2, peer->height / 2);
    }
    if (peer->hasExtraBuffers) {
        peer->buffers[3] = dme_image_api->allocate(peer->width, peer->height);
        peer->buffers[4] = dme_image_api->allocate(peer->width / 2, peer->height / 2);
        peer->buffers[5] = dme_image_api->allocate(peer->width / 2, peer->height / 2);
    }
    func_0011D534(&config, 0, sizeof(config));
    config.port = params->port;
    config.attempt = 1;
    config.packetSize = 0x500;
    config.maxPeers = 0x100;
    config.callback = peer_socket_event;
    config.socketOptions = params->socketOptions;
    config.sendCapacity = 0x1000;
    config.context = peer;
    config.receiveCapacity = 0x1000;
    handle = &peer->handle;
retry:
    result = dme_transport_api->open(handle, &config);
    if (result != 0) {
        /* Only status 17 advances to another socket attempt. */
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
    dme_transport_api->getAddress(peer->handle, &peer->address, &peer->port);
    func_0011D534(&info, 0, sizeof(info));
    info.id = peer->localId;
    info.address = peer->address;
    info.port = peer->port;
    info.flags = 0;
    node = peer_create_member(peer, &info);
    peer->first = node;
    peer->last = node;
    peer->first->prev = peer->first;
    peer->last->next = peer->last;
    peer_attach_member(peer->room, peer->first);
    peer->ready = 1;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl peer_open_transport\n"
    ".ent peer_open_transport\n"
    "peer_open_transport:\n"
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
    "	jal peer_add_channel\n"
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
    "	jal peer_allocate_media_pool\n"
    "	daddu $4, $19, $0\n"
    "	lw $4, 0x1C($17)\n"
    "	lw $3, 0x50($19)\n"
    "	sw $4, 0x9C($19)\n"
    "	sw $2, 0x5C($19)\n"
    "	lw $5, 0x20($17)\n"
    "	beqz $3, .L00176104\n"
    "	sw $5, 0xA0($19)\n"
    "	lui $16, %hi(dme_image_api_short)\n"
    "	addiu $16, $16, %lo(dme_image_api_short)\n"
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
    "	lui $16, %hi(dme_image_api_short)\n"
    "	lw $4, 0x9C($19)\n"
    "	addiu $16, $16, %lo(dme_image_api_short)\n"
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
    "	lui $2, %hi(peer_socket_event)\n"
    "	addiu $7, $0, 0x1000\n"
    "	addiu $2, $2, %lo(peer_socket_event)\n"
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
    "	lui $17, %hi(dme_transport_api_short)\n"
    "	addiu $16, $19, 0x8C\n"
    ".L001761E8:\n"
    "	lw $3, %lo(dme_transport_api_short)($17)\n"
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
    "	lw $3, %lo(dme_transport_api_short)($17)\n"
    "	addiu $2, $0, 0x4\n"
    "	b .L001761E8\n"
    "	sw $2, 0x4($sp)\n"
    "	nop\n"
    ".L00176258:\n"
    "	lw $3, %lo(dme_transport_api_short)($17)\n"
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
    "	jal peer_create_member\n"
    "	sw $0, 0x48($sp)\n"
    "	sw $2, 0x68($19)\n"
    "	sw $2, 0x6C($19)\n"
    "	sw $2, 0x4($2)\n"
    "	lw $4, 0x64($19)\n"
    "	lw $2, 0x6C($19)\n"
    "	sw $2, 0x0($2)\n"
    "	jal peer_attach_member\n"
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
    ".end peer_open_transport\n"
);
#endif
/* localdecomp:end peer_open_transport */

extern PeerTransportApi *dme_transport_api;
extern PeerResourceApi *dme_image_api;
extern PeerLink *peer_next_room_link(void *);
extern PeerLink *peer_detach_channel(PeerState *, PeerLink *);
extern void peer_free_room(PeerLink *);
extern void peer_remove_member(PeerState *, u32);
extern void peer_free_media_pool();
extern s32 dme_heap_free(void *);

/* localdecomp:start peer_free_state */
/* peer_free_state: Tear down channels, participants, media resources, socket and image planes
 * before freeing peer. */
void peer_free_state(PeerState *peer) {
    if (!peer) {
        return;
    }

    while (peer->channels) {
        peer_free_room(peer_detach_channel(peer, peer_next_room_link(peer->channels)));
    }
    while (peer->entries) {
        peer_remove_member(peer, peer->entries->payload.params.id);
    }
    if (peer->resource) {
        peer_free_media_pool(peer->resource);
        peer->resource = 0;
    }
    if (peer->handle) {
        dme_transport_api->release(peer->handle);
        peer->handle = 0;
    }
    if (peer->buffers[0]) {
        dme_image_api->releaseBuffer(peer->buffers[0]);
        peer->buffers[0] = 0;
    }
    if (peer->buffers[1]) {
        dme_image_api->releaseBuffer(peer->buffers[1]);
        peer->buffers[1] = 0;
    }
    if (peer->buffers[2]) {
        dme_image_api->releaseBuffer(peer->buffers[2]);
        peer->buffers[2] = 0;
    }
    if (peer->buffers[3]) {
        dme_image_api->releaseBuffer(peer->buffers[3]);
        peer->buffers[3] = 0;
    }
    if (peer->buffers[4]) {
        dme_image_api->releaseBuffer(peer->buffers[4]);
        peer->buffers[4] = 0;
    }
    if (peer->buffers[5]) {
        dme_image_api->releaseBuffer(peer->buffers[5]);
        peer->buffers[5] = 0;
    }
    peer->flags = 0;
    dme_heap_free(&peer);
}
/* localdecomp:end peer_free_state */

/* localdecomp:start peer_connect_server */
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
} PeerConnectState;

/* Aligned to 8 (like GameOptions in 19AE60.c): retail clears it with one sd. */
typedef struct {
    u32 address;
    u32 port;
} PeerAddress_1764C8 __attribute__((aligned(8)));

extern s32 func_00120884();
extern char *func_00120D28(char *, const char *, u32);
extern u32 dme_pack_ipv4(const char *);
extern void peer_delay(u32);
/* s32 as in 17C2B8.c: the call then sets $v0, which steers the loop load to $v1. */
extern s32 peer_update(void *);

/* peer_connect_server: Start a connection from peer to host and port. Unless async is set, poll
 * every 20 ms until the state changes. Return 0 or -1 for bad input or a failed start. */
s32 peer_connect_server(PeerConnectState *peer, const char *host, u32 port, s32 async) {
    PeerAddress_1764C8 address;

    if (peer == 0 || host == 0 || func_00120884(host) == 0 || port == 0) {
        return -1;
    }
    func_00120D28(peer->address, host, sizeof(peer->address));
    peer->port = port;
    peer->async = async;
    peer->state = 1;
    address = (PeerAddress_1764C8){0, 0};
    address.address = dme_pack_ipv4(host);
    address.port = (u16)port;
    if (dme_transport_api->connect(peer->handle, &address) != 0) {
        return -1;
    }
    while (peer->state == 1 && peer->async == 0) {
        peer_delay(20);
        peer_update(peer);
    }
    return 0;
}
/* localdecomp:end peer_connect_server */

extern s32 peer_leave_channel(PeerState *, s32);
extern void peer_reset_room(PeerRoom *);

/* localdecomp:start peer_disconnect */
/* peer_disconnect: Leave the current channel, clear the channel list state and drop the connected
 * flag on peer. */
void peer_disconnect(PeerState *peer) {
    if (peer->current > 0) {
        peer_leave_channel(peer, peer->current);
    }
    if (peer->channels) {
        peer_reset_room(peer->channels);
    }
    peer->flags &= ~2;
}
/* localdecomp:end peer_disconnect */

extern s32 peer_read_datagram(PeerState *ctx, void *buffer, s32 capacity, u32 *outAddress, u32 *outPort);
extern s32 peer_dispatch_packet(PeerState *ctx, u32 address, u32 port, u8 *buffer, s32 length);

/* localdecomp:start peer_receive_packets */
/* peer_receive_packets: Read and dispatch datagrams for peer until none remain. Return 0 or -1 on
 * receive or dispatch failure. */
s32 peer_receive_packets(PeerState *peer) {
    u8 buffer[0x500];
    u32 address;
    u32 port = 0;
    s32 length;
    s32 result = 0;

    for (;;) {
        length = peer_read_datagram(peer, buffer, sizeof(buffer), &address, &port);
        if (length < 0) {
            result = -1;
            break;
        }
        if (length == 0) {
            break;
        }
        if (peer_dispatch_packet(peer, address, port, buffer, length) != 0) {
            result = -1;
            break;
        }
    }
    return result;
}
/* localdecomp:end peer_receive_packets */

extern s32 peer_send_audio(PeerState *, s32, void *, s32);

/* localdecomp:start peer_poll_audio */
/* peer_poll_audio: Pull audio from receiver and send it on the channel. Use now to end a silent
 * stream after 1500 ticks. Return the accumulated callback count. */
s32 peer_poll_audio(PeerState *receiver, u32 now) {
    u8 buffer[0x800];
    s32 streamType = 0;
    s32 bytesRead;
    s32 total = 0;

    do {
        bytesRead = receiver->receive(receiver, &streamType, buffer, 0x800);
        total = (s32)((u32)total + (u32)bytesRead);
        if (bytesRead > 0) {
            peer_send_audio(receiver, streamType, buffer, bytesRead);
            receiver->lastReceive = now;
        } else if (total == 0 && receiver->active) {
            /* A negative size flushes buffered audio without ending the stream. */
            peer_send_audio(receiver, streamType, buffer, -1);
        }
        if (bytesRead < 0x800 && (bytesRead <= 0 || streamType != 0x3F))
            break;
    } while (bytesRead > 0);

    if (total == 0 && receiver->active && (s32)(now - receiver->lastReceive) > 1500) {
        peer_send_audio(receiver, receiver->peer, buffer, 0);
    }
    return total;
}
/* localdecomp:end peer_poll_audio */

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

extern u32 peer_clock(void);
extern LobbyNode *peer_lookup_member(LobbyNode *first, u32 id);
extern void peer_probe_route(PeerState *ctx, u32 id);
extern void peer_move_member(LobbyNode *obj, s32 id);
extern void *peer_find_channel(s32 *session, s32 index);
extern s32 peer_remember_sender();
extern s32 peer_report_duplicate(PeerState *peer, u16 first, s32 target, u16 second);
extern s32 peer_receive_audio();
extern s32 peer_receive_image();
extern s32 peer_receive_control();

/* localdecomp:start peer_update */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: with the two marked barriers (4 diffs) the argument moves of the
 * func_00175D40 and func_0017B4F0(e, 0x4000) calls come in the other order; without them (40
 * diffs) sched1's interblock pass moves func_0017B4D8's argument move into the loop test and the
 * 0x3000 test fills its slot from the 0x4000 test as a beql. for, while and else-if loop forms are
 * no closer. Retail's instructions, with symbol names. */
#if 0 /* C version (4 diffs) */
typedef struct PeerMediaMember {
    struct PeerMediaMember *prev;
    struct PeerMediaMember *next;
    u8 pad08[0x14];
    u32 sent;
} PeerMediaMember;

typedef struct {
    u8 pad00[0x50];
    s32 pending;
} PeerImageSendView;

/* peer_update: Poll transport and channel state for session, then service audio and image queues.
 * Return 0. */
s32 peer_update(void *session) {
    extern u32 peer_clock(void);
    extern s32 peer_receive_packets(PeerState *ctx);
    extern s32 peer_refresh_routes(PeerState *ctx);
    extern void *peer_find_channel(s32 *session, s32 index);
    extern s32 peer_tick_room(void *room);
    extern s32 peer_poll_audio(PeerState *receiver, u32 now);
    extern void peer_send_image(void *peer);
    extern u32 peer_media_flags(const u32 *session);
    extern void peer_unmark_media(u32 *session, u32 mask);
    extern void peer_mark_media(u32 *session, u32 mask);
    extern s32 peer_decode_image(PeerState *ctx, PeerMediaMember *entry);
    extern s32 peer_drain_audio(PeerState *ctx, PeerMediaMember *entry);
    PeerState *ctx = session;
    u32 now = peer_clock();
    u32 audioBytes;
    void *link;
    PeerMediaMember *entry;
    u32 flags;

    if (peer_receive_packets(ctx) == 0 && peer_refresh_routes(ctx) == 0 && ctx->current > 0) {
        link = peer_find_channel((s32 *)ctx, ctx->current);
        if (link != 0) {
            peer_tick_room(link);
        }
    }
    audioBytes = 0;
    if (ctx->receive != 0) {
        audioBytes = peer_poll_audio(ctx, now);
    }
    if (audioBytes <= 8000 && ((PeerImageSendView *)ctx)->pending != 0) {
        peer_send_image(ctx);
    }
    if (ctx->current != 0 && peer_find_channel((s32 *)ctx, ctx->current) != 0) {
        entry = (PeerMediaMember *)ctx->entries;
        goto next;
loop:
        /* FAKEMATCH: barrier: keeps the argument move of func_0017B4D8 out of the loop test */
        __asm__ volatile("");
        flags = peer_media_flags((u32 *)entry);
        /* An image is ready. Bits 12 and 13 below request audio delivery or a flush. */
        if (flags & 0x40000000) {
            peer_decode_image(ctx, entry);
            peer_unmark_media((u32 *)entry, 0x40000000);
        }
        if (flags & 0x3000) {
            peer_drain_audio(ctx, entry);
            goto next;
        }
        /* FAKEMATCH: barrier: stops the 0x3000 test taking its delay slot from this test */
        __asm__ volatile("");
        if ((flags & 0x4000) && (s32)(now - entry->sent) > 1500) {
            peer_unmark_media((u32 *)entry, 0x4000);
            peer_mark_media((u32 *)entry, 0x2000);
        }
next:
        entry = entry->next;
        if (entry != 0 && entry != (PeerMediaMember *)ctx->record) {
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
    ".globl peer_update\n"
    ".ent peer_update\n"
    "peer_update:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x30\n"
    "	sd $18, 0x10($sp)\n"
    "	sd $19, 0x18($sp)\n"
    "	sd $16, 0x0($sp)\n"
    "	sd $17, 0x8($sp)\n"
    "	sd $31, 0x20($sp)\n"
    "	jal peer_clock\n"
    "	daddu $18, $4, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal peer_receive_packets\n"
    "	daddu $19, $2, $0\n"
    "	bnel $2, $0, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	jal peer_refresh_routes\n"
    "	daddu $4, $18, $0\n"
    "	bnel $2, $0, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	lw $5, 0x98($18)\n"
    "	blezl $5, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	jal peer_find_channel\n"
    "	daddu $4, $18, $0\n"
    "	beql $2, $0, .L00176834\n"
    "	lw $2, 0x48($18)\n"
    "	jal peer_tick_room\n"
    "	daddu $4, $2, $0\n"
    "	lw $2, 0x48($18)\n"
    ".L00176834:\n"
    "	beqz $2, .L0017684C\n"
    "	daddu $3, $0, $0\n"
    "	daddu $4, $18, $0\n"
    "	jal peer_poll_audio\n"
    "	daddu $5, $19, $0\n"
    "	daddu $3, $2, $0\n"
    ".L0017684C:\n"
    "	sltiu $2, $3, 0x1F41\n"
    "	beql $2, $0, .L00176870\n"
    "	lw $5, 0x98($18)\n"
    "	lw $2, 0x50($18)\n"
    "	beql $2, $0, .L00176870\n"
    "	lw $5, 0x98($18)\n"
    "	jal peer_send_image\n"
    "	daddu $4, $18, $0\n"
    "	lw $5, 0x98($18)\n"
    ".L00176870:\n"
    "	beqz $5, .L00176934\n"
    "	ld $16, 0x0($sp)\n"
    "	jal peer_find_channel\n"
    "	daddu $4, $18, $0\n"
    "	beql $2, $0, .L00176934\n"
    "	ld $16, 0x0($sp)\n"
    "	b .L00176918\n"
    "	lw $16, 0x6C($18)\n"
    ".L00176890:\n"
    "	jal peer_media_flags\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $18, $0\n"
    "	daddu $17, $2, $0\n"
    "	lui $2, (0x40000000 >> 16)\n"
    "	and $2, $17, $2\n"
    "	beqz $2, .L001768C4\n"
    "	daddu $5, $16, $0\n"
    "	jal peer_decode_image\n"
    "	nop\n"
    "	daddu $4, $16, $0\n"
    "	jal peer_unmark_media\n"
    "	lui $5, (0x40000000 >> 16)\n"
    ".L001768C4:\n"
    "	andi $2, $17, 0x3000\n"
    "	beqz $2, .L001768E0\n"
    "	daddu $5, $16, $0\n"
    "	jal peer_drain_audio\n"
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
    "	jal peer_unmark_media\n"
    "	addiu $5, $0, 0x4000\n"
    "	daddu $4, $16, $0\n"
    "	jal peer_mark_media\n"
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
    ".end peer_update\n"
);
#endif
/* localdecomp:end peer_update */
/* localdecomp:start peer_refresh_routes */
/* Both branches send the same probe. The retail sltiu count test survives GCC merging them. */
/* peer_refresh_routes: Probe unresolved addresses every 200 ticks and known routes every 1500.
 * Set flag 2 on peer once all routes resolve. Return 0. */
s32 peer_refresh_routes(PeerState *peer) {
    PeerEntry *entry = (PeerEntry *)peer->entries;
    s32 resolved = 0;
    s32 unresolved = 0;
    u32 now = peer_clock();
    u32 elapsed;

    for (entry = entry->next; entry != 0 && entry != (PeerEntry *)peer->record; entry = entry->next) {
        if (entry->state == 0) {
            unresolved = 1;
        } else {
            resolved = 1;
        }
        elapsed = now - entry->time;
        if ((entry->state && elapsed < 1500) || (!entry->state && elapsed < 200)) {
            continue;
        }
        /* Both retry branches send another probe. */
        if ((entry->state && (u32)entry->count < 30) || (!entry->state && (u32)entry->count < 100)) {
            peer_probe_route(peer, entry->id);
            entry->time = now;
            entry->count++;
        } else {
            peer_probe_route(peer, entry->id);
            entry->time = now;
            entry->count++;
        }
    }
    if (!(peer->flags & 2) && resolved && !unresolved) {
        peer->flags |= 2;
    }
    return 0;
}
/* localdecomp:end peer_refresh_routes */
/* localdecomp:start peer_create_channel */
typedef struct {
    u8 bytes[16];
} PeerChannelPacketHeader;

typedef struct {
    u16 recordSize;
    u16 index;
    u8 data[0x40];
} PeerChannelRecord;

extern void *peer_previous_room_link(void *);
extern u8 *peer_room_name(u8 *);
extern s32 func_001205B0(const char *, const char *);
extern void *peer_add_channel();
extern void peer_set_room_name(char *, const char *);
extern void peer_attach_member();
extern void peer_describe_room();
extern void peer_build_header(void *, u8 *, s32, s32);
extern s32 peer_broadcast(void *, u32, u8 *, const void *, u32);

/* peer_create_channel: Create a named channel on peer with mode and return its number in id.
 * Reject missing or duplicate names with 1. Otherwise return the announcement result. */
s32 peer_create_channel(PeerState *peer, u32 mode, s32 *id, char *name) {
    PeerChannelPacketHeader header;
    PeerChannelRecord info;
    void *link = peer->channels;
    LobbyNode *node;

    if (id == 0 || name == 0 || name[0] == 0) {
        return 1;
    }
    *id = 1;
    while (peer_find_channel((s32 *)peer, *id) != 0) {
        *id = *id + 1;
    }
    while ((link = peer_previous_room_link(link)) != 0 && link != peer->channels) {
        if (func_001205B0((char *)peer_room_name(link), name) == 0) {
            return 1;
        }
    }
    if (peer->current > 0) {
        peer_leave_channel(peer, peer->current);
        peer->current = 0;
    }
    link = peer_add_channel(peer, *id, mode);
    peer_set_room_name(link, name);
    node = peer_lookup_member(peer->entries, peer->localId);
    peer_attach_member(link, node);
    peer_describe_room(link, &info);
    peer_build_header(peer->channels, header.bytes, 6, sizeof(info));
    peer->current = info.index;
    peer_move_member(node, peer->current);
    return peer_broadcast(peer->channels, peer->localId, header.bytes, &info, sizeof(info));
}
/* localdecomp:end peer_create_channel */
/* localdecomp:start peer_dispatch_packet */
/* peer_dispatch_packet: Match length bytes in buffer to a sender by address and port on session.
 * Verify framing and route media or control messages. Return 0 for ignored packets, -1 for
 * invalid lengths or the handler result. */
s32 peer_dispatch_packet(PeerState *session, u32 address, u32 port, u8 *buffer, s32 length) {
    PeerHeader header;
    PeerEntry *peer;
    PeerEntry *start;
    PeerEntry *target;
    void *channel;
    u32 now;
    u32 senderId;
    s32 priorSender;

    now = peer_clock();
    if ((u32)length < 8) {
        return -1;
    }
    header = *(PeerHeader *)buffer;
    /* With the high bit set, the source ID can establish a new port mapping. */
    if (header.type & 0x80) {
        header.type &= 0x7F;
        __builtin_memcpy(buffer, &header, sizeof(header));
        peer = (PeerEntry *)peer_lookup_member(session->entries, header.id);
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
        start = (PeerEntry *)session->entries;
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
    senderId = peer->id;
    target = (PeerEntry *)peer_lookup_member(session->entries, header.id);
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
        /* Audio and image packets include four extra bytes. */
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
    if (header.id == session->localId) {
        return 0;
    }
    if (header.channel != 0) {
        if (header.channel != target->channel || header.channel != session->current) {
            peer_probe_route(session, target->id);
            target->time = now;
            target->count++;
            if (header.channel != session->current) {
                return 0;
            }
            peer_move_member((LobbyNode *)target, header.channel);
        }
    }
    channel = peer_find_channel((s32 *)session, header.channel);
    if (channel == 0) {
        return 0;
    }
    priorSender = peer_remember_sender(target, &header, senderId);
    if (priorSender != 0xFFFF && priorSender != senderId) {
        if (((PeerNotify *)session)->notify != 0) {
            peer_report_duplicate(session, header.channel, senderId, header.id);
        }
        return 0;
    }
    if (header.channel != 0) {
        if ((u8)(header.type - 0x20) < 4 || header.type == 0x2F) {
            return peer_receive_audio(channel, &header, peer, buffer, length);
        }
        if (header.type == 0x30) {
            return peer_receive_image(channel, &header, peer, buffer, length);
        }
    }
    return peer_receive_control(channel, &header, peer, buffer, length);
}
/* localdecomp:end peer_dispatch_packet */

extern LobbyNode *peer_lookup_member(LobbyNode *, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 peer_send_datagram(PeerState *, const void *, s32, u32, u32);
extern u32 peer_sent_bytes;
extern u32 peer_failed_send_bytes;

/* localdecomp:start peer_send_packet */
/* peer_send_packet: Prefix size bytes of data with the eight-byte header and send to id on
 * session. Return 0 or -1 for bad size, missing peer or failed send. */
s32 peer_send_packet(PeerState *session, u32 id, const void *header, const void *data, u32 size) {
    u8 buffer[0x500];
    LobbyNode *state;
    u32 length;
    s32 result = 0;

    state = peer_lookup_member(session->entries, id);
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

    /* Mode 0 tries both routes, 1 the alternate and 2 the primary. */
    if (state->payload.params.field04 && state->mode < 2) {
        if (!state->payload.params.field0C) {
            return -1;
        }
        if (length != peer_send_datagram(session, buffer, length, state->payload.params.field04, state->payload.params.field0C))
            result = -1;
    }
    if (state->payload.params.field00 && (state->mode == 2 || state->mode == 0)) {
        if (!state->payload.params.field08) {
            return -1;
        }
        if (length != peer_send_datagram(session, buffer, length, state->payload.params.field00, state->payload.params.field08))
            result = -1;
    }
    return result;
}
/* localdecomp:end peer_send_packet */

/* localdecomp:start peer_send_datagram */
/* peer_send_datagram: Send length bytes of data via connection to address and port. Count traffic
 * and return length or -1. */
s32 peer_send_datagram(PeerState *connection, const void *data, s32 length, u32 address, u32 port) {
    if (dme_transport_api->send(connection->handle, address, port, data, (u16)length)) {
        peer_failed_send_bytes += length;
        return -1;
    }
    peer_sent_bytes += length;
    return length;
}
/* localdecomp:end peer_send_datagram */

/* localdecomp:start peer_forward_packet */
/* peer_forward_packet: Send length bytes from data over the routes enabled on entry for session.
 * Return length or a send error. */
s32 peer_forward_packet(void *session, void *data, s32 length, LobbyNode *entry) {
    s32 result = length;
    u32 mode = entry->mode;
    s32 alternateResult;

    if (entry->payload.params.field00 && (mode == 2 || mode == 0)) {
        if (entry->payload.params.field08) {
            result = peer_send_datagram(session, data, length, entry->payload.params.field00, entry->payload.params.field08);
        } else {
            return -1;
        }
    }
    if (entry->payload.params.field04 && mode < 2) {
        if (!entry->payload.params.field0C) {
            return -1;
        }
        alternateResult = peer_send_datagram(session, data, length, entry->payload.params.field04, entry->payload.params.field0C);
        if (alternateResult != length)
            result = alternateResult;
    }
    return result;
}
/* localdecomp:end peer_forward_packet */

extern u32 peer_received_bytes;

/* localdecomp:start peer_read_datagram */
/* peer_read_datagram: Receive up to capacity bytes in buffer on session and report outAddress and
 * outPort. Return size, 0 when empty or filtered, or -1 on error. */
s32 peer_read_datagram(PeerState *session, void *buffer, s32 capacity, u32 *outAddress, u32 *outPort) {
    PeerReceiveInfo info;

    *outAddress = 0;
    *outPort = 0;
    info.size = 0;
    dme_transport_api->refresh(session->handle);
    dme_transport_api->getAddress(session->handle, 0, &info.address, &info.port);
    if (dme_transport_api->receive(session->handle, 0, buffer, capacity, &info.size)) {
        return -1;
    }
    if (info.size != 0) {
        if (session->port == *outPort) {
            if (info.address == dme_pack_ipv4(session->address)) {
                return 0;
            }
        }
        peer_received_bytes += info.size;
        *outAddress = info.address;
        *outPort = info.port;
    }
    return info.size;
}
/* localdecomp:end peer_read_datagram */

extern void *peer_allocate_room(void **, void *, void *, u32);

/* localdecomp:start peer_add_channel */
/* peer_add_channel: Create a channel for session using channelId and mode. Keep the first as the
 * list head and return the new entry. */
void * peer_add_channel(void **session, void *channelId, u32 mode) {
    void *entry = peer_allocate_room(session, session[25], channelId, mode);

    if (!session[25]) {
        session[25] = entry;
    }
    return entry;
}
/* localdecomp:end peer_add_channel */

extern void *peer_lookup_room(void *, s32);

/* localdecomp:start peer_find_channel */
/* peer_find_channel: Return the channel matching index in session or null. */
void *peer_find_channel(s32 *session, s32 index) {
    return peer_lookup_room((void *)session[25], index);
}
/* localdecomp:end peer_find_channel */

extern void peer_unlink_room(PeerLink *item);

/* localdecomp:start peer_detach_channel */
/* peer_detach_channel: Remove item from the channel ring of peer and return it for disposal. */
PeerLink *peer_detach_channel(PeerState *peer, PeerLink *item) {
    if (item) {
        if (item == peer->channels) {
            peer->channels = 0;
        } else {
            peer_unlink_room(item);
        }
    }
    return item;
}
/* localdecomp:end peer_detach_channel */

/* localdecomp:start peer_local_record */
/* peer_local_record: Return the local participant record of session. */
u32 peer_local_record(const u32 *session) {
    return session[26];
}
/* localdecomp:end peer_local_record */

/* localdecomp:start peer_entry_list */
/* peer_entry_list: Return the participant list of session. */
u32 peer_entry_list(const u32 *session) {
    return session[27];
}
/* localdecomp:end peer_entry_list */

/* localdecomp:start peer_find_member */
/* peer_find_member: Look up id in the participant list of session. Return its record or null. */
LobbyNode *peer_find_member(void **session, u32 id) {
    return peer_lookup_member(session[27], id);
}
/* localdecomp:end peer_find_member */

/* localdecomp:start peer_set_flags */
/* peer_set_flags: Enable the session flags selected by mask. */
void peer_set_flags(u32 *session, u32 mask) {
    session[28] |= mask;
}
/* localdecomp:end peer_set_flags */

/* localdecomp:start peer_clear_flags */
/* peer_clear_flags: Clear the session flags selected by mask. */
void peer_clear_flags(u32 *session, u32 mask) {
    session[28] &= ~mask;
}
/* localdecomp:end peer_clear_flags */

typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerImageHeader;

extern void *peer_image_channel(s32 *state);
extern s32 peer_room_id(void *p);
extern void peer_reset_image_sequence(u32 *state);
extern u32 peer_next_packet_sequence(u32 *state);
extern s32 peer_send_image_packet(PeerState *peer, u8 *data, s32 size);

/* localdecomp:start peer_decode_audio */
typedef struct PeerAudioReceiver {
    u8 pad00[0x4C];
    void (*deliver)(struct PeerAudioReceiver *peer, s32 id, s32 tag, void *data, s32 size);
} PeerAudioReceiver;

typedef struct {
    u8 pad00[0x34];
    s32 tag;
    u8 pad38[0x84C - 0x38];
    void *binding;
} PeerAudioSource;

extern u32 peer_get_media_pool(const u32 *state);
extern s32 peer_codec_type(void *p);
extern void peer_return_codec(u32 address, void *item);
extern void *peer_acquire_decoder(void *cache, s32 type);
extern s32 peer_decode_frames(void *binding, u8 *src, s32 srcLen, u8 *dst, s32 dstLen);
extern u32 peer_media_flags(const u32 *session);
extern void peer_unmark_media(u32 *session, u32 mask);

/* peer_decode_audio: Decode length bytes from data using codec id for packet on session. Deliver
 * output and return its byte count. A final empty call releases the binding. */
s32 peer_decode_audio(void *session, void *packet, s32 id, void *data, s32 length) {
    u8 buffer[0x800];
    PeerAudioReceiver *peer = session;
    PeerAudioSource *entry = packet;
    s32 received = 0;
    s32 decodedBytes = 0;
    void *binding;

    binding = entry->binding;
    if (binding != 0) {
        if (length != 0) {
            if (peer_codec_type(binding) != id) {
                peer_return_codec(peer_get_media_pool((u32 *)session), entry->binding);
                entry->binding = 0;
            }
        } else {
            id = peer_codec_type(binding);
        }
        binding = entry->binding;
    }
    if (binding == 0 && length != 0) {
        binding = peer_acquire_decoder((void *)peer_get_media_pool((u32 *)session), id);
        entry->binding = binding;
    }
    if (binding != 0) {
        received = peer_decode_frames(binding, data, length, buffer, sizeof(buffer));
    }
    if (received != 0) {
        decodedBytes = received;
        if (peer->deliver != 0) {
            peer->deliver(peer, id, entry->tag, buffer, decodedBytes);
        }
    } else if (length == 0) {
        if (peer_media_flags((u32 *)packet) & 0x1000) {
            peer_return_codec(peer_get_media_pool((u32 *)session), entry->binding);
            entry->binding = 0;
            peer_unmark_media((u32 *)packet, 0x1000);
            if (peer->deliver != 0) {
                peer->deliver(peer, id, entry->tag, buffer, 0);
            }
        }
    }
    return decodedBytes;
}
/* localdecomp:end peer_decode_audio */
/* localdecomp:start peer_send_audio */
typedef struct {
    u8 type;
    u8 flags;
    u16 size;
    u16 source;
    u16 sequence;
} PeerAudioHeader;

typedef struct {
    u8 pad00[0x5C];
    u32 owner;
    LobbyNode *stream;
    u8 pad64[0x78 - 0x64];
    u32 localId;
    u8 pad7c[0x90 - 0x7C];
    s32 type;
} PeerAudioSendState;

extern s32 peer_room_member_count(u8 *record);
extern void *peer_acquire_encoder(void *pool, s32 type, s32 size);
extern void peer_reset_audio_sequence(u32 *state);
extern s32 peer_coded_frame_size(void *p);
extern s32 peer_encode_audio(void *stream, u8 *in, s32 inLen, u8 *out, s32 outLen);
extern PeerRoom *peer_audio_channel(PeerState *ctx);

/* peer_send_audio: Encode data of the given type for peer. A size of -1 drains queued input and
 * zero closes the stream. Return encoded bytes. */
s32 peer_send_audio(PeerState *peer, s32 type, void *data, s32 size) {
    PeerAudioSendState *session = (PeerAudioSendState *)peer;
    PeerAudioHeader header;
    u8 buffer[0x1E0];
    void *channel;
    LobbyNode *stream;
    s32 total = 0;
    s32 capacity;
    s32 encodedBytes;
    u16 sequence;

    channel = peer_audio_channel(peer);
    if (channel == 0) {
        return 0;
    }
    stream = session->stream;
    if (size != 0) {
        if (session->type != type) {
            if (stream != 0) {
                peer_return_codec(session->owner, stream);
                session->stream = 0;
                stream = 0;
            }
            session->type = 0;
        }
        if (stream == 0) {
            session->stream = peer_acquire_encoder((void *)session->owner, type, peer_room_member_count((u8 *)channel));
            if (session->stream == 0) {
                session->type = 0;
                return 0;
            }
            session->type = type;
            peer_reset_audio_sequence((u32 *)peer);
            stream = session->stream;
        }
    }
    capacity = 0x88;
    if (stream != 0) {
        capacity = peer_coded_frame_size(stream) * 4;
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
    /* Set the source discovery bit on outgoing audio. */
    header.type |= 0x80;
    header.source = session->localId;
    header.flags = peer_room_id(channel);
    if (size == 0) {
        header.sequence = peer_next_packet_sequence((u32 *)peer);
        header.size = 0;
        peer_broadcast(channel, session->localId, (u8 *)&header, buffer, 0);
        if (session->stream != 0) {
            peer_return_codec(session->owner, session->stream);
            session->stream = 0;
        }
        session->type = 0;
        return 0;
    }
    if (size == -1) {
        size = 0;
    }
    while (1) {
        encodedBytes = peer_encode_audio(session->stream, data, size, buffer, capacity);
        size = 0;
        if (encodedBytes <= 0) {
            return total;
        }
        total += encodedBytes;
        sequence = peer_next_packet_sequence((u32 *)peer);
        header.size = encodedBytes;
        header.sequence = sequence;
        peer_broadcast(channel, session->localId, (u8 *)&header, buffer, header.size);
    }
}
/* localdecomp:end peer_send_audio */
/* localdecomp:start peer_send_image_packet */
/* peer_send_image_packet: Send size bytes of image data on the current channel of peer. Return
 * size or 0 without a channel. Zero size resets image numbering. */
s32 peer_send_image_packet(PeerState *peer, u8 *data, s32 size) {
    PeerImageHeader header;
    void *channel;
    u32 type = 0xB0;

    channel = peer_image_channel((s32 *)peer);
    if (channel == 0) {
        return 0;
    }
    header.type = type;
    header.source = peer->localId;
    header.flags = peer_room_id(channel);
    header.size = size;
    header.sequence = peer_next_packet_sequence((u32 *)peer);
    peer_broadcast(channel, peer->localId, (u8 *)&header, data, header.size);
    if (size == 0) {
        peer_reset_image_sequence((u32 *)peer);
    }
    return size;
}
/* localdecomp:end peer_send_image_packet */
