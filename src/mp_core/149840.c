#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00149840 */
typedef struct { u8 pad[0x10]; u32 handle; } SendContext_149840;
typedef struct { const void *data; u32 size; } Segment_149840;
typedef struct { Segment_149840 segments[8]; u32 total; u32 count; } SegmentList_149840;
typedef struct { u32 command; u32 handle; u32 size; u32 flag; u8 pad10[0x20]; } SendRequest_149840;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014A070(void *, u32, void *);

/* Sends request 10 for a context: one data segment, with an address and port appended (0x36 bytes).
   Returns the size sent, or 0 when the send fails. */
s32 func_00149840(void *arg0, void *arg1, void *context, const void *data, u32 size, s32 *status,
                  AddressRecord *address, u32 port, s32 unused) {
    SendContext_149840 *ctx = context;
    SendRequest_149840 req;
    u8 message[0x36];
    SegmentList_149840 list;
    u16 netPort;
    u8 *p = message;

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
    __builtin_memcpy(p, &req, sizeof(req));
    p += sizeof(req);
    __builtin_memcpy(p, address->address, 4);
    p += 4;
    netPort = port;
    __builtin_memcpy(p, &netPort, 2);
    if (func_0014A070(message, 0x36, &list)) {
        return 0;
    }
    return size;
}
/* localdecomp:end func_00149840 */
LINKER_REMNANT("asm/mp_core/remnants", func_00149990);
/* localdecomp:start func_00149998 */
typedef struct {
    s32 kind;
    s32 id;
    s32 value;
    s32 flag;
    u8 pad10[0x20];
} Request_149998;

typedef struct {
    u8 pad00[0x40];
    s32 count;
    s32 status;
} Reply_149998;

typedef struct {
    u8 pad00[0x10];
    s32 id;
} Node_149998;

typedef struct {
    s32 field00;
    u8 address[4];
} Address_149998;

extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014A070(void *, u32, void *);

/* Sends request 12 for a node with an address and port appended (0x36 bytes); true when it went. */
s32 func_00149998(s32 arg0, s32 arg1, Node_149998 *node, u16 port, Address_149998 *address) {
    Request_149998 request;
    u8 message[0x36];
    Reply_149998 reply;
    u16 netPort;
    u8 *p = message;

    netPort = 0;
    reply.status = 0;
    reply.count = 0;
    func_0011D534(&request, 0, sizeof(request));
    request.kind = 12;
    request.id = node->id;
    request.value = 0;
    request.flag = 1;
    __builtin_memcpy(p, &request, sizeof(request));
    p += sizeof(request);
    __builtin_memcpy(p, address->address, 4);
    p += 4;
    netPort = port;
    __builtin_memcpy(p, &netPort, 2);
    return func_0014A070(message, 0x36, &reply) == 0;
}
/* localdecomp:end func_00149998 */
/* localdecomp:start func_00149AB0 */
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
} Request_149AB0;

typedef struct {
    u8 pad00[0x10];
    s32 id;
    u8 pad14[0x14];
    Request_149AB0 *pending;
} Context_149AB0;

typedef struct {
    const void *data;
    s32 size;
} Segment_149AB0;

typedef struct {
    Segment_149AB0 segments[8];
    s32 total;
    s32 count;
} SegmentList_149AB0;

extern void *D_001A1B28;
extern s32 func_0014A3A0(void *, s32);
extern s32 func_0014A3C8(void *);
extern s32 func_00148460(void *, void *, s32);
extern void func_00149C90(void *);
extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_0014A070(void *, u32, void *);

/* Sends request 13 and waits for the reply, which lands in the ring in up to two parts; the
   reply payload is copied into buffer. Returns the reply status. */
s32 func_00149AB0(void *arg0, void *arg1, void *context, s32 value, u8 *buffer, s32 size) {
    Context_149AB0 *ctx = context;
    SegmentList_149AB0 list;
    Request_149AB0 **slot;
    s32 ret;
    s32 n;

    if (ctx->pending == 0) {
        slot = &ctx->pending;
        func_0014A3A0(slot, sizeof(Request_149AB0));
        if (*slot == 0) {
            return -0x21F;
        }
        func_0011D534(*slot, 0, sizeof(Request_149AB0));
        (*slot)->kind = 13;
        (*slot)->id = ctx->id;
        (*slot)->value = value;
        (*slot)->size = size;
        list.count = 0;
        list.total = 0;
        list.segments[list.count].data = buffer;
        list.segments[list.count].size = size;
        list.total += size;
        list.count++;
        ret = func_0014A070(*slot, sizeof(Request_149AB0), &list);
        if (ret != 0) {
            func_0014A3C8(slot);
            *slot = 0;
            return ret;
        }
        while (ctx->pending->data == 0) {
            func_00149C90(arg0);
        }
        n = ctx->pending->dataSize - sizeof(Request_149AB0);
        func_0011D380(buffer, ctx->pending->data + sizeof(Request_149AB0), n);
        buffer += n;
        size -= n;
        if (ctx->pending->wrapData != 0 && size >= ctx->pending->wrapSize) {
            func_0011D380(buffer, ctx->pending->wrapData, ctx->pending->wrapSize);
        }
        func_00148460(D_001A1B28, ctx->pending->data, (s32)ctx->pending->wrapData);
        ret = ctx->pending->status;
        func_0014A3C8(slot);
        *slot = 0;
        return ret;
    }
    return -0x21C;
}
/* localdecomp:end func_00149AB0 */
