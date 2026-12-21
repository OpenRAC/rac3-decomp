#include "common.h"
#include "cpu.h"
#include "structs/mp_sif_rpc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
extern u32 func_00126670();
/* --- end of declarations from other files --- */

extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);
extern s32 func_00126660(s32, s32);

/* localdecomp:start sce_sif_init_rpc */
typedef struct {
    s32 nextId;
    void *packets;
    s32 packetCount;
    s32 reserved0C;
    s32 reserved10;
    void *replies;
    s32 replyCount;
    void *clients;
    s32 clientCount;
    s32 replyIndex;
} SifRpcData;
extern s32 mp_rpc_initialized[];
extern u8 mp_rpc_packets[];
extern u8 mp_rpc_replies[];
extern u8 mp_rpc_clients[];
extern SifRpcData mp_rpc_state;

/* sce_sif_init_rpc: Set up the SIF RPC packet pools, install four system command handlers and
 * wait for the IOP handshake. Ignore mode and subsequent calls. */
void sce_sif_init_rpc(s32 unusedMode) {
    extern s32 func_0012CD60(void);
    extern s32 func_0012CDB0(void);
    extern void sif_init_commands(void);
    extern void sif_register_handler();
    extern s32 sif_read_soft_register(s32);
    extern void rpc_complete();
    extern void rpc_handle_bind();
    extern void rpc_enqueue_call();
    extern void rpc_handle_data_request();
    s32 *packet;

    func_0012CD60();
    if (mp_rpc_initialized[0]) {
        func_0012CDB0();
        return;
    }
    mp_rpc_initialized[0] = 1;
    func_0012CDB0();
    sif_init_commands();
    func_0012CD60();
    mp_rpc_state.packets = (void *)((u32)mp_rpc_packets | 0x20000000);
    mp_rpc_state.packetCount = 32;
    mp_rpc_state.reserved0C = 0;
    mp_rpc_state.reserved10 = 0;
    mp_rpc_state.replies = (void *)((u32)mp_rpc_replies | 0x20000000);
    mp_rpc_state.replyCount = 32;
    mp_rpc_state.clients = (void *)((u32)mp_rpc_clients | 0x20000000);
    mp_rpc_state.clientCount = 32;
    mp_rpc_state.replyIndex = 0;
    mp_rpc_state.nextId = 1;
    /* Install handlers for completion, bind, call and data transfer, in that order. */
    sif_register_handler(0x80000008, rpc_complete, &mp_rpc_state);
    sif_register_handler(0x80000009, rpc_handle_bind, &mp_rpc_state);
    sif_register_handler(0x8000000A, rpc_enqueue_call, &mp_rpc_state);
    sif_register_handler(0x8000000C, rpc_handle_data_request, &mp_rpc_state);
    func_0012CDB0();
    if (func_00126670(0x80000002)) {
        return;
    }
    packet = (s32 *)(mp_rpc_packets + 64);
    packet[3] = 1;
    sif_send_command(0x80000002, (s32)packet, 16, 0, 0, 0);
    while (sif_read_soft_register(0) == 0) {
    }
    func_00126660(0x80000002, 1);
}
/* localdecomp:end sce_sif_init_rpc */

/* localdecomp:start sif_exit_rpc */
extern void sif_exit_commands(void);
extern s32 mp_rpc_initialized[];
/* sif_exit_rpc: Stop the SIF command layer and clear the RPC startup flag for an IOP restart. */
void sif_exit_rpc(void) {
    sif_exit_commands();
    mp_rpc_initialized[0] = 0;
}
/* localdecomp:end sif_exit_rpc */

/* localdecomp:start rpc_allocate_packet */
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_0012CD60();
extern s32 func_0012CDB0();
typedef struct {
    u8 pad0[0x10];
    u32 flags;
    void *self;
    s32 serial;
    u8 pad1C[0x40 - 0x1C];
} RpcPacket_001221B0;
typedef struct {
    s32 nextId;
    RpcPacket_001221B0 *packets;
    s32 capacity;
} RequestPool_001221B0;
/* rpc_allocate_packet: Reserve a free packet in pool with interrupts disabled. Record the
 * slot index and a new request serial. Return the packet or null if full. */
