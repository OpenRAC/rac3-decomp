#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"
#include "structs/mp_socket.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);
extern s32 rt_ensure_scratch(u32 size);
extern s32 rt_send_with_timeout(void *context, u8 *buffer, u32 remaining, u32 timeout);
extern s32 rt_fill_incoming(TransportPeer *);
extern s32 rt_parse_frames(TransportConnection *, TransportPeer *);
extern s32 rt_has_server_key(u32);
extern void rt_write_version(u8 *major, u8 *minor, u8 *revision);
/* --- end of declarations from other files --- */

/* The message a transport peer is building at 0x80 of its state: the type,
 * the destination, the bytes held and the number of records. */
typedef struct {
    s32 type;
    s32 destination;
    u32 length;
    u32 count;
    u8 data[0x200];
} PendingMessage;

/* A transport peer's send state: whether a destination was recorded and
 * which one (0xFFFF everyone, 0xFFFE several), and the pending message. */
typedef struct {
    u8 pad00[0x40];
    s32 hasDestination;
    s32 destination;
    u8 pad48[0x38];
    PendingMessage message;
} SendState;

extern s32 rt_commit_frame();
extern void *func_0011D380(void *dst, const void *src, u32 size);

/* localdecomp:start rt_queue_frame */
/* rt_queue_frame: Stage the typed payload and size for the peer and destination. Combine
 * compatible application messages and optionally track the flush target. Return zero or a
 * staging error. */
s32 rt_queue_frame(void *peer, s32 type, s32 destination, const void *data, u32 size,
                  s32 trackDestination)
{
    SendState *state = peer;
    PendingMessage *message;
    s32 append;

    if (data == 0 && size != 0) {
        return 2;
    }
    if (size > 0x200) {
        return 2;
    }
    message = &state->message;
    if (message->count != 0) {
        append = 0;
        /* Only world and single-client sends can share a frame. */
        if ((u32)(type - 2) < 2 && message->type == type && message->destination == destination) {
            append = 1;
            if (message->length + size > 0x200) {
                append = 0;
            }
        }
    } else {
        append = 1;
    }
    if (!append) {
        s32 result = rt_commit_frame(state);
        if (result != 0) {
            return result;
        }
    }
    message->type = type;
    message->destination = destination;
    func_0011D380(message->data + message->length, data, size);
    message->length += size;
    message->count++;
    if ((u32)(type - 2) >= 2) {
        rt_commit_frame(state);
    }
    /* Mixed client destinations require the flush-all target. */
    if (trackDestination) {
        if (state->hasDestination != 0) {
            if (state->destination == 0xFFFF) {
                state->destination = destination;
            } else if (state->destination != destination && destination != 0xFFFF) {
                state->destination = 0xFFFE;
            }
        } else {
            state->destination = destination;
        }
        state->hasDestination = 1;
    }
    return 0;
}
/* localdecomp:end rt_queue_frame */

extern void *rt_message_scratch;
extern s32 dme_ring_write_span(DmeRing *, u32 *);
extern s32 rt_flush_outgoing(TransportPeer *);
extern s32 dme_ring_repack(DmeRing *, s32, u8 *);
typedef struct {
    u8 type;
    u16 length;
} TransportHeader;
extern s32 dme_ring_is_wrapped(DmeRing *, s32 *);
extern s32 dme_ring_read_span(DmeRing *, u32 *);
extern s32 dme_ring_read_pointer(DmeRing *, u8 **);
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 rt_dispatch_frame(TransportConnection *, TransportPeer *, u32, u8 *, u32);
extern s32 dme_ring_consume(DmeRing *, u32);

/* localdecomp:start rt_reserve_frame_space */
/* rt_reserve_frame_space: Flush and compact the peer's outgoing ring if needed to fit the
 * required byte count. Return zero or a flush, ring or capacity error. */
s32 rt_reserve_frame_space(TransportPeer *peer, u32 required) {
    u32 available = 0;
    s32 result;

    dme_ring_write_span(&peer->outgoing, &available);
    if (available < required) {
        result = rt_flush_outgoing(peer);
        if (result != 0) {
            return result;
        }
        if (dme_ring_repack(&peer->outgoing, 1, rt_message_scratch) != 0) {
            return 0x15;
        }
        dme_ring_write_span(&peer->outgoing, &available);
        if (available < required) {
            return 0x14;
        }
    }
    return 0;
}
/* localdecomp:end rt_reserve_frame_space */

/* localdecomp:start rt_parse_frames */
/* rt_parse_frames: Dispatch complete frames from the peer's receive ring until data runs short
 * or the connection changes state. Return zero or the first parse or handler error. */
s32 rt_parse_frames(TransportConnection *connection, TransportPeer *peer) {
    u8 *data = 0;
    u32 available = 0;
    s32 wrapped;
    TransportHeader header;
    DmeRing *incoming;
    u32 initialState;
    u32 packetSize;
    s32 status;

    if (connection->id != peer->id) {
        return 2;
    }
    incoming = &peer->incoming;
    dme_ring_is_wrapped(incoming, &wrapped);
    if (wrapped != 0 && dme_ring_repack(incoming, 1, rt_message_scratch) != 0) {
        return 21;
    }
    dme_ring_read_span(incoming, &available);
    if (available >= 3) {
        initialState = connection->state;
        for (;;) {
            if (dme_ring_read_pointer(incoming, &data) != 0) {
                return 21;
            }
            header.type = *data;
            dme_read_le16(&data[1], &header.length);
            /* The type byte and two-byte length exclude the optional four-byte tag. */
            packetSize = 3 + header.length;
            if (header.length != 0) {
                if (header.type & 0x80)
                    packetSize += 4;
            }
            if (available < packetSize)
                break;
            status = rt_dispatch_frame(connection, peer, header.type, data += 3, header.length);
            if (status != 0) {
                return status;
            }
            if (dme_ring_consume(incoming, packetSize) != 0) {
                return 21;
            }
            dme_ring_read_span(incoming, &available);
            if (available < 3 || initialState != connection->state)
                break;
        }
    }
    return 0;
}
/* localdecomp:end rt_parse_frames */

/* The connect replies fill these fields inside TransportConnection's padding.
 * The final callback passes the client index at 0x54 and the updated client count at
 * 0x58 to DME. TCP supplies the address at 0x60. UDP also supplies the port at 0x64. */
typedef struct {
    u8 pad00[0x54];
    s32 clientIndex;
    u32 sessionValue;
    u8 pad5c[4];
    u32 address;
    u32 port;
} ConnectReplyState;

extern u32 dme_pack_ipv4(const char *text);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);
extern s32 rt_check_version(s32, u8, u8, u8);

extern s32 dme_read_le16(u8 *src, u16 *value);
extern s32 rt_connection_slot_active(u32);

