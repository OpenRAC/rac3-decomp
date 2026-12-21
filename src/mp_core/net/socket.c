#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u8 pad[0x10]; u32 handle; } SendContext;
typedef struct { const void *data; u32 size; } Segment;
typedef struct { Segment segments[8]; u32 total; u32 count; } SegmentList;
typedef struct { u32 command; u32 handle; u32 size; u8 pad[8]; u32 offset; u8 tail[0x18]; } SendRequest;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_queue_record(void *, u32, void *);

/* localdecomp:start net_queue_stream_send */
/* net_queue_stream_send: Queue size bytes of data for context as command 9 with offset set to
 * zero. Return size or zero on failure. */
s32 net_queue_stream_send(void *unusedClient, void *unusedPacket, void *context, const void *data, u32 size, u32 *offset, s32 unused) {
    SendContext *ctx = context;
    SendRequest req;
    SegmentList list;
    *offset = 0;
    list.count = 0;
    list.total = 0;
    list.segments[list.count].data = data;
    list.segments[list.count].size = size;
    list.count++;
    list.total += size;
    func_0011D534(&req, 0, sizeof(req));
    req.command = 9;
    req.handle = ctx->handle;
    req.size = size;
    req.offset = *offset;
    if (net_queue_record(&req, sizeof(req), &list)) {
        return 0;
    }
    return size;
}
/* localdecomp:end net_queue_stream_send */

/* localdecomp:start net_queue_datagram */
typedef struct { u8 pad[0x10]; u32 handle; } DatagramSendContext;
typedef struct { const void *data; u32 size; } DatagramSegment;
typedef struct { DatagramSegment segments[8]; u32 total; u32 count; } DatagramSegments;
typedef struct { u32 command; u32 handle; u32 size; u32 flag; u8 pad10[0x20]; } DatagramRequest;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_queue_record(void *, u32, void *);

/* net_queue_datagram: Queue size bytes of data for context in one segment. The 0x36-byte
 * command 10 header ends with address and port. Clear status and return size on success or zero
 * on failure. */
s32 net_queue_datagram(void *unusedClient, void *unusedPacket, void *context, const void *data, u32 size, s32 *status,
                  AddressRecord *address, u32 port, s32 unused) {
    DatagramSendContext *ctx = context;
    DatagramRequest req;
    u8 message[0x36];
    DatagramSegments list;
    u16 netPort;
    u8 *cursor = message;

    *status = 0;
    list.count = 0;
    list.total = 0;
    list.segments[list.count].data = data;
    list.segments[list.count].size = size;
    list.total += size;
    list.count++;
    func_0011D534(&req, 0, sizeof(req));
    req.command = 10;
    req.handle = ctx->handle;
    req.size = size;
    req.flag = 1;
    __builtin_memcpy(cursor, &req, sizeof(req));
    cursor += sizeof(req);
    __builtin_memcpy(cursor, address->address, 4);
    cursor += 4;
    netPort = port;
    __builtin_memcpy(cursor, &netPort, 2);
    if (net_queue_record(message, 0x36, &list)) {
        return 0;
    }
    return size;
}
/* localdecomp:end net_queue_datagram */
LINKER_REMNANT("asm/mp_core/remnants", func_00149990);
/* localdecomp:start net_queue_endpoint_query */
typedef struct {
    s32 kind;
    s32 id;
    s32 value;
    s32 flag;
    u8 pad10[0x20];
} EndpointRequest;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} EndpointSegments;

typedef struct {
    u8 pad00[0x10];
    s32 id;
} EndpointNode;

typedef struct {
    s32 family;
    u8 address[4];
} EndpointAddress;

extern void *func_0011D534(void *, s32, u32);
extern s32 net_queue_record(void *, u32, void *);

/* net_queue_endpoint_query: Append address and port to command 12 for node. Return whether the
 * 0x36-byte request was queued. */
s32 net_queue_endpoint_query(s32 unusedClient, s32 unusedPacket, EndpointNode *node, u16 port, EndpointAddress *address) {
    EndpointRequest request;
    u8 message[0x36];
    EndpointSegments reply;
    u16 netPort;
    u8 *cursor = message;

    netPort = 0;
    reply.status = 0;
    reply.count = 0;
    func_0011D534(&request, 0, sizeof(request));
    request.kind = 12;
    request.id = node->id;
    request.value = 0;
    request.flag = 1;
    __builtin_memcpy(cursor, &request, sizeof(request));
    cursor += sizeof(request);
    __builtin_memcpy(cursor, address->address, 4);
    cursor += 4;
    netPort = port;
    __builtin_memcpy(cursor, &netPort, 2);
    return net_queue_record(message, 0x36, &reply) == 0;
}
/* localdecomp:end net_queue_endpoint_query */
/* localdecomp:start net_socket_control */
typedef struct {
    s32 kind;
    s32 id;
    s32 value;
    s32 size;
    s32 status;
    u8 *data;
    u8 *wrapData;
    s32 dataSize;
    s32 wrapSize;
} SocketControlRequest;