RpcPacket_001221B0 *rpc_allocate_packet(RequestPool_001221B0 *pool) {
    RpcPacket_001221B0 *packet;
    s32 index;
    s32 capacity;
    s32 serial;
    s32 unused;
    func_0012CD60();
    capacity = pool->capacity;
    packet = pool->packets;
    for (index = 0; index < capacity; index++, packet++) {
        if (packet->flags & 1) {
            continue;
        }
        /* Bit zero reserves the packet. Bit two selects indexed replies. The upper half holds
         * the slot. */
        packet->flags = (index << 16) | 5;
        if (++pool->nextId == 1) {
            pool->nextId++;
            serial = 1;
        } else {
            serial = pool->nextId;
        }
        packet->self = packet;
        packet->serial = serial;
        func_0012CDB0();
        return packet;
    }
    func_0012CDB0();
    return 0;
}
/* localdecomp:end rpc_allocate_packet */

/* localdecomp:start rpc_release_packet */
typedef struct { u8 pad[0x10]; u32 flags; s32 self; s32 serial; } PacketHeader_00129658;
/* rpc_release_packet: Clear the serial and allocation bit so packet can be reused. */
void rpc_release_packet(PacketHeader_00129658 *packet) {
    packet->serial = 0;
    packet->flags &= ~1;
}
/* localdecomp:end rpc_release_packet */

/* localdecomp:start rpc_next_reply */
/* Ported from rac4-decomp/src/core/0012A020.c. */
/* rpc_next_reply: Return the next 64 byte reply address from pool and advance its circular
 * index. */
s32 rpc_next_reply(ReplyPool_122278 *pool) {
    s32 index = pool->nextReply % pool->capacity;
    s32 address = pool->replies + (index << 6);
    pool->nextReply = index + 1;
    return address;
}
/* localdecomp:end rpc_next_reply */

/* localdecomp:start rpc_client_reply */
/* rpc_client_reply: Return the client reply address for index in pool. Fall back to the
 * circular reply pool for an invalid index. */
s32 rpc_client_reply(ClientPool_1222A8 *pool, s32 index) {
    if (index < 0 || index >= pool->clientCount) {
        return rpc_next_reply((ReplyPool_122278 *)pool);
    }
    return (s32)(pool->clients + (index << 6));
}
/* localdecomp:end rpc_client_reply */

/* localdecomp:start rpc_complete */

#include "cpu.h"
typedef struct {
    PacketHeader_00129658 *packet;
    s32 serial;
    s32 semaphore;
    u8 padC[8];
    s32 buffer;
    s32 globalPointer;
    s32 (*callback)(s32);
    s32 argument;
    s32 server;
} RpcClient_1222E8;
typedef struct {
    u8 pad[0x1C];
    RpcClient_1222E8 *client;
    u32 command;
    s32 server;
    s32 buffer;
} Completion_1222E8;
extern void func_00126290(s32);
/* rpc_complete: Finish the request described by reply. Install the server binding or run the
 * call callback with its saved global pointer, wake any waiter and release the packet. */
void rpc_complete(Completion_1222E8 *reply) {
    RpcClient_1222E8 *client;
    switch (reply->command) {
    case 0x8000000B:
    case 0x8000000C:
        break;
    case 0x8000000A:
        client = reply->client;
        if (client->callback != 0) {
            void *previousGp = CpuSwapGp((void *)client->globalPointer);
            client->callback(client->argument);
            CpuSwapGp(previousGp);
        }
        break;
    case 0x80000009:
        reply->client->server = reply->server;
        reply->client->buffer = reply->buffer;
        break;
    }
    client = reply->client;
    if (client->semaphore >= 0) {
        func_00126290(client->semaphore);
    }
    rpc_release_packet(client->packet);
    client->packet = 0;
}
/* localdecomp:end rpc_complete */

/* localdecomp:start rpc_retry_data_reply */
#include "cpu.h"
typedef struct { u8 pad[0x24]; s32 source; s32 destination; s32 bytes; } DataReply_1223B8;
extern s32 sif_send_command_interrupt(s32, s32, s32, s32, s32, s32);
/* rpc_retry_data_reply: Retry sending reply and its attached data from an alarm callback.
 * Ignore the first three arguments. Return zero on submission or 0x800 ticks to retry. */