/* localdecomp:start rt_dispatch_frame */
typedef s32 (*TransportHandler)(void *, s32, u8 *, u32);

extern ClientApi *dme_client_api;
extern s32 dme_read_le32(u8 *src, u32 *value);
extern s32 rt_handle_connect_reply(void *, s32, u8 *, u32);
extern s32 rt_handle_client_notice(void *, s32, u8 *, u32);
extern s32 rt_deliver_app(void *, s32, u8 *, u32);
extern s32 rt_handle_forced_disconnect(void *, s32, u8 *, u32);
extern s32 rt_handle_peer_key(void *, s32, u8 *, u32);
extern s32 rt_handle_udp_address(void *, s32, u8 *, u32);
extern s32 rt_handle_server_notice(void *, s32, u8 *, u32);
extern s32 rt_handle_udp_accept(void *, s32, u8 *, u32);
extern s32 rt_handle_connect_complete(void *, s32, u8 *, u32);
extern s32 rt_handle_diagnostic_query(void *, s32, u8 *, u32);
extern s32 rt_handle_memory_update(void *, s32, u8 *, u32);

/* rt_dispatch_frame: Read size bytes of data for connection and peer. Process the optional tag
 * and dispatch by the low seven bits of type. Return the handler or protocol status. */
s32 rt_dispatch_frame(TransportConnection *connection, TransportPeer *peer, u32 type, u8 *data, u32 size)
{
    u32 tag;
    union {
        u16 low;
        u32 word;
    } target;
    s32 tagged;
    TransportHandler frameHandler;
    s32 result;

    result = 0;
    tagged = ((s32)type >> 7) & 1;
    type &= 0x7F;
    tag = 0;
    if ((u32)connection->id != peer->id) {
        return 2;
    }
    /* Bit 7 marks a tagged payload. A client index, when present, precedes the encoded data. */
    if (tagged && size != 0) {
        dme_read_le32(data, &tag);
        data += 4;
        if (peer->state != 1) {
            return 0x1B;
        }
        if (tag == 0) {
            return 0x1C;
        }
        if (type == 3 || type == 0x1B) {
            target.word = 0;
            dme_read_le16(data, &target.low);
            /* Retail reads the port and then passes the wildcard to the client. */
            target.word = 0xFFFF;
            dme_client_api->onReliable(connection->id & 0x7FFFFFFF, target.word, tag, data + 2, size - 2);
        } else {
            dme_client_api->onReliable(connection->id & 0x7FFFFFFF, 0xFFFF, tag, data, size);
        }
    }
    frameHandler = 0;
    switch (type) {
    case 26:
        frameHandler = rt_handle_connect_complete;
        break;
    case 6:
    case 7:
        frameHandler = rt_handle_connect_reply;
        break;
    case 24:
        frameHandler = rt_handle_udp_address;
        break;
    case 25:
        if (connection->state == 6) {
            frameHandler = rt_handle_udp_accept;
        }
        break;
    case 8:
    case 9:
        frameHandler = rt_handle_client_notice;
        break;
    case 2:
    case 3:
    case 10:
        if (connection->state == 8) {
            frameHandler = rt_deliver_app;
        }
        break;
    /* An echo response retires one outstanding request. */
    case 5:
        peer->pending--;
        break;
    case 17:
        frameHandler = rt_handle_forced_disconnect;
        break;
    case 19:
    case 27:
        frameHandler = rt_handle_peer_key;
        break;
    case 20:
        dme_client_api->onControl(connection->id & 0x7FFFFFFF, connection->id, data);
        break;
    case 28:
        frameHandler = rt_handle_server_notice;
        break;
    case 29:
        result = rt_handle_diagnostic_query(peer, type, data, size);
        break;
    case 30:
        frameHandler = rt_handle_memory_update;
        break;
    default:
        result = 3;
        break;
    }
    if (frameHandler != 0) {
        result = frameHandler(connection, type, data, size);
    }
    return result;
}
/* localdecomp:end rt_dispatch_frame */
/* localdecomp:start rt_handle_connect_reply */
/* rt_handle_connect_reply: Read a refusal (frameType 6) or acceptance (7) from size bytes of
 * data for the connection in context. A version mismatch or refusal enters state 11 and calls
 * back with status 3 or the refusal code. On acceptance save the client index, session value
 * and address. Enter state 7 in mode 0 or state 5 in mode 1. Return zero or a reply or callback
 * error. */
s32 rt_handle_connect_reply(void *context, s32 frameType, u8 *data, u32 size)
{
    TransportConnection *connection = context;
    u16 clientIndex;
    u16 sessionValue;
    s32 status = 0;
    u32 consumed = 3;
    s32 savedId;
    u8 major;
    u8 minor;
    u8 patch;

    major = data[0];
    minor = data[1];
    patch = data[2];
    data += 3;
    if (size < consumed) {
        return 1;
    }
    if (rt_check_version(connection->mode, major, minor, patch) == 0) {
        connection->state = 11;
        if (connection->callback != 0) {
            savedId = connection->id;
            connection->callback(connection->context, 0, 0, 0, 3);
            if (rt_connection_slot_active(savedId) == 0) {
                return 11;
            }
        }
        return 0;
    }
    if (frameType == 7) {
        if (size <= consumed + 1) {
            return 1;
        }
        dme_read_le16(data, &clientIndex);
        data += 2;
        consumed += 2;
        ((ConnectReplyState *)connection)->clientIndex = clientIndex;
    } else if (frameType == 6) {
        if (size <= consumed) {
            return 1;
        }
        consumed += 1;
        switch (*data++) {
        case 0:
            status = 2;
            break;
        case 1:
            status = 4;
            break;
        case 2:
            status = 5;
            break;
        case 3:
            status = 6;
            break;
        case 4:
            status = 7;
            break;
        case 5:
            status = 8;
            break;
        case 6:
            status = 9;
            break;
        default:
            return 1;
        }
    } else {
        return 1;
    }
    if (size <= consumed + 1) {
        return 1;
    }
    dme_read_le16(data, &sessionValue);
    data += 2;
    if (size < consumed + 0x12) {
        return 1;
    }
    ((ConnectReplyState *)connection)->address = dme_pack_ipv4((const char *)data);
    if (frameType == 7) {
        ((ConnectReplyState *)connection)->sessionValue = sessionValue;
        if (dme_client_api != 0) {
            dme_client_api->setClient(connection->id & 0x7FFFFFFF, ((ConnectReplyState *)connection)->clientIndex);
        }
        if (connection->mode == 0) {
            connection->state = frameType;
        } else if (connection->mode == 1) {
            /* A connection with auxiliary UDP still needs the server's datagram address. */
            connection->state = 5;
        } else {
            return 3;
        }
        return 0;
    }
    connection->state = 11;
    if (connection->callback != 0) {
        savedId = connection->id;
        connection->callback(connection->context, 0, 0, sessionValue, status);
        if (rt_connection_slot_active(savedId) == 0) {
            return 11;
        }
    }
    return 0;
}
/* localdecomp:end rt_handle_connect_reply */
/* localdecomp:start rt_handle_udp_accept */
/* rt_handle_udp_accept: Validate the sized UDP acceptance against this connection's version and
 * client index. Store the endpoint and queue the ready message. Return zero or an error. The
 * type is implicit. */
