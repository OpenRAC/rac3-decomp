#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct {
    u8 pad[0x30];
    s32 capacity;
} RingRpcClient;
extern s32 ring_rpc_call(RingRpcClient *, s32, s32, void *, s32, void *, s32, void (*)(void *), void *);
extern s32 ring_rpc_bind();
extern void ring_rpc_initialize(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start ring_rpc_initialize */
typedef struct {
    s32 sequence;
    void *packets;
    s32 capacity;
    s32 reserved0C;
    s32 reserved10;
} RingPoolState;

extern s32 ring_rpc_initialized;
extern RingPoolState ring_rpc_packet_pool;
extern u8 ring_rpc_packets[];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void sif_register_handler();
extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);
extern s32 sif_read_soft_register(s32);
extern void iop_register_reset_event();
extern void ring_rpc_handle_reply();
extern void ring_rpc_reset(s32 mode);

/* ring_rpc_initialize: Set up the uncached packet pool once. Register reply handler 0x18 and send
 * request 1. Wait for service readiness before installing reset handler 0x14. The mode argument
 * is unused. */
void ring_rpc_initialize(s32 mode) {
    s32 *packet;

    if (ring_rpc_initialized != 0) {
        return;
    }
    ring_rpc_initialized = 1;
    func_0012CD60();
    /* Use the uncached alias for the 32 shared packets. */
    ring_rpc_packet_pool.packets = (void *)((u32)ring_rpc_packets | 0x20000000);
    ring_rpc_packet_pool.capacity = 32;
    ring_rpc_packet_pool.sequence = 1;
    ring_rpc_packet_pool.reserved0C = 0;
    ring_rpc_packet_pool.reserved10 = 0;
    sif_register_handler(0x80000018, ring_rpc_handle_reply, &ring_rpc_packet_pool);
    func_0012CDB0();
    packet = (s32 *)(ring_rpc_packets + 64);
    packet[4] = 1;
    packet[5] = 1;
    sif_send_command(0x80000001, (s32)packet, 24, 0, 0, 0);
    while (sif_read_soft_register(1) == 0) {
    }
    iop_register_reset_event(0x80000014, ring_rpc_reset, 0);
}
/* localdecomp:end ring_rpc_initialize */

extern s32 ring_rpc_initialized;
extern s32 sif_write_soft_register(s32, s32);
extern s32 ring_rpc_initialized;
extern void sif_remove_handler(u32);
extern void iop_remove_reset_event(u32);

/* localdecomp:start ring_rpc_reset */
/* ring_rpc_reset: Clear the initialization flag and service readiness on reset mode 1. */
void ring_rpc_reset(s32 mode) {
    if (mode == 1) {
        ring_rpc_initialized = 0;
        sif_write_soft_register(1, 0);
    }
}
/* localdecomp:end ring_rpc_reset */

/* localdecomp:start ring_rpc_shutdown */
/* ring_rpc_shutdown: Clear the initialization flag and remove the reply and reset handlers. */
void ring_rpc_shutdown(void) {
    ring_rpc_initialized = 0;
    sif_remove_handler(0x80000018);
    iop_remove_reset_event(0x80000014);
}
/* localdecomp:end ring_rpc_shutdown */

/* localdecomp:start ring_rpc_allocate_packet */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
typedef struct {
    u8 pad0[0x10];
    u32 flags;
    void *self;
    s32 requestId;
    u8 pad1C[0x40 - 0x1C];
} RingPacketSlot;
typedef struct {
    s32 sequence;
    RingPacketSlot *packets;
    s32 capacity;
} RingPacketPool;
/* ring_rpc_allocate_packet: Reserve the first free slot in pool and stamp it with a request ID.
 * Return the packet or null if all slots are busy. */
RingPacketSlot *ring_rpc_allocate_packet(RingPacketPool *pool) {
    RingPacketSlot *packet;
    s32 slot;
    s32 capacity;
    s32 id;
    s32 unused;
    func_0012CD60();
    capacity = pool->capacity;
    packet = pool->packets;
    for (slot = 0; slot < capacity; slot++, packet++) {
        if (packet->flags & 1) {
            continue;
        }
        /* The high half identifies the slot. Bit 0 reserves it until completion. */
        packet->flags = (slot << 16) | 5;
        if (++pool->sequence == 1) {
            pool->sequence++;
            id = 1;
        } else {
            id = pool->sequence;
        }
        packet->self = packet;
        packet->requestId = id;
        func_0012CDB0();
        return packet;
    }
    func_0012CDB0();
    return 0;
}
/* localdecomp:end ring_rpc_allocate_packet */