typedef struct {
    u8 pad00[0x10];
    s32 id;
    u8 pad14[0x14];
    SocketControlRequest *pending;
} SocketControl;

typedef struct {
    const void *data;
    s32 size;
} ControlSegment;

typedef struct {
    ControlSegment segments[8];
    s32 total;
    s32 count;
} ControlSegments;

extern void *net_receive_ring;
extern s32 net_ring_alloc(void *, s32);
extern s32 net_ring_free(void *);
extern s32 net_ring_release(void *, void *, s32);
extern void net_pump_rings(void *);
extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 net_queue_record(void *, u32, void *);

/* net_socket_control: Submit operation and size bytes from buffer for context. Poll client for
 * the command 13 reply and copy its one or two ring spans into buffer. Return the reply status
 * or a negative error. */
s32 net_socket_control(void *client, void *unusedPacket, void *context, s32 operation, u8 *buffer, s32 size) {
    SocketControl *ctx = context;
    ControlSegments list;
    SocketControlRequest **slot;
    s32 ret;
    s32 firstBytes;

    /* Each socket can hold only one pending control request. */
    if (ctx->pending == 0) {
        slot = &ctx->pending;
        net_ring_alloc(slot, sizeof(SocketControlRequest));
        if (*slot == 0) {
            return -0x21F;
        }
        func_0011D534(*slot, 0, sizeof(SocketControlRequest));
        (*slot)->kind = 13;
        (*slot)->id = ctx->id;
        (*slot)->value = operation;
        (*slot)->size = size;
        list.count = 0;
        list.total = 0;
        list.segments[list.count].data = buffer;
        list.segments[list.count].size = size;
        list.total += size;
        list.count++;
        ret = net_queue_record(*slot, sizeof(SocketControlRequest), &list);
        if (ret != 0) {
            net_ring_free(slot);
            *slot = 0;
            return ret;
        }
        while (ctx->pending->data == 0) {
            net_pump_rings(client);
        }
        firstBytes = ctx->pending->dataSize - sizeof(SocketControlRequest);
        func_0011D380(buffer, ctx->pending->data + sizeof(SocketControlRequest), firstBytes);
        buffer += firstBytes;
        size -= firstBytes;
        if (ctx->pending->wrapData != 0 && size >= ctx->pending->wrapSize) {
            func_0011D380(buffer, ctx->pending->wrapData, ctx->pending->wrapSize);
        }
        net_ring_release(net_receive_ring, ctx->pending->data, (s32)ctx->pending->wrapData);
        ret = ctx->pending->status;
        net_ring_free(slot);
        *slot = 0;
        return ret;
    }
    return -0x21C;
}
/* localdecomp:end net_socket_control */

typedef struct {
    u8 pad0[8];
    s32 status;
    u8 pad0c[8];
    s32 value;
} ResultData;
typedef struct {
    u8 pad0[0x18];
    ResultData *data;
} ResultNode;
typedef struct {
    u8 pad0[0x2C];
    ResultNode *result;
} ResultOwner;

/* localdecomp:start net_peek_socket_result */
/* net_peek_socket_result: Set out from the first successful result on owner. Return its status
 * or zero with out cleared when absent. */
s32 net_peek_socket_result(ResultOwner *owner, s32 *out) {
    s32 status = 0;

    *out = 0;
    if (owner->result) {
        ResultData *data = owner->result->data;

        status = data->status;
        if (!status) {
            *out = data->value;
        }
    }
    return status;
}
/* localdecomp:end net_peek_socket_result */

/* localdecomp:start func_00149C78 */
/* net_socket_idle_stub: Return zero without inspecting the socket state. */
s32 func_00149C78(void *unusedState) {
    return 0;
}
/* localdecomp:end func_00149C78 */

/* localdecomp:start net_get_socket_status */
/* net_get_socket_status: Store the ready word of record in value and return its status. */
s32 net_get_socket_status(s32 *record, s32 *value) {
    *value = record[3];
    return record[2];
}
/* localdecomp:end net_get_socket_status */