s32 rt_handle_udp_accept(void *context, s32 unusedType, u8 *data, u32 size)
{
    TransportConnection *connection = context;
    u16 field;
    s32 state;
    s32 result;
    u32 offsetLimit;
    u8 major;
    u8 minor;
    u8 patch;

    state = connection->state;
    if (state != 6) {
        return 1;
    }
    if (connection->mode != 1) {
        return 1;
    }
    offsetLimit = 0;
    if (size <= offsetLimit) {
        return 1;
    }
    major = data[0];
    minor = data[1];
    patch = data[2];
    data += 3;
    if (size < 3) {
        return 1;
    }
    if (rt_check_version(1, major, minor, patch) == 0) {
        return 0x10;
    }
    offsetLimit = 4;
    if (size <= offsetLimit) {
        return 1;
    }
    dme_read_le16(data, &field);
    data += 2;
    if (field != ((ConnectReplyState *)connection)->clientIndex) {
        return 1;
    }
    if (size <= state) {
        return 1;
    }
    dme_read_le16(data, &field);
    data += 2;
    ((ConnectReplyState *)connection)->sessionValue = field;
    if (size < 0x17) {
        return 1;
    }
    ((ConnectReplyState *)connection)->address = dme_pack_ipv4((const char *)data);
    data += 0x10;
    offsetLimit = 0x18;
    if (size <= offsetLimit) {
        return 1;
    }
    dme_read_le16(data, &field);
    ((ConnectReplyState *)connection)->port = field;
    result = rt_queue_frame(connection->session, 0x17, 0xFFFF, 0, 0, 1);
    if (result == 0) {
        connection->state = 7;
    }
    return result;
}
/* localdecomp:end rt_handle_udp_accept */
/* localdecomp:start rt_handle_connect_complete */
/* rt_handle_connect_complete: Read the client count from the reply in data and enter
 * connected state 8. Notify the callback on the connection in context. The frame type
 * is unused. Return 1 for a short reply, 11 if the callback closed the connection or zero. */
s32 rt_handle_connect_complete(void *context, s32 unusedType, u8 *data, u32 size)
{
    TransportConnection *connection = context;
    u16 sessionValue;
    s32 savedId;
    u32 lastRequiredByte = 1;

    if (size <= lastRequiredByte) {
        return 1;
    }
    dme_read_le16(data, &sessionValue);
    connection->state = 8;
    ((ConnectReplyState *)connection)->sessionValue = sessionValue;
    if (connection->callback != 0) {
        savedId = connection->id;
        connection->callback(connection->context, 1, ((ConnectReplyState *)connection)->clientIndex, sessionValue, 0);
        if (rt_connection_slot_active(savedId) == 0) {
            return 11;
        }
    }
    return 0;
}
/* localdecomp:end rt_handle_connect_complete */
/* localdecomp:start rt_handle_client_notice */
/* A transport connection with its key callback at 0x88. */
typedef struct {
    u8 pad00[0x88];
    void (*onKey)(void *, u32, u32, s32);
} TransportKeyHandlers;

extern void *func_0011D380(void *, const void *, u32);

/* rt_handle_client_notice: Handle a client join (type 8) or departure (9) from the sized
 * notice. Update key records and notify this connection. Return zero or a format or callback
 * error. */
s32 rt_handle_client_notice(void *context, s32 type, u8 *data, u32 size)
{
    TransportConnection *connection = context;
    u8 key[0x40];
    u16 clientIndex;
    u32 client;
    s32 joined = 0;
    u32 address;
    s32 savedId;
    u32 lastRequiredByte = 1;

    if (type == 8) {
        joined = 1;
    } else if (type != 9) {
        return 2;
    }
    if (size <= lastRequiredByte) {
        return 1;
    }
    dme_read_le16(data, &clientIndex);
    client = clientIndex;
    data += 2;
    if (joined) {
        if ((s32)(size - 2) != 0x50) {
            return 1;
        }
    } else if ((s32)(size - 2) != 0x10) {
        return 1;
    }
    address = dme_pack_ipv4((const char *)data);
    data += 0x10;
    if (joined) {
        func_0011D380(key, data, sizeof(key));
        if (dme_client_api != 0) {
            dme_client_api->setKey(connection->id & 0x7FFFFFFF, client, key);
        }
    } else if (dme_client_api != 0) {
        dme_client_api->clearKey(connection->id & 0x7FFFFFFF, client);
    }
    if (((TransportKeyHandlers *)connection)->onKey != 0) {
        savedId = connection->id;
        ((TransportKeyHandlers *)connection)->onKey(connection->context, client, address, joined);
        if (rt_connection_slot_active(savedId) == 0) {
            return 11;
        }
    }
    return 0;
}
/* localdecomp:end rt_handle_client_notice */

/* A transport connection with its message callbacks (0x84 to 0x90). */
typedef struct {
    TransportConnection base;
    void (*onData)(void *, u32, u8 *, u32);
    void (*onState)(void *);
    void (*onStatus)(void *, s32);
    void (*onNotice)(void *, s32, s32, s32, s32, u32, u8 *);
} TransportHandlers;

/* The client key table at D_001A1DE0 (only the entry used here). */
typedef struct {
    u8 pad00[0x2C];
    void (*setKey)(u32 id, u32 channel, u8 *key);
} ClientKeyApi;

extern ClientKeyApi *dme_client_api_0016D650;

/* The address fields of a transport peer (0x10 and 0x14 in TransportPeer's padding). */
typedef struct {
    u8 pad00[4];
    s32 active;
    u8 pad08[8];
    u32 address;
    u32 port;
} TransportPeerEndpoint;

extern u32 dme_pack_ipv4(const char *);
extern s32 rt_send_udp_hello(TransportHandlers *, TransportPeerEndpoint *);
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 rt_send_connect_request(TransportHandlers *);
extern s32 rt_connection_slot_active(u32);

/* localdecomp:start rt_deliver_app */
/* rt_deliver_app: Deliver a sized application message to this connection's callback. Type 10
 * uses server source 0xFFFF. Other accepted types supply a client index. Return zero or a
 * delivery error. */
