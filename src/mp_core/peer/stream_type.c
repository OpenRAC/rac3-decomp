#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 peer_collect_channel_count(void *, PeerSlot *, const ChannelSummary *);
extern s32 peer_collect_client_status(void *, PeerSlot *, const void *);
extern s32 peer_encode_stream_type(s32);
extern s32 dme_send_peer_config(PeerSlot *, PeerRecipient *);
/* --- end of declarations from other files --- */

/* localdecomp:start peer_encode_stream_type */
/* peer_encode_stream_type: Return the transport type for local stream code 0 through 4, or 0 for
 * an unknown code. */
s32 peer_encode_stream_type(s32 code) {
    switch (code) {
    case 0: return 33;
    case 1: return 63;
    case 2: return 34;
    case 3: return 36;
    case 4: return 35;
    default: return 0;
    }
}
/* localdecomp:end peer_encode_stream_type */

/* localdecomp:start peer_decode_stream_type */
/* peer_decode_stream_type: Translate transport type to a local code in out. Return 0 on success
 * or 23 for an unknown type. */
s32 peer_decode_stream_type(s32 type, s32 *out) {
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
/* localdecomp:end peer_decode_stream_type */

/* localdecomp:start peer_channel_mode */
/* peer_channel_mode: Map mode 0 or 1 to channel flags 3 or 0 in value. Return 0 or 23 for any
 * other mode. */
s32 peer_channel_mode(s32 mode, s32 *flags) {
    switch (mode) {
    case 0:
        *flags = 3;
        break;
    case 1:
        *flags = 0;
        break;
    default:
        return 23;
    }
    return 0;
}
/* localdecomp:end peer_channel_mode */

/* localdecomp:start peer_find_channel_key */
/* peer_find_channel_key: Write the index of key in the query slot. Return 0 for a match or 41 if
 * missing. */
s32 peer_find_channel_key(PeerSlot *query, u32 key, u32 *index) {
    u32 channelIndex;

    for (channelIndex = 0; channelIndex < query->count; channelIndex++) {
        if (key == query->keys[channelIndex]) {
            *index = channelIndex;
            return 0;
        }
    }
    return 41;
}
/* localdecomp:end peer_find_channel_key */

typedef struct { u32 id; u32 key; u32 second; u32 fourth; u32 first; u32 third; u32 fifth; } PeerStatusMessage;
extern s32 dme_map_peer_error(s32, s32);
extern DmeConnection *dme_connection_at(u32);
extern s32 peer_api_get_id(const u32 *, u32 *);
extern s32 peer_api_get_record(PeerState *, u32, PeerRecord *);
extern s32 dme_send_control(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start dme_send_peer_config */
/* dme_send_peer_config: Send the local peer record to recipient on slot and mark delivery
 * complete. Return 0 or the lookup or send error. */
s32 dme_send_peer_config(PeerSlot *slot, PeerRecipient *recipient) {
    PeerRecord record;
    PeerStatusMessage message;
    u32 key;
    DmeConnection *connection;
    s32 result;

    if (!slot->enabled) {
        return 0x17;
    }
    connection = dme_connection_at(slot->id);
    if (!connection) {
        return 0x17;
    }
    result = dme_map_peer_error(peer_api_get_id((const u32 *)slot->handle, &key), 0x2A);
    if (result) {
        return result;
    }
    result = dme_map_peer_error(peer_api_get_record(slot->handle, key, &record), 0x2A);
    if (result) {
        return result;
    }
    message.id = slot->id;
    message.key = key;
    /* Message 0x18 orders the five record words as 2, 4, 1, 3, 5. */
    message.second = record.second;
    message.fourth = record.fourth;
    message.first = record.first;
    message.third = record.third;
    message.fifth = record.fifth;
    result = dme_send_control(connection, recipient->destination, 0x18, sizeof(message), &message);
    if (result) {
        return result;
    }
    recipient->complete = 1;
    return result;
}
/* localdecomp:end dme_send_peer_config */

/* localdecomp:start peer_collect_channel_count */
/* peer_collect_channel_count: Save the count in data if its key matches the pending query. Return
 * 1 to keep searching or 0 to stop. context is unused. */
s32 peer_collect_channel_count(void *context, PeerSlot *query, const ChannelSummary *data) {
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
/* localdecomp:end peer_collect_channel_count */

typedef struct {
    u8 pad00[0x10];
    u32 payload;
    s32 id;
} PeerQueryEvent;

extern s32 peer_find_channel_key(PeerSlot *, u32, u32 *);

/* localdecomp:start peer_collect_client_status */
/* peer_collect_client_status: Match data against the pending lookup in state and translate its
 * channel key to an index. Return 1 to continue or 0 to stop. context is unused. */
s32 peer_collect_client_status(void *context, PeerSlot *state, const void *data) {
    const PeerQueryEvent *event = data;

    if (state->pending) {
        if (event->id == state->lookup.index) {
            u32 channelKey = event->payload;
            if (channelKey) {
                if (peer_find_channel_key(state, channelKey, &state->lookup.status)) {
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
/* localdecomp:end peer_collect_client_status */

/* localdecomp:start peer_request_stream_data */
typedef struct {
    void *streamCode;
    s32 buffer;
    s32 capacity;
    s32 result;
    void *user;
} StreamReadRequest;
typedef struct {
    u8 pad00[0xC];
    s32 enabled;
    u8 pad10[0x2C];
    void (*callback)(StreamReadRequest *);
    void *user;
    u8 pad44[0x28];
    s32 ready;
} StreamReadSlot;
extern StreamReadSlot *dme_find_peer_handle(s32);
extern s32 peer_encode_stream_type(s32);

/* peer_request_stream_data: Ask the callback for handle to fill buffer up to capacity and supply
 * the transport type in out. Return the callback result or 0 when idle. */
s32 peer_request_stream_data(s32 handle, s32 *out, s32 buffer, s32 capacity) {
    StreamReadSlot *slot = dme_find_peer_handle(handle);
    StreamReadRequest request;

    if (slot == 0) {
        return 0;
    }
    request.result = 0;
    request.streamCode = 0;
    if (slot->callback != 0 && slot->enabled != 0 && slot->ready != 0) {
        request.buffer = buffer;
        request.capacity = capacity;
        request.user = slot->user;
        slot->callback(&request);
    }
    *out = peer_encode_stream_type((s32)request.streamCode);
    return request.result;
}
/* localdecomp:end peer_request_stream_data */
/* localdecomp:start peer_deliver_stream_data */
typedef struct {
    s32 streamCode;
    s32 sender;
    s32 data;
    s32 length;
    s32 result;
    void *user;
} StreamDelivery;
typedef struct {
    u8 pad00[0xC];
    s32 enabled;
    u8 pad10[0x34];
    void (*callback)(StreamDelivery *);
    void *user;
    u8 pad4C[0x20];
    s32 ready;
} StreamDeliverySlot;

/* peer_deliver_stream_data: Decode key and pass sender, data and length to the receive callback
 * for handle. Return the callback result or length by default. */
s32 peer_deliver_stream_data(s32 handle, s32 key, s32 sender, s32 data, s32 length) {
    StreamDeliverySlot *slot = (StreamDeliverySlot *)dme_find_peer_handle(handle);
    StreamDelivery request;

    if (slot == 0) {
        return length;
    }
    request.result = length;
    if (slot->callback != 0 && slot->enabled != 0 && slot->ready != 0) {
        if (peer_decode_stream_type(key, (s32 *)&request) != 0) {
            return length;
        }
        request.sender = sender;
        request.data = data;
        request.length = length;
        request.user = slot->user;
        slot->callback(&request);
    }
    return request.result;
}
/* localdecomp:end peer_deliver_stream_data */