/* localdecomp:start ring_rpc_release_packet */
typedef struct { u8 pad[0x10]; u32 flags; s32 self; s32 requestId; } RingPacketHeader;
/* ring_rpc_release_packet: Clear the request ID and busy bit so packet can be reused. */
void ring_rpc_release_packet(RingPacketHeader *packet) {
    packet->requestId = 0;
    packet->flags &= ~1;
}
/* localdecomp:end ring_rpc_release_packet */

/* localdecomp:start ring_rpc_handle_reply */
#include "cpu.h"

typedef struct {
    s32 packet;
    u8 pad4[4];
    s32 replySemaphore;
    u8 padC[8];
    s32 destination;
    void *gp;
    void (*callback)(void *);
    void *context;
    s32 server;
    s32 lock;
    s32 closeResult;
} RingReplyClient;

typedef struct {
    u8 pad0[0x1C];
    RingReplyClient *client;
    u32 command;
    s32 value;
    s32 destination;
} RingReply;

extern void func_00126290(s32);
extern void ring_rpc_release_packet(RingPacketHeader *);

/* ring_rpc_handle_reply: Route reply by command. Complete the call or update the binding, wake
 * waiters and release the client's packet. */
void ring_rpc_handle_reply(RingReply *reply) {
    RingReplyClient *client;
    RingReplyClient *owner;

    switch (reply->command) {
    /* Run the callback with the caller's global pointer. */
    case 0x8000001A:
        client = reply->client;
        if (client->callback != 0) {
            void *savedGp = CpuSwapGp(client->gp);
            client->callback(client->context);
            CpuSwapGp(savedGp);
        }
        func_00126290(client->lock);
        break;
    /* The bind reply supplies the server and DMA destination. */
    case 0x80000019:
        client = reply->client;
        client->server = reply->value;
        client->destination = reply->destination;
        func_00126290(client->lock);
        break;
    case 0x8000001C:
        break;
    case 0x8000001D:
        client = reply->client;
        client->closeResult = reply->value;
        func_00126290(client->lock);
        break;
    }
    owner = reply->client;
    if (owner->replySemaphore >= 0) {
        func_00126290(owner->replySemaphore);
    }
    ring_rpc_release_packet(owner->packet);
    owner->packet = 0;
}
/* localdecomp:end ring_rpc_handle_reply */
LINKER_REMNANT("asm/mp_core/remnants", func_00192788);
/* localdecomp:start ring_rpc_bind */
typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    void *option;
} RingLockConfig;

typedef struct {
    u8 pad0[0x14];
    void *self;
    s32 requestId;
    void *client;
    s32 service;
    s32 capacity;
    s32 optionA;
    s32 optionB;
} RingBindPacket;

typedef struct {
    RingBindPacket *volatile packet;
    volatile s32 id;
    volatile s32 replySemaphore;
    u8 padC[4];
    s32 service;
    u8 pad14[0x10];
    volatile s32 server;
    volatile s32 lock;
    u8 pad2C[4];
    s32 capacity;
    s32 optionA;
    s32 optionB;
} RingBindClient;

extern char ring_rpc_mode_error_text[];
extern char ring_rpc_lock_name[];
extern char ring_rpc_bind_semaphore_name[];
extern u8 ring_rpc_packet_pool_00192668[];
extern void func_00128BF0(const char *, ...);
extern s32 func_00126260(void *);
extern s32 func_001262A0(s32);
extern s32 func_00126270(s32);
extern RingPacketSlot *ring_rpc_allocate_packet(RingPacketPool *);
extern void ring_rpc_release_packet(RingPacketHeader *);
extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);

/* ring_rpc_bind: Bind client to service with capacity and two service options. Only mode zero is
 * supported. Return 0 after the reply or a negative setup error. The caller checks the server
 * field. */
