#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
/* --- end of declarations from other files --- */

extern ObjectSlot *dme_stream_at(u32);

/* localdecomp:start dme_find_stream_range */
/* dme_find_stream_range: Return the first free run of count stream slots or -1 if the search
 * fails. */
s32 dme_find_stream_range(s32 count) {
    s32 base, slotId, available;
    ObjectSlot *slot;

    if ((u32)count >= 0x800) {
        return -1;
    }

    for (base = 0; base < 0x800 - count; base++) {
        slot = dme_stream_at(base);
        if (slot == 0 || slot->state)
            continue;

        available = 1;
        for (slotId = base + 1; slotId < base + count; slotId++) {
            if (dme_stream_at(slotId)->state) {
                available = 0;
                break;
            }
        }
        if (available) {
            return base;
        }
    }
    return -1;
}
/* localdecomp:end dme_find_stream_range */

typedef struct {
    DmeConnection *session;
    s32 client;
    s32 id;
    void *context;
} OwnerRequest;

typedef struct {
    DmeConnection connection;
    void (*onOwnerChange)(ObjectOwnerEvent *);
    void *ownerContext;
    s32 (*onOwnerRequest)(OwnerRequest *);
    void *requestContext;
} RequestSession;

typedef struct {
    u8 client;
    u8 pad01;
    u16 id;
    u8 status;
} OwnerReply;

typedef struct {
    u8 state;
    u8 mode;
    u8 flag;
    u8 type;
    u8 pending;
    u8 enabled;
    u8 pad06[6];
    s32 owner;
    u8 *data;
    u8 *end;
    u8 *cursor;
    s32 pendingBytes;
    s32 timeout;
    u8 pad24[4];
    u32 time;
    DmeRing ring;
} StreamSlot;

typedef struct {
    u8 index;
    u8 enabled;
    u8 type;
    u8 mode;
    u8 flag;
    u8 pad05;
    u16 size;
    u8 pad08[2];
    u16 length;
    u8 data[1];
} StreamPacket;

typedef void (*StreamHandler)(s32 client, s32 index, u8 *data, s32 length);

typedef struct {
    u8 pad[0xF550];
    StreamHandler handlers[16];
} StreamSession;