s32 rt_deliver_app(void *context, s32 type, u8 *data, u32 size)
{
    TransportHandlers *connection = context;
    u16 sourceIndex;
    u32 source;
    u32 offset = 0;
    s32 savedId;

    if (type != 2 && type != 3 && type != 10) {
        return 2;
    }
    if (type == 10) {
        source = 0xFFFF;
    } else {
        if (size <= offset + 1) {
            return 1;
        }
        dme_read_le16(data, &sourceIndex);
        source = sourceIndex;
        data += 2;
        offset = 2;
    }
    if (connection->onData != 0) {
        savedId = connection->base.id;
        connection->onData(connection->base.context, source, data, size - offset);
        if (rt_connection_slot_active(savedId) == 0) {
            return 0xB;
        }
    }
    return 0;
}
/* localdecomp:end rt_deliver_app */
/* localdecomp:start rt_handle_forced_disconnect */
/* rt_handle_forced_disconnect: Read a disconnect reason from the sized message and notify the
 * connection's status callback. The type is implicit. Return zero or a reason or callback
 * error. */
s32 rt_handle_forced_disconnect(void *context, s32 unusedType, u8 *data, u32 size)
{
    TransportHandlers *connection = context;
    s32 status;
    s32 savedId;

    if (size == 0) {
        return 1;
    }
    switch (data[0]) {
    case 0:
        status = 0;
        break;
    case 1:
        status = 1;
        break;
    case 2:
        status = 2;
        break;
    case 3:
        status = 3;
        break;
    case 4:
        status = 4;
        break;
    default:
        return 1;
    }
    if (connection->onStatus != 0) {
        savedId = connection->base.id;
        connection->onStatus(connection->base.context, status);
        if (rt_connection_slot_active(savedId) == 0) {
            return 0xB;
        }
    }
    return 0;
}
/* localdecomp:end rt_handle_forced_disconnect */
/* localdecomp:start rt_handle_peer_key */
/* rt_handle_peer_key: Install the supplied 64-byte key on this connection. Type 27 includes a
 * client prefix. Resume a waiting connect request and return the format or send status. */
s32 rt_handle_peer_key(void *context, s32 type, u8 *data, u32 size)
{
    TransportHandlers *connection = context;
    u16 clientIndex;
    u32 target = 0xFFFF;
    s32 result;

    if (type == 0x1B) {
        dme_read_le16(data, &clientIndex);
        data += 2;
        size -= 2;
        target = clientIndex;
    }
    if (size != 0x40) {
        return 2;
    }
    dme_client_api_0016D650->setKey(connection->base.id & 0x7FFFFFFF, target, data);
    if (connection->base.state == 3) {
        result = rt_send_connect_request(connection);
        if (result != 0) {
            return result;
        }
        connection->base.state = 4;
    }
    return 0;
}
/* localdecomp:end rt_handle_peer_key */
/* localdecomp:start rt_handle_udp_address */
/* rt_handle_udp_address: Read the server address and port from the sized message and start the
 * connection's auxiliary UDP hello. The type is implicit. Return zero or a setup error. */
s32 rt_handle_udp_address(void *context, s32 unusedType, u8 *data, u32 size)
{
    TransportHandlers *connection = context;
    u16 port;
    s32 mode;
    TransportPeerEndpoint *peer;
    u32 offset = 0;
    u8 *portData;
    s32 result;

    mode = connection->base.mode;
    if (mode != 1) {
        return 1;
    }
    peer = (TransportPeerEndpoint *)connection->base.peers[1];
    if (peer == 0) {
        return 9;
    }
    if (size < 16) {
        return 1;
    }
    peer->address = dme_pack_ipv4((char *)data + offset);
    offset += 16;
    portData = data + offset;
    if (size <= offset + 1) {
        return 1;
    }
    dme_read_le16(portData, &port);
    peer->port = port;
    if (peer->port == 0) {
        return 1;
    }
    peer->active = mode;
    result = rt_send_udp_hello(connection, peer);
    if (result == 0) {
        connection->base.state = 6;
    }
    return result;
}
/* localdecomp:end rt_handle_udp_address */
/* localdecomp:start rt_handle_server_notice */
/* rt_handle_server_notice: Pass the notice fields and remaining bytes of the sized message to
 * the connection callback. The type is implicit. Return zero. */
s32 rt_handle_server_notice(void *context, s32 unusedType, u8 *data, u32 size)
{
    TransportHandlers *connection = context;

    if (connection->onNotice != 0) {
        connection->onNotice(connection->base.context, data[0], data[1], data[2], data[3], size - 4, data = data + 4);
    }
    return 0;
}
/* localdecomp:end rt_handle_server_notice */
/* localdecomp:start rt_handle_diagnostic_query */
/* The slots of D_001A1DE0 the debug service calls: two digests and two keyed digests. */
typedef struct {
    u8 pad00[0x64];
    s32 (*digest)(const void *data, u32 size, u8 *out, u32 outSize);
    s32 (*digestDefault)(const void *data, u32 size, u8 *out);
    s32 (*keyedDigest)(const u8 *key, u32 keySize, const void *data, u32 size, u8 *out, u32 outSize);
    s32 (*keyedDigestDefault)(const u8 *key, u32 keySize, const void *data, u32 size, u8 *out);
} DiagnosticDigestApi;

/* The answer: the request byte, its sequence and address, then the result words. */
typedef struct {
    u8 pad00[3];
    u8 op;
    u32 sequence;
    u32 address;
    u32 data[0x7D];
} DiagnosticReply;

typedef struct {
    void *base;
    void *data;
} DiagnosticBuffer;

extern u8 D_001A2AC0[];
extern s32 func_0016EA98();
extern s32 dme_write_le32(u8 *dst, u32 value);
extern s32 dme_read_le32(u8 *src, u32 *value);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 rt_count_interrupt_handlers(s32 *count);
extern s32 rt_count_active_threads(s32 *outCount);
extern s32 rt_count_inactive_threads(s32 *outCount);
extern s32 rt_read_thread_status(s32 handle, ThreadStatus *output, u32 capacity, u32 *written);
extern s32 rt_copy_iop_buffer(void *context, s32 index, DiagnosticBuffer *entry);
extern s32 rt_release_iop_buffer();
extern s32 rt_run_iop_helper(const char *path, const char *arguments, u32 *result);
extern s32 rt_normalize_code_words(u32 *code, u32 size);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);

/* rt_handle_diagnostic_query: Process size bytes of diagnostic data on channel 29 for peer.
 * Requests cover memory, digests of the files named by keys "4" and "5", threads and
 * counters. Replies identify the request, sequence and address. The type argument is
 * unused. Return zero even for an incomplete request. */