s32 ring_rpc_bind(RingBindClient *client, s32 service, s32 mode, s32 capacity, s32 optionA, s32 optionB) {
    RingLockConfig config;
    RingBindPacket *bindPacket;
    s32 replySemaphore;

    if (mode != 0) {
        func_00128BF0(ring_rpc_mode_error_text);
        return -1;
    }
    config.init_count = 1;
    config.option = ring_rpc_lock_name;
    config.max_count = 1;
    client->lock = func_00126260(&config);
    if (client->lock < 0) {
        return -3;
    }
    func_001262A0(client->lock);
    client->service = service;
    client->server = 0;
    client->capacity = capacity;
    client->optionA = optionA;
    client->optionB = optionB;
    bindPacket = ring_rpc_allocate_packet(ring_rpc_packet_pool_00192668);
    if (bindPacket == 0) {
        func_00126270(client->lock);
        return -1;
    }
    client->packet = bindPacket;
    client->id = bindPacket->requestId;
    bindPacket->service = service;
    bindPacket->capacity = capacity;
    bindPacket->optionA = optionA;
    bindPacket->optionB = optionB;
    bindPacket->self = bindPacket;
    bindPacket->client = (void *)client;
    config.max_count = 1;
    config.option = ring_rpc_bind_semaphore_name;
    config.init_count = 0;
    client->replySemaphore = func_00126260(&config);
    replySemaphore = client->replySemaphore;
    if (replySemaphore < 0) {
        ring_rpc_release_packet((s32)bindPacket);
        func_00126270(client->lock);
        return -3;
    }
    if (sif_send_command(0x80000019, (s32)bindPacket, 0x40, 0, 0, 0) == 0) {
        ring_rpc_release_packet((s32)bindPacket);
        func_00126270(replySemaphore);
        func_00126270(client->lock);
        return -2;
    }
    func_001262A0(replySemaphore);
    func_00126270(replySemaphore);
    /* A missing server leaves the caller free to retry with a new lock. */
    if (client->server == 0) {
        func_00126270(client->lock);
    }
    return 0;
}
/* localdecomp:end ring_rpc_bind */
/* localdecomp:start ring_rpc_unbind */
typedef struct {
    u8 pad0[0x14];
    s32 self;
    volatile s32 requestId;
    s32 client;
    s32 service;
    s32 server;
} RingClosePacket;

typedef struct {
    void *packet;
    s32 id;
    volatile s32 replySemaphore;
    u8 padC[4];
    s32 service;
    u8 pad14[0x10];
    s32 server;
    s32 lock;
    volatile s32 result;
} RingCloseClient;

typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    u32 option;
} RingReplyConfig;

extern char ring_rpc_close_semaphore_name[];

/* ring_rpc_unbind: Send the service and server of client in command 0x1D with a fresh reply
 * semaphore. Require mode zero. Return the reply or a negative error. A result of 1 deletes the
 * client lock. */
s32 ring_rpc_unbind(RingCloseClient *client, s32 mode) {
    RingReplyConfig config;
    RingClosePacket *closePacket;
    s32 replySemaphore;

    if (mode != 0) {
        func_00128BF0(ring_rpc_mode_error_text);
        return -1;
    }
    /* a volatile read here (the load stays out of the call's delay slot), a plain one below */
    func_001262A0(*(volatile s32 *)&client->lock);
    closePacket = (RingClosePacket *)ring_rpc_allocate_packet(ring_rpc_packet_pool_00192668);
    if (closePacket == 0) {
        return -1;
    }
    client->packet = closePacket;
    client->id = closePacket->requestId;
    closePacket->self = (s32)closePacket;
    closePacket->service = client->service;
    closePacket->client = (s32)client;
    closePacket->server = client->server;
    config.option = (u32)ring_rpc_close_semaphore_name;
    config.init_count = 0;
    config.max_count = 1;
    client->replySemaphore = func_00126260(&config);
    replySemaphore = client->replySemaphore;
    if (replySemaphore < 0) {
        ring_rpc_release_packet((s32)closePacket);
        return -3;
    }
    if (sif_send_command(0x8000001D, (s32)closePacket, 0x40, 0, 0, 0) == 0) {
        ring_rpc_release_packet((s32)closePacket);
        func_00126270(replySemaphore);
        return -2;
    }
    func_001262A0(replySemaphore);
    func_00126270(replySemaphore);
    if (client->result == 1) {
        func_00126270(client->lock);
    }
    return client->result;
}
/* localdecomp:end ring_rpc_unbind */
/* localdecomp:start ring_rpc_call */
typedef struct {
    s32 packet;
    s32 id;
    s32 replySemaphore;
    u8 padC[8];
    s32 destination;
    s32 gp;
    s32 callback;
    void *context;
    s32 server;
    s32 lock;
} RingCallClient;