s32 rpc_retry_data_reply(s32 unusedId, s32 unusedTime, s32 unusedState, DataReply_1223B8 *reply) {
    s32 delay;
    if (sif_send_command_interrupt(0x80000008, (s32)reply, 0x40, reply->source, reply->destination, reply->bytes) != 0) {
        delay = 0;
    } else {
        delay = 0x800;
    }
    return delay;
}
/* localdecomp:end rpc_retry_data_reply */

/* localdecomp:start rpc_handle_data_request */
typedef struct {
    u8 pad0[0x10];
    u32 flags;
    int packet;
    int serial;
    int client;
    int source;
    int destination;
    int bytes;
} DataRequest_1223F8;
typedef struct {
    u8 pad0[0x14];
    int packet;
    int serial;
    int client;
    int command;
    int source;
    int destination;
    int bytes;
} DataReply_1223F8;
s32 rpc_next_reply(ReplyPool_122278 *p);
s32 rpc_client_reply(ClientPool_1222A8 *p, s32 i);
s32 sif_send_command_interrupt(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void alarm_schedule_interrupt_001298A0();
extern int rpc_retry_data_reply();

/* rpc_handle_data_request: Select a reply from pool, echo the client and transfer the
 * requested data. Schedule an alarm if the DMA queue rejects the reply. */
void rpc_handle_data_request(DataRequest_1223F8 *request, void *pool)
{
    DataReply_1223F8 *reply;
    int packetAddress;

    if (request->flags & 4) {
        reply = (DataReply_1223F8 *)rpc_client_reply(pool, request->flags >> 16);
    } else {
        reply = (DataReply_1223F8 *)rpc_next_reply(pool);
    }
    packetAddress = request->packet;
    reply->client = request->client;
    reply->packet = packetAddress;
    reply->command = 0x8000000C;
    reply->source = request->source;
    reply->destination = request->destination;
    reply->bytes = request->bytes;
    if (sif_send_command_interrupt(0x80000008, (s32)reply, 0x40, request->source, request->destination, request->bytes) == 0) {
        alarm_schedule_interrupt_001298A0(0x800, rpc_retry_data_reply, reply);
    }
}
/* localdecomp:end rpc_handle_data_request */

typedef struct DataPacket_129970 {
    u8 pad0[0x14];
    struct DataPacket_129970 *self;
    s32 serial;
    void *client;
    s32 source;
    s32 destination;
    s32 bytes;
} DataPacket_129970;

typedef struct {
    DataPacket_129970 *packet;
    s32 serial;
    s32 semaphore;
} DataTransfer_129970;

typedef struct {
    s32 count;
    s32 maximum;
    s32 initial;
    s32 waiters;
    u32 attributes;
    void *option;
} SemaphoreParams_129970;

extern u8 mp_rpc_state_00129970[];
extern char mp_rpc_data_sema_option[];
extern RpcPacket_001221B0 *rpc_allocate_packet(RequestPool_001221B0 *);
extern void rpc_release_packet();
extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);
extern s32 func_00126260();
extern s32 func_00126270();
extern s32 func_001262A0(s32);

/* localdecomp:start rpc_get_other_data */
/* rpc_get_other_data: Request bytes from remote source to local destination and track the
 * packet in transfer. Mode bit zero skips waiting. Return zero or -1 for no packet, -2 for
 * send failure or -3 for no semaphore. */
s32 rpc_get_other_data(DataTransfer_129970 *transfer, s32 source, s32 destination, s32 bytes, u32 mode) {
    DataPacket_129970 *packet;
    SemaphoreParams_129970 semaphore;

    packet = rpc_allocate_packet(mp_rpc_state_00129970);
    if (packet == 0) {
        return -1;
    }
    transfer->packet = packet;
    transfer->serial = packet->serial;
    packet->source = source;
    packet->destination = destination;
    packet->bytes = bytes;
    packet->self = packet;
    packet->client = transfer;
    if (!(mode & 1)) {
        semaphore.maximum = 1;
        semaphore.option = mp_rpc_data_sema_option;
        semaphore.initial = 0;
        if ((transfer->semaphore = func_00126260(&semaphore)) < 0) {
            rpc_release_packet(packet);
            return -3;
        }
        if (sif_send_command(0x8000000C, (s32)packet, 0x40, 0, 0, 0) == 0) {
            rpc_release_packet(packet);
            func_00126270(transfer->semaphore);
            return -2;
        }
        func_001262A0(transfer->semaphore);
        func_00126270(transfer->semaphore);
    } else {
        transfer->semaphore = -1;
        if (sif_send_command(0x8000000C, (s32)packet, 0x40, 0, 0, 0) == 0) {
            rpc_release_packet(packet);
            return -2;
        }
    }
    return 0;
}
/* localdecomp:end rpc_get_other_data */