s32 rt_handle_diagnostic_query(void *peer, s32 unusedType, u8 *data, u32 size) {
    DiagnosticReply reply;
    DiagnosticBuffer entry;
    u32 sequence;
    u32 address;
    u32 length;
    u32 count;
    u32 *out;
    u8 *replyBytes;
    u32 operation;
    u32 replySize;
    s32 normalizeCode = 0;
    u32 keyOffset;
    u32 byteIndex;
    u32 patternIndex;
    u8 *found;

    if (size < 13) {
        return 0;
    }
    operation = *data++;
    dme_read_le32(data, &sequence);
    data += 4;
    dme_read_le32(data, &address);
    data += 4;
    size -= 13;
    dme_read_le32(data, &length);
    data += 4;
    replySize = 9;
    replyBytes = &reply.op;
    out = reply.data;
    *replyBytes = operation;
    count = 0;
    keyOffset = 0;
    reply.sequence = sequence;
    reply.address = address;
    out[0] = 16;
    switch (operation) {
    case 0:
        {
            u32 max = 0x1F3;
            u32 t = length;
            t = t < 0x1F3 ? t : max;
            length = t;
            out[0] = length;
        }
        func_0011D380(out + 1, (void *)address, length);
        replySize = length + 13;
        break;
    case 1:
        replySize = 29;
        ((DiagnosticDigestApi *)dme_client_api_0016D650)->digest((void *)address, length, (u8 *)(out + 1), 16);
        break;
    case 2:
        replySize = 29;
        ((DiagnosticDigestApi *)dme_client_api_0016D650)->digestDefault((void *)address, length, (u8 *)(out + 1));
        break;
    case 3:
        rt_count_active_threads((s32 *)&count);
        replySize = 13;
        out[0] = count;
        break;
    case 4:
        rt_count_inactive_threads((s32 *)&count);
        replySize = 13;
        out[0] = count;
        break;
    case 5:
        replySize = 29;
        ((DiagnosticDigestApi *)dme_client_api_0016D650)->keyedDigest(data, size, (void *)address, length, (u8 *)(out + 1), 16);
        break;
    case 6:
        replySize = 29;
        ((DiagnosticDigestApi *)dme_client_api_0016D650)->keyedDigestDefault(data, size, (void *)address, length, (u8 *)(out + 1));
        break;
    case 8:
        out[0] = 4;
        out[1] = (u32)D_001A2AC0;
        replySize = 17;
        break;
    case 9:
        out[0] = 4;
        out[1] = (u32)func_0016EA98;
        replySize = 17;
        break;
    case 10:
        rt_count_interrupt_handlers((s32 *)&count);
        replySize = 13;
        out[0] = count;
        break;
    case 11:
        rt_read_thread_status(address, (ThreadStatus *)(out + 1), 0x1F3, &count);
        out[0] = count;
        replySize = count + 13;
        break;
    case 12:
        *out++ = 4;
        found = 0;
        for (byteIndex = 0, patternIndex = 0; byteIndex < length && patternIndex < size; byteIndex++, patternIndex++) {
            if (((u8 *)address)[byteIndex] != data[patternIndex]) {
                patternIndex = 0;
                found = 0;
            } else if (found == 0) {
                found = (u8 *)address + byteIndex;
            }
        }
        *out = (u32)found;
        replySize = 17;
        break;
    case 18:
        rt_run_iop_helper("4", (char *)data, &address);
        rt_run_iop_helper("5", (char *)data, &length);
        normalizeCode = 1;
    case 13:
        {
            u32 max = 0x1F3;
            length = length < max ? length : max;
        }
        dme_write_le32((u8 *)out++, length);
        rt_copy_iop_buffer((void *)address, length, &entry);
        if (entry.data != 0) {
            if (normalizeCode) {
                rt_normalize_code_words(entry.data, length);
            }
            func_0011D380(out, entry.data, length);
            rt_release_iop_buffer(&entry);
        } else {
            func_0011D534(out, 0, length);
        }
        replySize = length + 13;
        break;
    case 19:
        rt_run_iop_helper("4", (char *)data, &address);
        rt_run_iop_helper("5", (char *)data, &length);
        normalizeCode = 1;
    case 14:
        dme_write_le32((u8 *)out++, 16);
        rt_copy_iop_buffer((void *)address, length, &entry);
        if (entry.data != 0) {
            if (normalizeCode) {
                rt_normalize_code_words(entry.data, length);
            }
            ((DiagnosticDigestApi *)dme_client_api_0016D650)->digest(entry.data, length, (u8 *)out, 16);
            rt_release_iop_buffer(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        replySize = 29;
        break;
    case 20:
        rt_run_iop_helper("4", (char *)data, &address);
        rt_run_iop_helper("5", (char *)data, &length);
        normalizeCode = 1;
    case 15:
        dme_write_le32((u8 *)out++, 16);
        rt_copy_iop_buffer((void *)address, length, &entry);
        if (entry.data != 0) {
            if (normalizeCode) {
                rt_normalize_code_words(entry.data, length);
            }
            ((DiagnosticDigestApi *)dme_client_api_0016D650)->digestDefault(entry.data, length, (u8 *)out);
            rt_release_iop_buffer(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        replySize = 29;
        break;
    case 21:
        rt_run_iop_helper("4", (char *)data, &address);
        rt_run_iop_helper("5", (char *)data, &length);
        while (data[keyOffset] != 0) {
            keyOffset++;
            if (keyOffset >= size) {
                func_0011D534(out, 0, 16);
                replySize = 25;
                break;
            }
        }
        keyOffset++;
        normalizeCode = 1;
    case 16:
        dme_write_le32((u8 *)out++, 16);
        replySize += 4;
        rt_copy_iop_buffer((void *)address, length, &entry);
        if (entry.data != 0) {
            if (normalizeCode) {
                rt_normalize_code_words(entry.data, length);
            }
            ((DiagnosticDigestApi *)dme_client_api_0016D650)->keyedDigest(data + keyOffset, size - keyOffset, entry.data, length, (u8 *)out, 16);
            rt_release_iop_buffer(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        replySize += 16;
        break;
    case 22:
        rt_run_iop_helper("4", (char *)data, &address);
        rt_run_iop_helper("5", (char *)data, &length);
        while (data[keyOffset] != 0) {
            keyOffset++;
            if (keyOffset >= size) {
                func_0011D534(out, 0, 16);
                replySize = 25;
                break;
            }
        }
        keyOffset++;
        normalizeCode = 1;
    case 17:
        dme_write_le32((u8 *)out++, 16);
        replySize += 4;
        rt_copy_iop_buffer((void *)address, length, &entry);
        if (entry.data != 0) {
            if (normalizeCode) {
                rt_normalize_code_words(entry.data, length);
            }
            ((DiagnosticDigestApi *)dme_client_api_0016D650)->keyedDigestDefault(data + keyOffset, size - keyOffset, entry.data, length, (u8 *)out);
            rt_release_iop_buffer(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        replySize += 16;
        break;
    case 23:
        rt_run_iop_helper("3", 0, &count);
        dme_write_le32((u8 *)out, count);
        replySize = 13;
        break;
    case 24:
        rt_run_iop_helper("4", (char *)data, &count);
        dme_write_le32((u8 *)out, count);
        replySize = 13;
        break;
    case 25:
        rt_run_iop_helper("5", (char *)data, &count);
        dme_write_le32((u8 *)out, count);
        replySize = 13;
        break;
    case 26:
        rt_run_iop_helper("2", 0, &count);
        dme_write_le32((u8 *)out, count);
        replySize = 13;
        break;
    case 27:
        rt_run_iop_helper("0", 0, &count);
        dme_write_le32((u8 *)out, count);
        replySize = 13;
        break;
    case 28:
        rt_run_iop_helper("1", 0, &count);
        dme_write_le32((u8 *)out, count);
        replySize = 13;
        break;
    default:
        out[0] = 0;
        replySize = 13;
        break;
    }
    rt_queue_frame(peer, 0x1D, 0xFFFF, replyBytes, replySize, 0);
    return 0;
}
/* localdecomp:end rt_handle_diagnostic_query */
/* localdecomp:start rt_handle_memory_update */
extern s32 dme_read_le32(u8 *src, u32 *value);
extern void *func_0011D380(void *, const void *, u32);

/* rt_handle_memory_update: Apply a diagnostic memory update when the declared payload length
 * matches the message size. Connection and type are unused. Return zero. */
s32 rt_handle_memory_update(void *unusedConnection, s32 unusedType, u8 *data, u32 size) {
    u32 address;
    u32 length;

    if (size < 9) {
        return 0;
    }
    dme_read_le32(data, &address);
    dme_read_le32(data + 4, &length);
    if (length != size - 8) {
        return 0;
    }
    func_0011D380((void *)address, data + 8, length);
    return 0;
}
/* localdecomp:end rt_handle_memory_update */

extern s32 dme_timer_start(DmeTime *);
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 rt_send_chunk(void *, u8 *, u32, u32 *);

/* localdecomp:start rt_send_with_timeout */
/* rt_send_with_timeout: Send the remaining bytes from the buffer through this peer, advancing
 * after partial writes. Return 13 if the timeout expires, otherwise zero or a socket error. */
s32 rt_send_with_timeout(void *peer, u8 *buffer, u32 remaining, u32 timeout) {
    DmeTime timer;
    u32 sent;
    u32 elapsed;
    s32 result;

    elapsed = 0;
    sent = 0;
    dme_timer_start(&timer);
    for (;;) {
        result = rt_send_chunk(peer, buffer, remaining, &sent);
        if (result != 0) {
            return result;
        }
        remaining -= sent;
        buffer += sent;
        dme_timer_elapsed(&timer, &elapsed);
        if (timeout < elapsed) {
            return 13;
        }
        if (remaining == 0)
            break;
    }
    return 0;
}
/* localdecomp:end rt_send_with_timeout */

/* The socket fields of a TransportPeer (inside its padding): the type
 * (0 stream, 1 datagram), the remote address and port, and the socket. */
typedef struct {
    s32 type;
    u8 pad04[0xC];
    u32 address;
    s32 port;
    DmeItem *handle;
} TransportPeerSocket;

extern u8 *rt_message_scratch_0016E288;
extern SocketApi *dme_socket_api;
extern s32 dme_ring_repack(DmeRing *, s32, u8 *);
extern s32 dme_ring_read_span(DmeRing *, u32 *);
extern s32 dme_ring_read_pointer(DmeRing *, u8 **);
extern s32 dme_ring_is_wrapped(DmeRing *, s32 *);
extern s32 dme_ring_consume(DmeRing *, u32);
extern s32 dme_ring_produce(DmeRing *, u32);
extern s32 dme_ring_write_span(DmeRing *, u32 *);
extern s32 dme_ring_write_pointer(DmeRing *, u8 **);
extern s32 rt_socket_status(s32);
extern s32 dme_timer_start(DmeTime *);
extern s32 rt_send_chunk(void *, u8 *, u32, u32 *);

/* localdecomp:start rt_flush_outgoing */
/* rt_flush_outgoing: Drain the peer's outgoing ring, making wrapped datagrams contiguous before
 * sending. Return zero or a ring or socket error. */
s32 rt_flush_outgoing(TransportPeer *peer)
{
    DmeRing *ring = &peer->outgoing;
    u32 used;
    s32 wrapped;
    u8 *data;
    u32 sent;
    s32 result;

    data = 0;
    used = 0;
    sent = 0;

    dme_ring_read_span(ring, &used);
    if (used == 0) {
        goto done;
    }
    if (((TransportPeerSocket *)peer)->type == 1) {
        wrapped = 1;
        dme_ring_is_wrapped(ring, &wrapped);
        if (wrapped != 0) {
            if (dme_ring_repack(ring, 1, rt_message_scratch_0016E288) != 0) {
                return 0x15;
            }
            dme_ring_read_span(ring, &used);
        }
    }
    do {
        if (dme_ring_read_pointer(ring, &data) != 0) {
            return 0x15;
        }
        sent = 0;
        result = rt_send_chunk(peer, data, used, &sent);
        if (result != 0) {
            return result;
        }
        if (sent != 0) {
            dme_timer_start(&peer->first);
        }
        if (dme_ring_consume(ring, sent) != 0) {
            return 0x15;
        }
        dme_ring_read_span(ring, &used);
    } while (used != 0 && sent != 0);
done:
    return 0;
}
/* localdecomp:end rt_flush_outgoing */
/* localdecomp:start rt_fill_incoming */
/* rt_fill_incoming: Read available stream or datagram bytes into the peer's incoming ring.
 * Accept datagrams only from the configured endpoint. Return zero or a socket or ring error. */
s32 rt_fill_incoming(TransportPeer *peer)
{
    TransportPeerSocket *socket = (TransportPeerSocket *)peer;
    DmeRing *ring = &peer->incoming;
    u32 space;
    u8 *data;
    u32 received;
    u32 address;
    s32 port;
    u32 length;
    s32 more;
    s32 result;

    data = 0;
    space = 0;
    received = 0;
    if (dme_ring_repack(ring, 0, 0) != 0) {
        return 0x15;
    }
    dme_ring_write_span(ring, &space);
    if (space == 0) {
        goto done;
    }
    do {
        received = 0;
        more = 0;
        if (dme_ring_write_pointer(ring, &data) != 0) {
            return 0x15;
        }
        if (socket->type == 0) {
            length = 0x1000;
            if (space <= 0x1000) {
                length = space;
            }
            result = rt_socket_status(dme_socket_api->receive(socket->handle, data, length, &received));
            if (result != 0) {
                return result;
            }
            if (received == length) {
                more = 1;
            }
        } else if (socket->type == 1) {
            if (space >= 0x248) {
                result = rt_socket_status(dme_socket_api->receiveFrom(socket->handle, &address, &port, data,
                                                               0x248, &received));
                if (result != 0) {
                    return result;
                }
                if (received != 0) {
                    if (port != socket->port || address != socket->address) {
                        received = 0;
                    }
                    more = 1;
                }
            }
        } else {
            return 3;
        }
        if (received != 0) {
            dme_timer_start(&peer->second);
            if (dme_ring_produce(ring, received) != 0) {
                return 0x15;
            }
        }
        dme_ring_write_span(ring, &space);
    } while (space != 0 && more != 0);
done:
    return 0;
}
/* localdecomp:end rt_fill_incoming */

/* localdecomp:start rt_socket_status */
/* rt_socket_status: Return zero for platform success or message client error 6 for a nonzero
 * socket status. */
s32 rt_socket_status(s32 status) {
    return status ? 6 : 0;
}
/* localdecomp:end rt_socket_status */

extern void *rt_message_scratch;
extern u32 rt_message_scratch_size;
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *);

/* localdecomp:start rt_ensure_scratch */
/* rt_ensure_scratch: Grow the shared staging buffer to at least the requested size. Return 2
 * for size zero, 8 for allocation failure or zero. */
s32 rt_ensure_scratch(u32 size) {
    if (!size) {
        return 2;
    }
    if (rt_message_scratch_size < size) {
        void **buffer = &rt_message_scratch;
        if (*buffer) {
            dme_heap_free(buffer);
        }
        if (dme_heap_calloc(buffer, (unsigned long)size)) {
            return 8;
        }
        rt_message_scratch_size = size;
    }
    return 0;
}
/* localdecomp:end rt_ensure_scratch */

/* A transport socket: the type (0 stream, 1 datagram), the peer address and
 * port, and the socket. */
typedef struct {
    s32 type;
    u8 pad04[0xC];
    u32 address;
    s32 port;
    DmeItem *socket;
} TransportSocket;

/* The first byte and the decoded length of a record header. */
typedef struct {
    u8 flags;
    u8 pad01;
    u16 length;
} RecordHeader;

/* The message a transport peer is about to send: the type in the low seven
 * bits of the first word, a value sent with types 3 and 0x1B, the length of the
 * data and whether it is still waiting. */
typedef struct {
    u32 type;
    u16 destination;
    u8 pad06[2];
    u32 length;
    s32 pending;
    u8 data[1];
} TransportMessage;

/* A transport peer (TransportPeer) seen from its send path, with the message
 * that follows it. */
typedef struct {
    u8 pad00[8];
    u32 id;
    s32 mode;
    u8 pad10[0xC];
    u8 timerStorage[0x68 - 0x1C];
    DmeRing outgoing;
    TransportMessage message;
} TransportSender;

s32 rt_commit_frame(TransportSender *sender);

/* The cipher entry of the client API at 0x3C. */
typedef struct {
    u8 pad00[0x3C];
    u32 (*encrypt)(u32 handle, u32 client, u8 *data, u32 length);
} ClientCipherApi;

extern ClientCipherApi *dme_client_api_0016E618;
extern SocketApi *dme_socket_api;
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void *func_0011D534(void *dst, s32 value, u32 size);
extern s32 dme_ring_produce(DmeRing *ring, u32 length);
extern s32 dme_ring_write_pointer(DmeRing *ring, u8 **out);
extern s32 dme_write_le16(u8 *dst, u16 value);
extern s32 dme_write_le32(u8 *dst, u32 value);
extern s32 rt_reserve_frame_space(TransportPeer *ctx, u32 required);
extern s32 rt_server_key_record(u32 address);
extern s32 dme_read_le16(u8 *src, u16 *value);
extern s32 rt_socket_status(s32 status);

/* localdecomp:start rt_commit_frame */
/* rt_commit_frame: Write the sender's pending message to its outgoing ring with the RT type,
 * length and optional tag. Clear the pending record and return zero or an encoding or ring
 * error. */
s32 rt_commit_frame(TransportSender *sender)
{
    u8 *frame = 0;
    DmeRing *ring = &sender->outgoing;
    TransportMessage *message;
    u32 length;
    u32 type;
    u32 cipherWord;
    s32 useCipher;
    u8 *cursor;
    u32 bodyLength;
    u8 *timer;
    u8 *typeByte;

    if (ring == 0) {
        return 9;
    }
    message = &sender->message;
    if (message == 0) {
        return 9;
    }
    type = message->type & 0x7F;
    length = message->length;
    timer = sender->timerStorage;
    if (timer == 0) {
        return 9;
    }
    if (message->pending == 0) {
        return 0;
    }
    if (length + 0x48 > 0x248) {
        return 2;
    }
    if (rt_reserve_frame_space((TransportPeer *)sender, length + 0x48) != 0) {
        return 8;
    }
    cipherWord = rt_server_key_record(sender->id);
    useCipher = cipherWord != 0;
    if (useCipher && sender->mode != 1) {
        return 0x1C;
    }
    if (dme_ring_write_pointer(ring, &frame) != 0) {
        return 0x15;
    }
    cursor = frame;
    bodyLength = 0;
    if (useCipher && length != 0) {
        cursor += 7;
    } else {
        cursor += 3;
    }
    /* Single-client messages and relayed keys carry a two-byte destination. */
    if (type == 3 || type == 0x1B) {
        dme_write_le16(cursor, message->destination);
        bodyLength = 2;
        cursor += 2;
    }
    if (length != 0) {
        func_0011D380(cursor, message->data, length);
        if (useCipher) {
            if ((cipherWord & 0xE0000000) == 0xE0000000) {
                u32 padded = length + 0x3F;

                padded -= padded & 0x3F;

                if (length < padded) {
                    func_0011D534(cursor + length, 0, padded - length);
                    length = padded;
                }
            }
            cipherWord = dme_client_api_0016E618->encrypt(sender->id & 0x7FFFFFFF, 0xFFFF, cursor, length);
        }
        cursor += length;
        bodyLength += length;
    }
    typeByte = frame;
    *typeByte = type;
    if (useCipher) {
        *typeByte = type | 0x80;
    }
    dme_write_le16(frame + 1, bodyLength);
    if (useCipher && length != 0) {
        dme_write_le32(frame + 3, cipherWord);
    }
    if (dme_ring_produce(ring, cursor - frame) != 0) {
        return 0x15;
    }
    if ((u32)(cursor - frame) > 0x248) {
        return 2;
    }
    message->length = 0;
    message->pending = 0;
    return 0;
}
/* localdecomp:end rt_commit_frame */
/* localdecomp:start rt_datagram_size */
/* rt_datagram_size: Return the byte count of whole frames in the sized data buffer that fit
 * within the datagram limit. */
u32 rt_datagram_size(u8 *data, u32 size, u32 limit)
{
    RecordHeader header;
    u8 *end = data + size;
    u32 total = 0;
    u32 frameSize;
    u32 combinedSize;

    if (size <= limit) {
        total = size;
    } else {
    loop:
        if (data < end) {
            header.flags = data[0];
            dme_read_le16(data + 1, &header.length);
            frameSize = header.length + 3;
            if (header.length != 0 && (header.flags & 0x80)) {
                frameSize = header.length + 7;
            }
            combinedSize = total + frameSize;
            if (limit >= combinedSize) {
                total = combinedSize;
                data += frameSize;
                goto loop;
            }
        }
    }
    return total;
}
/* localdecomp:end rt_datagram_size */
/* localdecomp:start rt_send_chunk */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 22 diffs: retail keeps the length of both arms in $t2, saves and copies the
 * parameters in order, loads the socket type into $v1, and schedules the socket and API loads
 * before the clamp (the clamp's movn sits in the jalr's delay slot); a switch, a type local and
 * the clamp as an if give 22 to 52. Retail's instructions, with symbol names. */
#if 0 /* C version (22 diffs) */
/* rt_send_chunk: Send from the peer's sized data buffer and write the byte count. Limit streams
 * to 4096 bytes and datagrams to 584 bytes of whole frames. Return a status. */
s32 rt_send_chunk(void *peer, u8 *data, u32 size, u32 *sent)
{
    TransportSocket *socket = peer;
    s32 status;
    u32 length;

    *sent = 0;
    if (socket->type == 0) {
        length = size > 0x1000 ? 0x1000 : size;
        status = dme_socket_api->send(socket->socket, data, length, sent);
    } else if (socket->type == 1) {
        length = rt_datagram_size(data, size, 0x248);
        if (length == 0) {
            goto done;
        }
        status = dme_socket_api->sendTo(socket->socket, socket->address, socket->port, data, length, sent);
    } else {
        return 3;
    }
    status = rt_socket_status(status);
    if (status != 0) {
        return status;
    }
done:
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl rt_send_chunk\n"
    ".ent rt_send_chunk\n"
    "rt_send_chunk:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x20\n"
    "	daddu $10, $6, $0\n"
    "	sd $16, 0x0($sp)\n"
    "	daddu $16, $4, $0\n"
    "	sd $17, 0x8($sp)\n"
    "	daddu $17, $5, $0\n"
    "	sd $18, 0x10($sp)\n"
    "	daddu $18, $7, $0\n"
    "	sd $31, 0x18($sp)\n"
    "	sw $0, 0x0($18)\n"
    "	lw $3, 0x0($16)\n"
    "	bnez $3, .L0016E968\n"
    "	sltiu $8, $10, 0x1001\n"
    "	lui $2, %hi(dme_socket_api_short)\n"
    "	lw $4, 0x18($16)\n"
    "	lw $3, %lo(dme_socket_api_short)($2)\n"
    "	addiu $6, $0, 0x1000\n"
    "	lw $2, 0x1C($3)\n"
    "	jalr $2\n"
    "	movn $6, $10, $8\n"
    "	b .L0016E9B4\n"
    "	nop\n"
    ".L0016E968:\n"
    "	addiu $2, $0, 0x1\n"
    "	bne $3, $2, .L0016E9C8\n"
    "	addiu $2, $0, 0x3\n"
    "	daddu $5, $6, $0\n"
    "	addiu $6, $0, 0x248\n"
    "	jal rt_datagram_size\n"
    "	daddu $4, $17, $0\n"
    "	daddu $9, $18, $0\n"
    "	daddu $10, $2, $0\n"
    "	daddu $7, $17, $0\n"
    "	beqz $10, .L0016E9C4\n"
    "	daddu $8, $10, $0\n"
    "	lui $2, %hi(dme_socket_api_short)\n"
    "	lw $4, 0x18($16)\n"
    "	lw $3, %lo(dme_socket_api_short)($2)\n"
    "	lw $6, 0x14($16)\n"
    "	lw $2, 0x20($3)\n"
    "	jalr $2\n"
    "	lw $5, 0x10($16)\n"
    ".L0016E9B4:\n"
    "	jal rt_socket_status\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L0016E9CC\n"
    "	ld $16, 0x0($sp)\n"
    ".L0016E9C4:\n"
    "	daddu $2, $0, $0\n"
    ".L0016E9C8:\n"
    "	ld $16, 0x0($sp)\n"
    ".L0016E9CC:\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $31, 0x18($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x20\n"
    ".set at\n"
    ".set reorder\n"
    ".end rt_send_chunk\n"
);
#endif
/* localdecomp:end rt_send_chunk */

extern ClientApi *dme_client_api;

/* localdecomp:start rt_server_key_record */
/* rt_server_key_record: Return the server key lookup for this connection ID or zero if the
 * client API is unavailable. */
s32 rt_server_key_record(u32 connectionId) {
    if (dme_client_api) {
        return dme_client_api->lookup(connectionId & 0x7FFFFFFF, 0xFFFF, 0, 0);
    }
    return 0;
}
/* localdecomp:end rt_server_key_record */

/* localdecomp:start rt_has_server_key */
extern s32 rt_server_key_record(u32);

/* rt_has_server_key: Return one if the connection ID has a server key record or zero otherwise. */
s32 rt_has_server_key(u32 connectionId) {
    return rt_server_key_record(connectionId) != 0;
}
/* localdecomp:end rt_has_server_key */

/* localdecomp:start rt_check_version */
/* rt_check_version: Return one for transport modes 0 or 1 with nonzero major version and minor
 * version at least 7. The revision is ignored. */
s32 rt_check_version(s32 mode, u8 major, u8 minor, u8 unusedRevision) {
    if (mode >= 2U) return 0;
    if (major != 0) {
        if (minor >= 7) return 1;
    }
    return 0;
}
/* localdecomp:end rt_check_version */

/* localdecomp:start rt_write_version */
/* rt_write_version: Write protocol version 1.8.1 to the major, minor and revision outputs for
 * TCP and UDP handshakes. */
void rt_write_version(u8 *major, u8 *minor, u8 *revision) {
    *major = 1;
    *minor = 8;
    *revision = 1;
}
/* localdecomp:end rt_write_version */

/* rt_diagnostic_delay: The diagnostic reply identifies this handwritten routine by address. It
 * reads $2 without setting it and spins in two nop-padded delay loops. Its inputs and result
 * are uncertain. */
ASM_FUNC("asm/mp_core/handwritten", func_0016EA98);
TEXT_FILL(1);
