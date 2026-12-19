#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001755A0(void *, PeerSlot *, const ChannelSummary *);
extern s32 func_001755F0(void *, PeerSlot *, const void *);
extern s32 func_00175360(s32);
extern s32 func_001754B0(PeerSlot *, PeerRecipient *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00175360 */
s32 func_00175360(s32 code) {
    switch (code) {
    case 0: return 33;
    case 1: return 63;
    case 2: return 34;
    case 3: return 36;
    case 4: return 35;
    default: return 0;
    }
}
/* localdecomp:end func_00175360 */

/* localdecomp:start func_001753B8 */
s32 func_001753B8(s32 type, s32 *out) {
    switch (type) {
    case 0x21:
        *out = 0;
        break;
    case 0x3F:
        *out = 1;
        break;
    case 0x22:
        *out = 2;
        break;
    case 0x24:
        *out = 3;
        break;
    case 0x23:
        *out = 4;
        break;
    default:
        return 0x17;
    }
    return 0;
}
/* localdecomp:end func_001753B8 */

/* localdecomp:start func_00175438 */
s32 func_00175438(s32 mode, s32 *value) {
    switch (mode) {
    case 0:
        *value = 3;
        break;
    case 1:
        *value = 0;
        break;
    default:
        return 23;
    }
    return 0;
}
/* localdecomp:end func_00175438 */

/* localdecomp:start func_00175468 */
s32 func_00175468(PeerSlot *query, u32 key, u32 *index) {
    u32 i;

    for (i = 0; i < query->count; i++) {
        if (key == query->keys[i]) {
            *index = i;
            return 0;
        }
    }
    return 41;
}
/* localdecomp:end func_00175468 */

typedef struct { u32 id; u32 key; u32 second; u32 fourth; u32 first; u32 third; u32 fifth; } PeerStatusMessage;
extern s32 func_00175AC0(s32, s32);
extern DmeConnection *func_0014F738(u32);
extern s32 func_0017C1E0(const u32 *, u32 *);
extern s32 func_0017C200(PeerState *, u32, PeerRecord *);
extern s32 func_0014CE08(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start func_001754B0 */
s32 func_001754B0(PeerSlot *ctx, PeerRecipient *request) {
    PeerRecord record;
    PeerStatusMessage message;
    u32 key;
    DmeConnection *handle;
    s32 result;

    if (!ctx->enabled) {
        return 0x17;
    }
    handle = func_0014F738(ctx->id);
    if (!handle) {
        return 0x17;
    }
    result = func_00175AC0(func_0017C1E0((const u32 *)ctx->handle, &key), 0x2A);
    if (result) {
        return result;
    }
    result = func_00175AC0(func_0017C200(ctx->handle, key, &record), 0x2A);
    if (result) {
        return result;
    }
    message.id = ctx->id;
    message.key = key;
    message.second = record.second;
    message.fourth = record.fourth;
    message.first = record.first;
    message.third = record.third;
    message.fifth = record.fifth;
    result = func_0014CE08(handle, request->destination, 0x18, sizeof(message), &message);
    if (result) {
        return result;
    }
    request->complete = 1;
    return result;
}
/* localdecomp:end func_001754B0 */

/* localdecomp:start func_001755A0 */
s32 func_001755A0(void *context, PeerSlot *query, const ChannelSummary *data) {
    u32 index;
    u32 result;

    index = query->selection.index;
    if (index >= 64) {
        return 0;
    }
    if (query->pending != 0 && query->keys[index] == data->type) {
        result = data->count;
        query->pending = 0;
        query->selection.value = result;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_001755A0 */

typedef struct {
    u8 pad00[0x10];
    u32 payload;
    s32 id;
} PeerQueryEvent;

extern s32 func_00175468(PeerSlot *, u32, u32 *);

/* localdecomp:start func_001755F0 */
s32 func_001755F0(void *context, PeerSlot *state, const void *data) {
    const PeerQueryEvent *event = data;

    if (state->pending) {
        if (event->id == state->lookup.index) {
            u32 payload = event->payload;
            if (payload) {
                if (func_00175468(state, payload, &state->lookup.status)) {
                    return 0;
                }
                state->pending = 0;
                state->lookup.value = 1;
                return 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end func_001755F0 */

/* localdecomp:start func_00175670 */
typedef struct {
    void *handle;
    s32 x;
    s32 y;
    s32 result;
    void *user;
} Request_00175670;
typedef struct {
    u8 pad00[0xC];
    s32 enabled;
    u8 pad10[0x2C];
    void (*callback)(Request_00175670 *);
    void *user;
    u8 pad44[0x28];
    s32 ready;
} Slot_00175670;
extern Slot_00175670 *func_00175108(s32);
extern s32 func_00175360(s32);

s32 func_00175670(s32 id, s32 *out, s32 x, s32 y) {
    Slot_00175670 *slot = func_00175108(id);
    Request_00175670 request;

    if (slot == 0) {
        return 0;
    }
    request.result = 0;
    request.handle = 0;
    if (slot->callback != 0 && slot->enabled != 0 && slot->ready != 0) {
        request.x = x;
        request.y = y;
        request.user = slot->user;
        slot->callback(&request);
    }
    *out = func_00175360((s32)request.handle);
    return request.result;
}
/* localdecomp:end func_00175670 */
/* localdecomp:start func_00175708 */
typedef struct {
    s32 handle;
    s32 x;
    s32 y;
    s32 z;
    s32 result;
    void *user;
} Request_00175708;
typedef struct {
    u8 pad00[0xC];
    s32 enabled;
    u8 pad10[0x34];
    void (*callback)(Request_00175708 *);
    void *user;
    u8 pad4C[0x20];
    s32 ready;
} Slot_00175708;

s32 func_00175708(s32 id, s32 key, s32 x, s32 y, s32 z) {
    Slot_00175708 *slot = (Slot_00175708 *)func_00175108(id);
    Request_00175708 request;

    if (slot == 0) {
        return z;
    }
    request.result = z;
    if (slot->callback != 0 && slot->enabled != 0 && slot->ready != 0) {
        if (func_001753B8(key, (s32 *)&request) != 0) {
            return z;
        }
        request.x = x;
        request.y = y;
        request.z = z;
        request.user = slot->user;
        slot->callback(&request);
    }
    return request.result;
}
/* localdecomp:end func_00175708 */
