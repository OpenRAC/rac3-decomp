#include "common.h"
#include "structs/mp_net_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 pad[0x30];
    /* 0x30 */ SourceAddress address;
    /* 0x34 */ SourcePort port;
} EndpointHeader;
typedef struct EndpointRecord {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ EndpointHeader *data;
    /* 0x1C */ s32 size;
    /* 0x20 */ u8 pad1[0xC];
    /* 0x2C */ struct EndpointRecord *next;
} EndpointRecord;
typedef struct {
    /* 0x00 */ u8 pad[0x2C];
    /* 0x2C */ EndpointRecord *head;
} EndpointQueue;
typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ SourceAddress address;
    /* 0x08 */ u8 pad1[8];
} EndpointResult;
extern void *net_receive_ring;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_ring_release(void *, void *, s32);

/* localdecomp:start net_pop_endpoint */
/*
 * Pop a queued endpoint from context if present. Write its port to info and address to result.
 * Always return zero.
 */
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
