#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u8 bytes[4]; } SourceAddress;
typedef struct { s8 firstByte; s8 secondByte; } SourcePort;
typedef struct { u8 pad[0x30]; SourceAddress address; SourcePort port; } EndpointHeader;
typedef struct EndpointRecord { u8 pad0[0x18]; EndpointHeader *data; s32 size; u8 pad1[0xC]; struct EndpointRecord *next; } EndpointRecord;
typedef struct { u8 pad[0x2C]; EndpointRecord *head; } EndpointQueue;
typedef struct { u8 pad0[4]; SourceAddress address; u8 pad1[8]; } EndpointResult;
extern void *net_receive_ring;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_ring_release(void *, void *, s32);

/* localdecomp:start net_pop_endpoint */
/* net_pop_endpoint: Pop a queued endpoint from context if present. Write its port to info and
 * address to result. Always return zero. */
s32 net_pop_endpoint(void *unusedClient, void *unusedPacket, void *context, void *info, void *result) {
    EndpointQueue *ctx = context;
    SourcePort *port = info;
    EndpointResult *out = result;
    EndpointRecord *current;
    EndpointHeader *data;
    s32 size;
    func_0011D534(out, 0, sizeof(EndpointResult));
    current = ctx->head;
    if (current) {
        out->address = current->data->address;
        *port = current->data->port;
        size = current->size;
        data = current->data;
        net_ring_release(net_receive_ring, data, size);
        ctx->head = ctx->head->next;
    }
    return 0;
}
/* localdecomp:end net_pop_endpoint */