extern SessionApi *dme_session_api;
extern DmeRuntime *dme_runtime;
extern void *dme_get_stream_slot(u32);
extern s32 dme_read_host_index(s32 *out, DmeConnection *connection);
extern ClientInfo *dme_get_client_info(DmeConnection *connection, s32 client);
extern void *dme_alloc_zeroed(u32 size);
extern void dme_free_slot(void *address);
extern s32 dme_ring_init(DmeRing *ring, u32 capacity, u8 *scratch);
extern s32 dme_ring_consume(DmeRing *, u32);
extern s32 dme_ring_append(DmeRing *, u8 *, u32);
extern s32 dme_ring_normalize(DmeRing *, s32);
extern s32 dme_ring_free(DmeRing *, u32 *);
extern void *func_0011D380(void *, const void *, u32);
extern NetObject *dme_object_at(u32);
extern void dme_notify_object_update(s32, s32, s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_client_byte(s32 client);
extern s32 dme_send_control(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start dme_receive_owner_request */
/* dme_receive_owner_request: Let the creator decide whether client can claim the session object
 * named by packet. Return 2 bytes consumed or -1 for an invalid session or object. index is
 * unused. */
s32 dme_receive_owner_request(RequestSession *session, s32 index, s32 client, u16 *packet) {
    OwnerReply reply;
    OwnerRequest request;
    ObjectOwnerEvent event;
    NetObject *entry;
    u16 id;
    s32 status;

    if ((DmeConnection *)session != dme_session_api->connection) {
        return -1;
    }
    id = *packet;
    entry = dme_object_at(id);
    if (entry == 0) {
        return -1;
    }
    if (session == 0) {
        return -1;
    }
    if (entry->creator == session->connection.index) {
    if (entry->owner == -1) {
        if (session->onOwnerRequest == 0) {
            entry->owner = client;
            dme_notify_object_update(client, id, -2);
            reply.client = dme_client_byte(client);
            reply.id = id;
            reply.status = 1;
            dme_send_control(&session->connection, -1, 12, 6, &reply);
        } else {
            func_0011D534(&request, 0, sizeof(request));
            request.session = dme_session_api->connection;
            request.client = client;
            request.id = id;
            request.context = session->requestContext;
            reply.client = dme_client_byte(client);
            reply.id = id;
            status = session->onOwnerRequest(&request);
            if (status == 1) {
                entry->owner = client;
                if (session->onOwnerChange == 0) {
                    dme_notify_object_update(client, id, -2);
                } else {
                    func_0011D534(&event, 0, sizeof(event));
                    event.session = dme_session_api->connection;
                    event.owner = entry->owner;
                    event.id = id;
                    event.type = status;
                    event.context = session->ownerContext;
                    session->onOwnerChange(&event);
                }
                reply.status = status;
                dme_send_control(&session->connection, -1, 12, 6, &reply);
            } else {
                /* Only grants are broadcast. Send a refusal to the requester alone. */
                reply.status = 2;
                dme_send_control(&session->connection, client, 12, 6, &reply);
            }
        }
    } else {
        reply.client = dme_client_byte(client);
        reply.id = id;
        reply.status = 3;
        dme_send_control(&session->connection, client, 12, 6, &reply);
    }
    }
    return 2;
}
/* localdecomp:end dme_receive_owner_request */
/* localdecomp:start dme_receive_owner_reply */
/* dme_receive_owner_reply: Apply a successful owner grant from reply and report the session
 * result. Return the six bytes consumed. index and client are unused. */
s32 dme_receive_owner_reply(RequestSession *session, s32 index, s32 client, OwnerReply *reply) {
    ObjectOwnerEvent event;
    NetObject *entry;
    s32 owner;

    if (session->onOwnerChange == 0) {
        if (reply->status == 1) {
            owner = reply->client;
            entry = dme_object_at(reply->id);
            if (entry != 0) {
                entry->owner = owner;
                dme_notify_object_update(owner, reply->id, -2);
            }
        }
    } else {
        if (reply->status == 1) {
            entry = dme_object_at(reply->id);
            if (entry != 0) {
                owner = reply->client;
                entry->owner = owner;
            }
        }
        func_0011D534(&event, 0, sizeof(event));
        event.session = dme_session_api->connection;
        event.owner = reply->client;
        event.id = reply->id;
        event.type = reply->status;
        event.context = session->ownerContext;
        session->onOwnerChange(&event);
    }
    return 6;
}
/* localdecomp:end dme_receive_owner_reply */
/* localdecomp:start dme_receive_owner_release */
/* dme_receive_owner_release: Clear the owner of the session object named by packet and report
 * event 4. Return 2 for an ID or -1 for a null packet. index and client are unused. */
s32 dme_receive_owner_release(RequestSession *session, s32 index, s32 client, u16 *packet) {
    ObjectOwnerEvent event;
    NetObject *entry;

    if (packet == 0) {
        return -1;
    }
    entry = dme_object_at(*packet);
    if (entry == 0) {
        return 2;
    }
    entry->owner = -1;
    if (session->onOwnerChange == 0) {
        dme_notify_object_update(-1, *packet, -2);
    } else {
        func_0011D534(&event, 0, sizeof(event));
        event.session = dme_session_api->connection;
        event.owner = entry->owner;
        event.id = *packet;
        event.type = 4;
        event.context = session->ownerContext;
        session->onOwnerChange(&event);
    }
    return 2;
}
/* localdecomp:end dme_receive_owner_release */
/* localdecomp:start dme_receive_stream_chunk */
/* dme_receive_stream_chunk: Set up the stream on connection, buffer packet data if requested and
 * call its type handler for client. Return 12 plus payload length or -1 without a connection.
 * index is unused. */
s32 dme_receive_stream_chunk(DmeConnection *connection, s32 index, s32 client, StreamPacket *packet) {
    s32 host = 0x100;
    u32 freeBytes;
    StreamSlot *slot;
    ClientInfo *info;
    StreamHandler handler;
    s32 clientId;
    u8 *data;

    if (connection == 0) {
        return -1;
    }
    slot = dme_get_stream_slot(packet->index);
    if (slot == 0) {
        return packet->length + 12;
    }
    if (slot->state != 2) {
        if (packet->flag != 0) {
            slot->data = dme_alloc_zeroed(packet->size);
            if (slot->data == 0) {
                slot->state = 0;
                return packet->length + 12;
            }
            if (dme_ring_init(&slot->ring, packet->size, slot->data) != 0) {
                dme_free_slot(&slot->data);
                return packet->length + 12;
            }
            slot->end = slot->data + packet->size;
            slot->type = packet->type;
            slot->enabled = packet->enabled;
            slot->cursor = slot->data;
            slot->pendingBytes = 0;
            slot->mode = packet->mode;
            slot->flag = packet->flag;
            slot->pending = 0;
            slot->timeout = 90000;
            slot->time = 0;
        }
        slot->state = 2;
        dme_read_host_index(&host, connection);
        if (client != host) {
            slot->owner = client;
        } else {
            for (clientId = 0; clientId < 0x100; clientId++) {
                info = dme_get_client_info(connection, clientId);
                /* A host can relay data. Recover the owner from the assigned stream range. */
                if (info != 0 && packet->index - info->streamBase < info->streamCount) {
                    slot->owner = clientId;
                    break;
                }
            }
        }
    }
    data = packet->data;
    if (packet->flag != 0) {
        freeBytes = 0;
        if (dme_ring_free(&slot->ring, &freeBytes) == 0) {
            if (packet->mode != 0) {
                if (dme_ring_consume(&slot->ring, packet->length - freeBytes) == 0) {
                    dme_ring_append(&slot->ring, data, packet->length);
                    dme_ring_normalize(&slot->ring, 1);
                    func_0011D380(slot->data, slot->ring.data, slot->ring.capacity);
                }
            } else if (freeBytes != 0) {
                freeBytes = packet->length < freeBytes ? packet->length : freeBytes;
                dme_ring_append(&slot->ring, data, freeBytes);
                func_0011D380(slot->data, slot->ring.data, slot->ring.capacity);
            }
        }
    }
    handler = ((StreamSession *)dme_session_api)->handlers[packet->type];
    if (handler != 0) {
        handler(client, packet->index, data, packet->length);
    }
    slot->time = dme_runtime->time;
    return packet->length + 12;
}
/* localdecomp:end dme_receive_stream_chunk */

typedef void (*Handler)(void *, u8);
typedef struct { u8 pad[0xF590]; Handler onClose[16]; Handler completion[16]; } StreamCloseTable;
extern StreamCloseTable *dme_session_api_00173BF0;
extern void *dme_get_stream_slot(u32);
extern s32 dme_read_host_index(s32 *, DmeConnection *);
extern void dme_free_slot(void *);
extern s32 dme_ring_destroy(DmeRing *);

/* localdecomp:start dme_receive_stream_close */
/* dme_receive_stream_close: Run the close hook with context and the byte at id. Defer final
 * cleanup for host completions. Return 1 byte consumed or -1 without a connection. unused is
 * unused. */
s32 dme_receive_stream_close(DmeConnection *connection, s32 unused, void *context, u8 *id) {
    s32 host = 0x100;
    ObjectSlot *entry;
    Handler handler;

    if (!connection) {
        return -1;
    }
    entry = dme_get_stream_slot(*id);
    if (!entry) {
        return 1;
    }
    if (entry->state == 2) {
        handler = dme_session_api_00173BF0->onClose[entry->type];
        if (handler)
            handler(context, *id);
        dme_read_host_index(&host, connection);
        if (connection->index == host && entry->enabled && dme_session_api_00173BF0->completion[entry->type]) {
            entry->active = 1;
        } else {
            entry->state = 1;
            if (entry->allocated) {
                dme_free_slot(&entry->destination);
                dme_ring_destroy(&entry->buffer);
                entry->destination = 0;
                entry->size = 0;
            }
        }
    }
    return 1;
}
/* localdecomp:end dme_receive_stream_close */

extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern void dme_send_client_status(DmeConnection *connection, s32 target);
extern void dme_assign_client_ranges(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount);

/* localdecomp:start dme_receive_join_state */
/* dme_receive_join_state: Apply the state in payload to its named peer on connection. The host
 * assigns the requested ranges. Return 4 bytes consumed or -1 for invalid client or connection
 * data. index is unused. */
s32 dme_receive_join_state(DmeConnection *connection, s32 index, u32 client, u8 *payload) {
    DmeClient *peer;
    s32 localId;

    if (connection == 0) {
        return -1;
    }
    if (client >= 0x100) {
        return -1;
    }
    peer = dme_client_at(connection, payload[1]);
    if (peer == 0) {
        return -1;
    }
    if (peer->connected == 0) {
        return -1;
    }
    localId = connection->index;
    peer->state = payload[0];
    if (localId == 0x100) {
        return -1;
    }
    dme_send_client_status(connection, payload[1]);
    if (connection->clients[localId]->state == 5) {
        /* Bytes 2 and 3 request object and stream slots. */
        dme_assign_client_ranges(connection, payload[1], payload[2], payload[3]);
    }
    return 4;
}
/* localdecomp:end dme_receive_join_state */

extern SessionApi *dme_session_api;
extern void dme_send_client_status(DmeConnection *, s32);

/* localdecomp:start dme_receive_join_order */
/* dme_receive_join_order: Store the local join order from data if connection has a host and
 * sender is in range. Report four bytes consumed even for ignored messages. */
s32 dme_receive_join_order(DmeConnection *connection, s32 unused, u32 sender, const u32 *data) {
    u32 host = 0x100;
    DmeClient *local;

    if (connection == 0) {
        return 4;
    }
    if (sender >= 0x100) {
        return 4;
    }
    if (connection != dme_session_api->connection) {
        return 4;
    }
    local = connection->local;
    if (local == 0) {
        return 4;
    }
    if (dme_session_api->getHost((s32 *)&host, connection) != 0) {
        return 4;
    }
    if (host != 0x100) {
        local->joinOrder = *data;
        dme_send_client_status(connection, -1);
    }
    return 4;
}
/* localdecomp:end dme_receive_join_order */

/* localdecomp:start dme_receive_peer_config */
typedef struct {
    u8 pad0[0x24];
    s32 (*configurePeer)(s32, s32);
} PeerConfigApi_173E90;
extern PeerConfigApi_173E90 *dme_stream_api;

/* dme_receive_peer_config: Pass the peer settings in packet to the stream service. Return 28
 * bytes consumed or -1 for a missing connection or invalid sender. messageIndex is unused. */
s32 dme_receive_peer_config(s32 connection, s32 messageIndex, u32 sender, s32 packet) {
    if (connection == 0) {
        return -1;
    }
    if (sender > 0xFF) {
        return -1;
    }
    dme_stream_api->configurePeer(connection, packet);
    return 0x1C;
}
/* localdecomp:end dme_receive_peer_config */

extern SessionApi *dme_session_api;

/* localdecomp:start dme_reserve_object_range */
/* dme_reserve_object_range: Mark count consecutive free object slots reserved. Return their base,
 * -1 if none fit or 256 for an invalid count. */
s32 dme_reserve_object_range(s32 count) {
    s32 base;
    s32 probe;
    s32 slot;
    s32 available;

    if ((u32)count >= 0x1000) {
        return 0x100;
    }

    for (base = 0; base < 0x1000 - count; base++) {
        if (dme_session_api->objectState.states[base])
            continue;

        available = 1;
        for (probe = base + 1; probe < base + count; probe++) {
            if (dme_session_api->objectState.states[probe]) {
                available = 0;
                break;
            }
        }

        if (!available)
            continue;

        for (slot = base; slot < base + count; slot++)
            dme_session_api->objectState.states[slot] = 1;

        return base;
    }

    return -1;
}
/* localdecomp:end dme_reserve_object_range */

typedef struct {
    u32 time;
    u16 objectBase;
    u16 streamBase;
} JoinMessage_173FC0;

extern DmeRuntime *dme_runtime;
extern s32 dme_read_host_index(s32 *out, DmeConnection *connection);
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern ClientInfo *dme_get_client_info(DmeConnection *connection, s32 client);
extern ClientInfo *dme_alloc_client_info(DmeConnection *connection, s32 client);
extern s32 dme_reserve_object_range(s32 count);
extern s32 dme_find_stream_range(s32 count);
extern s32 dme_send_control(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern void dme_ping_client(s32 client);

/* localdecomp:start dme_assign_client_ranges */
/* dme_assign_client_ranges: As host of connection, send client base IDs for objectCount and
 * streamCount slots. Assign the next join order and issue three timing probes. */
void dme_assign_client_ranges(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount) {
    JoinMessage_173FC0 message;
    s32 host;
    u32 order;
    ClientInfo *info;
    DmeClient *peer;
    u32 lastOrder;
    u32 peerIndex;

    if (connection == 0) {
        return;
    }
    if (client >= 0x100) {
        return;
    }
    dme_read_host_index(&host, connection);
    if (host == 0x100) {
        return;
    }
    if ((u32)host >= 0x100) {
        return;
    }
    if (dme_client_at(connection, client) == 0) {
        return;
    }
    if (connection->index != host) {
        return;
    }
    if (dme_get_client_info(connection, client) != 0) {
        return;
    }
    info = dme_alloc_client_info(connection, client);
    if (info == 0) {
        return;
    }
    if (objectCount != 0) {
        info->objectBase = (u16)dme_reserve_object_range(objectCount);
    }
    if (streamCount != 0) {
        info->streamBase = (u16)dme_find_stream_range(streamCount);
    }
    message.time = dme_runtime->time;
    message.objectBase = info->objectBase;
    message.streamBase = info->streamBase;
    dme_send_control(connection, client, 9, 8, &message);
    lastOrder = 0;
    peerIndex = 0;
    do {
        peer = dme_client_at(connection, peerIndex);
        peerIndex++;
        if (peer != 0) {
            if (lastOrder < peer->joinOrder) {
                lastOrder = peer->joinOrder;
            }
        }
    } while (peerIndex < 0x100);
    lastOrder++;
    if (lastOrder > 0xFFFFFFE) {
        lastOrder = 1;
    }
    order = lastOrder;
    peer = dme_client_at(connection, client);
    if (peer != 0) {
        peer->joinOrder = order;
    }
    /* Message 9 carries the ranges. Message 0x17 carries the join order. */
    dme_send_control(connection, client, 0x17, 4, &order);
    dme_ping_client(client);
    dme_ping_client(client);
    dme_ping_client(client);
}
/* localdecomp:end dme_assign_client_ranges */
TEXT_FILL(1);