/* localdecomp:start rpc_find_server */
/* rpc_find_server: Search the server queues in state and return the server registered for
 * service or null. */
RpcServer_1224D0 *rpc_find_server(s32 service, RpcRegistry_1224D0 *state) {
    ServerQueue_1224D0 *queue;
    RpcServer_1224D0 *server;
    for (queue = state->queues; queue != 0; queue = queue->nextQueue) {
        for (server = queue->servers; server != 0; server = server->next) {
            if (server->service == service) {
                return server;
            }
        }
    }
    return 0;
}
/* localdecomp:end rpc_find_server */

/* localdecomp:start rpc_retry_bind_reply */
extern s32 sif_send_command_interrupt(s32, s32, s32, s32, s32, s32);
/* rpc_retry_bind_reply: Resubmit the bind reply from an alarm, ignoring the first three
 * arguments. Return zero on success or 0x800 ticks to try again. */
s32 rpc_retry_bind_reply(s32 unusedId, s32 unusedTime, s32 unusedState, s32 reply) {
    s32 delay;
    if (sif_send_command_interrupt(0x80000008, reply, 0x40, 0, 0, 0) != 0) {
        delay = 0;
    } else {
        delay = 0x800;
    }
    return delay;
}
/* localdecomp:end rpc_retry_bind_reply */

/* localdecomp:start rpc_handle_bind */
extern s32 sif_send_command_interrupt(s32, s32, s32, s32, s32, s32);
s32 sif_send_command_interrupt(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
/* libkernl: SIF RPC bind request handler (answers with the service found); 2.9-ee-991111 */
typedef struct { u8 pad[0x14]; s32 packet; u8 pad18[4]; s32 client; s32 service; } BindRequest_122560;
typedef struct { u8 pad[0x14]; s32 packet; u8 pad18[4]; s32 client; s32 command; s32 server; s32 buffer; } BindReply_122560;

extern void alarm_schedule_interrupt_00129B68(s32, void *, void *);
extern s32 rpc_next_reply(ReplyPool_122278 *);
extern RpcServer_1224D0 *rpc_find_server(s32, RpcRegistry_1224D0 *);
extern s32 rpc_retry_bind_reply(s32, s32, s32, s32);

/* rpc_handle_bind: Find the service in state and send its server and buffer addresses to the
 * client in request. Send zeros for an unknown service and retry a busy send by alarm. */
void rpc_handle_bind(BindRequest_122560 *request, void *state) {
    BindReply_122560 *reply;
    RpcServer_1224D0 *server;

    reply = (BindReply_122560 *)rpc_next_reply((ReplyPool_122278 *)state);
    {
        s32 packetAddress = request->packet;
        s32 client = request->client;
        reply->client = client;
        reply->packet = packetAddress;
    }
    reply->command = 0x80000009;
    server = rpc_find_server(request->service, (RpcRegistry_1224D0 *)state);
    if (server == 0) {
        reply->server = 0;
        reply->buffer = 0;
    } else {
        reply->server = (s32)server;
        reply->buffer = *(s32 *)((u8 *)server + 8);
    }
    if (sif_send_command_interrupt(0x80000008, (s32)reply, 0x40, 0, 0, 0) == 0) {
        alarm_schedule_interrupt_00129B68(0x800, rpc_retry_bind_reply, reply);
    }
}
/* localdecomp:end rpc_handle_bind */

/* localdecomp:start sce_sif_bind_rpc */
extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);
typedef struct {
    void *packet;
    s32 serial;
    s32 semaphore;
    s32 reserved0C;
    s32 bindState;
    s32 buffer;
    s32 globalPointer;
    void *callback;
    void *argument;
    s32 server;
} RpcClient_122630;

typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 serial;
    void *client;
    s32 service;
} BindPacket_122630;

typedef struct {
    s32 attr;
    s32 option;
    s32 initial;
    s32 maximum;
    s32 numWaitThreads;
    void *name;
} SemaphoreParams_122630;

extern u8 mp_rpc_state_00129970[];
extern char mp_rpc_bind_sema_name[];
extern BindPacket_122630 *rpc_allocate_packet_00129C38(void *);
extern s32 func_00126260_00129C38(SemaphoreParams_122630 *);
extern s32 func_00126270(s32);
extern s32 func_001262A0(s32);

/* sce_sif_bind_rpc: Bind client to service. Mode bit zero requests asynchronous completion.
 * Return zero or -1 for no packet, -2 for send failure or -3 for semaphore failure. */
s32 sce_sif_bind_rpc(RpcClient_122630 *client, s32 service, s32 mode) {
    BindPacket_122630 *packet;
    SemaphoreParams_122630 semaphore;

    client->bindState = 0;
    client->server = 0;
    packet = rpc_allocate_packet_00129C38(mp_rpc_state_00129970);
    if (packet == 0) {
        return -1;
    }
    client->packet = packet;
    client->serial = packet->serial;
    packet->service = service;
    packet->paddr = packet;
    packet->client = client;
    if (!(mode & 1)) {
        semaphore.option = 1;
        semaphore.name = mp_rpc_bind_sema_name;
        semaphore.initial = 0;
        client->semaphore = func_00126260_00129C38(&semaphore);
        if (client->semaphore < 0) {
            rpc_release_packet((PacketHeader_122258 *)packet);
            return -3;
        }
        if (sif_send_command(0x80000009, (s32)packet, 0x40, 0, 0, 0) == 0) {
            rpc_release_packet((PacketHeader_122258 *)packet);
            func_00126270(client->semaphore);
            return -2;
        }
        func_001262A0(client->semaphore);
        func_00126270(client->semaphore);
        return 0;
    }
    client->semaphore = -1;
    if (sif_send_command(0x80000009, (s32)packet, 0x40, 0, 0, 0) == 0) {
        rpc_release_packet((PacketHeader_122258 *)packet);
        return -2;
    }
    return 0;
}
/* localdecomp:end sce_sif_bind_rpc */

/* localdecomp:start rpc_enqueue_call */
typedef struct RpcServer_122780 {
    s32 service, handler, buffer, sendSize, reserved10, reserved14, reserved18, client; void *packet; s32 function, receive, receiveSize, replyMode, flags, nextServer;
    struct RpcServer_122780 *nextPending;
    struct ServerQueue_122780 *queue;
} RpcServer_122780;
typedef struct ServerQueue_122780 { s32 thread; s32 active; s32 servers; s32 head; s32 tail; } ServerQueue_122780;
typedef struct { s32 lengths, destination, command, options, flags; void *packet; s32 serial, client, function, sendSize, receive, receiveSize, replyMode; RpcServer_122780 *server; } CallPacket_122780;
extern void func_00127068(s32);
/* rpc_enqueue_call: Append the server named by request to its pending queue. Copy the call
 * and reply parameters and wake an idle worker. */
void rpc_enqueue_call(CallPacket_122780 *request) {
    RpcServer_122780 *server = request->server;
    ServerQueue_122780 *queue = server->queue;
    if (queue->head == 0) {
        queue->head = (s32)server;
    } else {
        ((RpcServer_122780 *)queue->tail)->nextPending = server;
    }
    queue->tail = (s32)server;
    server->packet = request->packet;
    server->client = request->client;
    server->function = request->function;
    server->sendSize = request->sendSize;
    server->receive = request->receive;
    server->receiveSize = request->receiveSize;
    server->replyMode = request->replyMode;
    server->flags = request->flags;
    if (queue->thread >= 0 && queue->active == 0) {
        func_00127068(queue->thread);
    }
}
/* localdecomp:end rpc_enqueue_call */

/* localdecomp:start sce_sif_call_rpc */
extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);
typedef struct {
    void *packet;
    s32 serial;
    s32 semaphore;
    u8 pad[0x8];
    s32 buffer;
    s32 globalPointer;
    void *callback;
    void *argument;
    s32 server;
} RpcClient_122810;

typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 serial;
    void *client;
    s32 function;
    s32 sendSize;
    s32 receive;
    s32 receiveSize;
    s32 replyMode;
    s32 server;
} CallPacket_122810;

typedef struct {
    s32 attr;
    s32 option;
    s32 initial;
    s32 maximum;
    s32 numWaitThreads;
    void *name;
} SemaphoreParams_122810;

extern u8 mp_rpc_state_00129970[];
extern char mp_rpc_call_sema_name[];
extern RpcPacket_001221B0 *rpc_allocate_packet(RequestPool_001221B0 *);
extern void func_001293E0(void *, s32);
extern s32 func_00126260_00129E18(SemaphoreParams_122810 *);
extern s32 func_00126270(s32);
extern s32 func_001262A0(s32);

/* sce_sif_call_rpc: Send function and sendSize bytes to the server bound to client. Supply
 * receive and receiveSize for the reply and an optional callback with argument. Return zero
 * or -1 for no packet, -2 for send failure or -3 for no semaphore. */
s32 sce_sif_call_rpc(RpcClient_122810 *client, s32 function, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize,
                  void *callback, void *argument) {
    CallPacket_122810 *packet;
    SemaphoreParams_122810 semaphore;

    packet = rpc_allocate_packet(mp_rpc_state_00129970);
    if (packet == 0) {
        return -1;
    }
    client->argument = argument;
    client->serial = packet->serial;
    client->packet = packet;
    client->callback = callback;
    client->globalPointer = (s32)CpuGetGp();
    packet->function = function;
    packet->sendSize = sendSize;
    packet->receive = (s32)receive;
    packet->receiveSize = receiveSize;
    packet->paddr = packet;
    packet->client = client;
    packet->server = client->server;
    /* Mode bit 1 lets the caller handle cache synchronization. */
    if (!(mode & 2)) {
        if (send == receive) {
            func_001293E0(send, sendSize < receiveSize ? receiveSize : sendSize);
        } else {
            if (sendSize > 0) {
                func_001293E0(send, sendSize);
            }
            if (receiveSize > 0) {
                func_001293E0(receive, receiveSize);
            }
        }
    }
    /* An asynchronous call only requests a completion packet when there is a callback. */
    if (mode & 1) {
        if (callback == 0) {
            packet->replyMode = 0;
        } else {
            packet->replyMode = 1;
        }
        client->semaphore = -1;
        if (sif_send_command(0x8000000A, (s32)packet, 0x40, (s32)send, client->buffer, sendSize) != 0) {
            return 0;
        }
        rpc_release_packet((PacketHeader_122258 *)packet);
        return -2;
    }
    semaphore.initial = 0;
    semaphore.option = 1;
    semaphore.name = mp_rpc_call_sema_name;
    client->semaphore = func_00126260_00129E18(&semaphore);
    if (client->semaphore < 0) {
        rpc_release_packet((PacketHeader_122258 *)packet);
        return -3;
    }
    packet->replyMode = 1;
    if (sif_send_command(0x8000000A, (s32)packet, 0x40, (s32)send, client->buffer, sendSize) == 0) {
        func_00126270(client->semaphore);
        rpc_release_packet((PacketHeader_122258 *)packet);
        return -2;
    }
    func_001262A0(client->semaphore);
    func_00126270(client->semaphore);
    return 0;
}
/* localdecomp:end sce_sif_call_rpc */

/* localdecomp:start sce_sif_check_stat_rpc */
typedef struct { u8 pad[0x10]; s32 flags; u8 pad2[4]; s32 serial; } RpcPacket_122A10;
typedef struct { RpcPacket_122A10 *packet; s32 requestId; } RpcClient_122A10;
/* sce_sif_check_stat_rpc: Return one while the packet for client is allocated with the same
 * serial. Return zero after completion or slot reuse. */
s32 sce_sif_check_stat_rpc(RpcClient_122A10 *client) {
    RpcPacket_122A10 *packet = client->packet;
    if (packet == 0 || client->requestId != packet->serial || !(packet->flags & 1)) {
        return 0;
    }
    return 1;
}
/* localdecomp:end sce_sif_check_stat_rpc */

LINKER_REMNANT("asm/mp_core/remnants", func_0012A058);