typedef struct {
    u8 pad0[0x14];
    s32 self;
    s32 requestId;
    s32 client;
    s32 procedure;
    s32 sendBytes;
    s32 replyBuffer;
    s32 replyBytes;
    s32 requestReply;
    s32 server;
} RingCallPacket;

extern char ring_rpc_send_alignment_text[];
extern char ring_rpc_alignment_context[];
extern char ring_rpc_receive_alignment_text[];
extern char ring_rpc_call_semaphore_name[];
extern void func_001293E0(void *, s32);

/* ring_rpc_call: Run procedure on client using sendBytes from send and replyBytes at recv. Save
 * callback end and its context. Return 0 or a negative error. Only mode zero passes validation. */
s32 ring_rpc_call(RingRpcClient *client, s32 procedure, s32 mode, void *send, s32 sendBytes, void *recv, s32 replyBytes,
                  void (*end)(void *), void *context) {
    RingCallClient *state = (RingCallClient *)client;
    RingLockConfig config;
    RingCallPacket *callPacket;
    s32 replySemaphore;

    if (mode != 0) {
        func_00128BF0(ring_rpc_mode_error_text);
        return -1;
    }
    func_001262A0(state->lock);
    /* Both DMA buffers must be aligned to 64 bytes. */
    if ((u32)send & 0x3F) {
        func_00128BF0(ring_rpc_send_alignment_text, ring_rpc_alignment_context, send);
        return -1;
    }
    if ((u32)recv & 0x3F) {
        func_00128BF0(ring_rpc_receive_alignment_text, ring_rpc_alignment_context, recv);
        return -1;
    }
    callPacket = (RingCallPacket *)ring_rpc_allocate_packet(ring_rpc_packet_pool_00192668);
    if (callPacket == 0) {
        return -1;
    }
    state->context = context;
    state->id = callPacket->requestId;
    state->packet = (s32)callPacket;
    state->callback = (s32)end;
    state->gp = (s32)CpuGetGp();
    callPacket->procedure = procedure;
    callPacket->self = (s32)callPacket;
    callPacket->sendBytes = sendBytes;
    callPacket->replyBuffer = (s32)recv;
    callPacket->replyBytes = replyBytes;
    callPacket->client = (s32)state;
    callPacket->server = state->server;
    if (send == recv) {
        func_001293E0(send, sendBytes < replyBytes ? replyBytes : sendBytes);
    } else {
        if (sendBytes > 0) {
            func_001293E0(send, sendBytes);
        }
        if (replyBytes > 0) {
            func_001293E0(recv, replyBytes);
        }
    }
    /* The earlier mode check makes this asynchronous path unreachable. */
    if (mode & 1) {
        if (end == 0) {
            callPacket->requestReply = 0;
        } else {
            callPacket->requestReply = 1;
        }
        state->replySemaphore = -1;
        if (sif_send_command(0x8000001A, (s32)callPacket, 0x40, (s32)send, state->destination, sendBytes) == 0) {
            ring_rpc_release_packet((s32)callPacket);
            return -2;
        }
        return 0;
    }
    config.init_count = 0;
    config.option = ring_rpc_call_semaphore_name;
    config.max_count = 1;
    replySemaphore = func_00126260(&config);
    state->replySemaphore = replySemaphore;
    if (replySemaphore < 0) {
        ring_rpc_release_packet((s32)callPacket);
        return -3;
    }
    callPacket->requestReply = 1;
    if (sif_send_command(0x8000001A, (s32)callPacket, 0x40, (s32)send, state->destination, sendBytes) == 0) {
        ring_rpc_release_packet((s32)callPacket);
        func_00126270(replySemaphore);
        return -2;
    }
    func_001262A0(replySemaphore);
    func_00126270(replySemaphore);
    return 0;
}
/* localdecomp:end ring_rpc_call */
TEXT_PADDING(2);
/* mp_program_entry: Multiplayer program entry at 0x192D18 according to docs/build/targets.md. The
 * assembly marker gives no C calling convention. */
ASM_FUNC("asm/mp_core/handwritten", func_00192D18);
