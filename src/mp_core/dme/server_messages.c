#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_expire_assemblies(void);
extern void dme_register_control_handlers(void);
/* --- end of declarations from other files --- */

extern char *func_00120D28(char *, const char *, u32);
extern SessionApi *dme_session_api;

/* localdecomp:start dme_handle_name */
/* dme_handle_name: Copy name into the connection's 16-byte name field. Return 16 consumed bytes
 * or -1 for no connection. */
s32 dme_handle_name(DmeConnection *connection, s32 unusedIndex, s32 unusedClient, char *name) {
    if (!connection) {
        return -1;
    }
    func_00120D28(connection->name, name, 16);
    return 16;
}
/* localdecomp:end dme_handle_name */

/* localdecomp:start dme_handle_client_leave */
/* dme_handle_client_leave: Remove client from the session on connection when available. Return
 * one byte consumed. */
s32 dme_handle_client_leave(void *connection, s32 unusedIndex, s32 client) {
    if (dme_session_api) {
        dme_session_api->removeClient(connection, client);
    }
    return 1;
}
/* localdecomp:end dme_handle_client_leave */

typedef struct {
    u8 client;
    u8 pad01[7];
    u16 playerObject;
    u16 objectBase;
    u16 objectCount;
    u16 streamBase;
    u16 streamCount;
    u8 pad12[4];
    char name[14];
} ClientUpdate;

extern SessionApi *dme_session_api;
extern char *func_001206F4(char *dst, const char *src);
extern ClientInfo *dme_alloc_client_info(DmeConnection *connection, s32 client);

/* localdecomp:start dme_handle_client_info */
/* dme_handle_client_info: Read client name and object and stream ranges from payload on link.
 * Notify the session when a new record appears. Return the record size. */
s32 dme_handle_client_info(void *link, s32 unusedIndex, s32 unusedClient, void *payload) {
    DmeConnection *connection = link;
    ClientUpdate *message = payload;
    ClientInfo *info = 0;
    s32 target;

    if (!connection) {
        return sizeof(*message);
    }
    if (!connection->local) {
        return sizeof(*message);
    }
    if (connection->local->state == 4 || connection->local->state == 5) {
        target = message->client;
        if ((u32)target >= 256) {
            return sizeof(*message);
        }
        if (dme_session_api) {
            info = dme_session_api->getClient(connection, target);
        }
        if (!info) {
            info = dme_alloc_client_info(connection, target);
            if (!info) {
                return sizeof(*message);
            }
        }
        info->playerObject = message->playerObject;
        info->objectBase = message->objectBase;
        info->objectCount = message->objectCount;
        info->streamBase = message->streamBase;
        info->streamCount = message->streamCount;
        func_001206F4(info->name, message->name);
        if (!info->field00) {
            dme_session_api->updateClient(connection, target);
        }
    }
    return sizeof(*message);
}
/* localdecomp:end dme_handle_client_info */

/* localdecomp:start dme_skip_control_19 */
/* dme_skip_control_19: Return four bytes consumed for class zero record 19. */
s32 dme_skip_control_19(void) {
    return 4;
}
/* localdecomp:end dme_skip_control_19 */

/* localdecomp:start dme_skip_control_20 */
/* dme_skip_control_20: Return eight bytes consumed for class zero record 20. */
s32 dme_skip_control_20(void) {
    return 8;
}
/* localdecomp:end dme_skip_control_20 */

typedef struct {
    u32 time;
    u16 objectBase;
    u16 streamBase;
} StartMessage;

typedef struct {
    u32 time;
    u8 id;
    s8 request;
    u8 pad06[2];
} PingMessage;

typedef void (*PingCallback)(s32, char *, u32, u32, DmeConnection *, s32);

typedef void (*ExternalPingCallback)(s32, char *, u32);

typedef struct {
    u32 address;
    s32 port;
    s32 internal;
    PingCallback callback;
    u32 sent;
    DmeConnection *connection;
    s32 client;
} PingSlot;

typedef struct {
    u8 kind;
    u8 id;
    u16 length;
    u16 count;
    u16 index;
    u8 tag;
    u8 pad09[3];
    u32 total;
    u32 offset;
} Fragment;

typedef struct {
    s32 state;
    u32 count;
    u32 total;
    u32 received;
    DmeConnection *connection;
    s32 client;
    u32 tag;
    u8 kind;
    u8 id;
    u8 pad1e[2];
    u32 time;
    u8 *present;
    u8 *data;
} Assembly;

typedef struct {
    u8 state;
    u8 client;
    u8 joinParam1;
    u8 joinParam2;
    u16 status;
    u8 pad06[2];
    s32 joinOrder;
    s32 connectData;
} ClientStatus;

typedef struct {
    u8 state;
    u8 client;
    u8 first;
    u8 second;
} ClientReply;

extern DmeRuntime *dme_runtime;
extern SessionApi *dme_session_api;
extern PingSlot dme_pending_pings[127];
extern Assembly dme_assemblies[256];
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void dme_print_ipv4(char *dst, u32 addr);
extern s32 dme_get_milliseconds(u32 *time);
extern s32 dme_bind_handler(u32 id, u32 kind, ReceiveHandler handler);
extern s32 dme_lookup_handler(u32 kind, u32 id, ReceiveHandler *out);
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern s32 dme_client_byte(s32 client);
extern s32 dme_send_client_info(DmeConnection *connection, s32 target);
extern s32 dme_answer_lan_query(void *connection, s32 index, s32 client, void *payload);
extern s32 dme_handle_lan_reply(void *connection, s32 index, s32 client, void *payload);
extern void dme_send_client_status(DmeConnection *connection, s32 target);
extern void dme_set_room_time(u32 time);
extern void *dme_alloc_zeroed(u32 size);
extern void dme_free_slot(void *slot);
extern s32 dme_format_ipv4(char *dst, const u8 *address);
extern u32 dme_local_milliseconds(void);
extern u32 dme_room_milliseconds(void);
extern s32 dme_route_message(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data);
extern s32 dme_send_control(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern s32 dme_set_transport_value(DmeConnection *connection, s32 value);
extern s32 dme_handle_hello(void *connection, s32 index, s32 client, void *payload);
extern s32 dme_handle_name(DmeConnection *connection, s32 index, s32 client, char *name);
extern s32 dme_handle_client_leave(void *connection, s32 index, s32 client);
extern s32 dme_handle_client_info(void *connection, s32 index, s32 client, void *payload);
extern s32 dme_skip_control_19(void);
extern s32 dme_skip_control_20(void);
extern Assembly *dme_find_assembly(DmeConnection *connection, s32 client, Fragment *fragment);

/* localdecomp:start dme_handle_session_start */
/* dme_handle_session_start: Apply the host client's start payload to link. Set time and object
 * ranges or complete a pending leave. Return the record size or -1 for missing state. */
s32 dme_handle_session_start(void *link, s32 unusedIndex, s32 client, void *payload) {
    DmeConnection *connection = link;
    StartMessage *message = payload;
    ClientInfo *info;
    SessionEvent event;
    s32 local;

    if (!connection) {
        return -1;
    }
    if ((u32)client >= 256) {
        return -1;
    }
    if (dme_session_api && dme_session_api->running) {
        return sizeof(*message);
    }
    local = connection->index;
    if (local == 256) {
        return -1;
    }
    info = dme_session_api ? dme_session_api->getClient(connection, local) : 0;
    if (!info) {
        return -1;
    }
    if (dme_session_api && dme_session_api->leaving == 1) {
        dme_session_api->leave(connection);
        if (dme_session_api->onLeave) {
            event.status = 7;
            event.user = dme_session_api->leaveUser;
            dme_session_api->onLeave(&event);
            dme_session_api->onLeave = 0;
            dme_session_api->leaveUser = 0;
        }
    } else {
        if (!connection->local) {
            return -1;
        }
        connection->local->state = 4;
        dme_send_client_status(connection, -1);
        if (dme_session_api) {
            dme_session_api->setClient(connection, client);
        }
        if (dme_session_api) {
            dme_session_api->running = 1;
        }
        dme_set_room_time(message->time);
        info->field00 = dme_runtime->time;
        info->objectBase = message->objectBase;
        info->streamBase = message->streamBase;
        dme_send_client_info(connection, -1);
        if (dme_session_api) {
            dme_session_api->activateClient(connection, local);
        }
        dme_set_transport_value(connection, 1);
    }
    return sizeof(*message);
}
/* localdecomp:end dme_handle_session_start */

/* localdecomp:start dme_handle_ping */
/* dme_handle_ping: Answer a ping from client on link or deliver the elapsed time to the
 * callback selected by the payload ID. Return the record size. */
s32 dme_handle_ping(void *link, s32 unusedIndex, s32 client, void *payload) {
    DmeConnection *connection = link;
    PingMessage *message = payload;
    PingMessage reply;
    DmeClient *peer;
    char address[16];
    PingCallback callback;
    u32 elapsed;

    if (message->request) {
        if (!connection || client == 256) {
            return sizeof(*message);
        }
        peer = dme_client_at(connection, client);
        if (!peer) {
            return sizeof(*message);
        }
        if (peer->connected) {
            reply.time = dme_room_milliseconds();
            reply.id = message->id;
            reply.request = 0;
            dme_route_message(-128, connection, client, 0, 1, sizeof(reply), &reply);
        }
    } else {
        dme_local_milliseconds();
        callback = dme_pending_pings[message->id].callback;
        if (callback) {
            elapsed = dme_local_milliseconds() - dme_pending_pings[message->id].sent;
            dme_format_ipv4(address, (u8 *)&dme_pending_pings[message->id].address);
            dme_runtime->address = dme_pending_pings[message->id].address;
            dme_runtime->peerPort = dme_pending_pings[message->id].port;
            if (dme_pending_pings[message->id].internal == 1) {
                callback(0, address, elapsed, message->time,
                         dme_pending_pings[message->id].connection, dme_pending_pings[message->id].client);
            } else {
                ((ExternalPingCallback)callback)(0, address, elapsed);
            }
            dme_pending_pings[message->id].callback = 0;
        }
    }
    return sizeof(*message);
}
/* localdecomp:end dme_handle_ping */

/* localdecomp:start dme_handle_fragment */
/* dme_handle_fragment: Copy payload into the assembly for link and client. Dispatch with index
 * once all parts arrive. Return header plus fragment length or -1 for no link. */
s32 dme_handle_fragment(void *link, s32 index, s32 client, void *payload) {
    DmeConnection *connection = link;
    Fragment *fragment = payload;
    Assembly *entry;
    s32 complete = 1;
    u32 i;

    if (!connection) {
        return -1;
    }
    entry = dme_find_assembly(connection, client, fragment);
    if (entry) {
        func_0011D380(entry->data + fragment->offset, fragment + 1, fragment->length);
        entry->received += fragment->length;
        dme_get_milliseconds(&entry->time);
        entry->present[fragment->index] = 1;
        for (i = 0; i < entry->count; i++) {
            if (!entry->present[i]) {
                complete = 0;
                break;
            }
        }
        /* The presence array tracks fragment numbers independently of byte totals. */
        if (complete) {
            ReceiveHandler handler = 0;

            dme_lookup_handler(fragment->kind, fragment->id, &handler);
            if (handler) {
                handler(connection, index, client, entry->data);
            }
            dme_free_slot(&entry->data);
            dme_free_slot(&entry->present);
            entry->state = 0;
        }
    }
    return sizeof(*fragment) + fragment->length;
}
/* localdecomp:end dme_handle_fragment */

/* localdecomp:start dme_handle_client_status */
/* dme_handle_client_status: Update the peer named in the status payload sent by client on link.
 * Notify once and advance the join exchange. Return record size or -1 if the peer is missing. */
s32 dme_handle_client_status(void *link, s32 unusedIndex, s32 client, void *payload) {
    DmeConnection *connection = link;
    ClientStatus *message = payload;
    DmeClient *peer;
    DmeClient *local;
    char address[16];
    DmeClientEvent event;
    ClientReply reply;
    s32 state;

    if (!connection) {
        return sizeof(*message);
    }
    if ((u32)client >= 256) {
        return sizeof(*message);
    }
    peer = dme_client_at(connection, message->client);
    if (!peer) {
        return -1;
    }
    if (!peer->connected) {
        return sizeof(*message);
    }
    local = connection->local;
    if (!local) {
        return sizeof(*message);
    }
    peer->state = message->state;
    peer->field0c = message->joinParam1;
    peer->field10 = message->joinParam2;
    peer->field14 = message->status;
    if (peer->state == 5) {
        dme_session_api->setClient(connection, message->client);
    }
    if (connection->onConnect && !peer->notified) {
        dme_print_ipv4(address, peer->address);
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.client = message->client;
        event.state = peer->state;
        event.address = address;
        event.user = connection->connectUser;
        event.field10 = message->connectData;
        connection->onConnect(&event);
        peer->notified = 1;
        state = local->state;
        if (state == 3) {
            peer->state = 0;
            reply.state = state;
            reply.client = dme_client_byte(connection->index);
            reply.first = local->field0c;
            reply.second = local->field10;
            dme_send_control(connection, message->client, 21, sizeof(reply), &reply);
            return sizeof(*message);
        }
    }
    if (message->joinOrder) {
        peer->joinOrder = message->joinOrder;
    }
    switch (local->state) {
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        dme_session_api->update(connection, message->client, message->joinParam1, message->joinParam2);
        break;
    case 5:
        if (message->state == 3) {
            dme_session_api->updatePeer(connection, message->client, message->joinParam1, message->joinParam2);
        }
        break;
    }
    return sizeof(*message);
}
/* localdecomp:end dme_handle_client_status */

/* localdecomp:start dme_register_control_handlers */
/* dme_register_control_handlers: Install the fixed class zero handlers for pings, fragments,
 * clients and LAN discovery. Fill session IDs from the optional session interface. */
void dme_register_control_handlers(void) {
    dme_bind_handler(0, 0, (ReceiveHandler)dme_handle_name);
    dme_bind_handler(1, 0, dme_handle_ping);
    dme_bind_handler(2, 0, dme_handle_fragment);
    dme_bind_handler(15, 0, dme_handle_client_info);
    dme_bind_handler(16, 0, dme_handle_hello);
    dme_bind_handler(18, 0, (ReceiveHandler)dme_handle_client_leave);
    dme_bind_handler(19, 0, (ReceiveHandler)dme_skip_control_19);
    dme_bind_handler(20, 0, (ReceiveHandler)dme_skip_control_20);
    dme_bind_handler(22, 0, dme_handle_client_status);
    dme_bind_handler(25, 0, dme_answer_lan_query);
    dme_bind_handler(26, 0, dme_handle_lan_reply);
    if (dme_session_api) {
        dme_bind_handler(3, 0, dme_session_api->handlers[0]);
        dme_bind_handler(4, 0, dme_session_api->handlers[1]);
        dme_bind_handler(5, 0, dme_session_api->handlers[2]);
        dme_bind_handler(9, 0, dme_session_api->handlers[3]);
        dme_bind_handler(10, 0, dme_session_api->handlers[4]);
        dme_bind_handler(11, 0, dme_session_api->handlers[5]);
        dme_bind_handler(12, 0, dme_session_api->handlers[6]);
        dme_bind_handler(13, 0, dme_session_api->handlers[7]);
        dme_bind_handler(14, 0, dme_session_api->handlers[8]);
        dme_bind_handler(21, 0, dme_session_api->handlers[9]);
        dme_bind_handler(23, 0, dme_session_api->handlers[10]);
        dme_bind_handler(24, 0, dme_session_api->handlers[11]);
    }
}
/* localdecomp:end dme_register_control_handlers */

/* localdecomp:start dme_find_assembly */
/* dme_find_assembly: Return the matching assembly for connection, client and fragment or
 * allocate a free slot. Return null on failure. */
Assembly *dme_find_assembly(DmeConnection *connection, s32 client, Fragment *fragment) {
    Assembly *entry = 0;
    s32 available = -1;
    u32 i;

    if ((u32)(client + 1) > 256 && client != 65535) {
        return 0;
    }
    for (i = 0; i < 256; i++) {
        switch (dme_assemblies[i].state) {
        /* An active assembly must match the tag and the original message dimensions. */
        case 2:
            if (connection == dme_assemblies[i].connection &&
                client == dme_assemblies[i].client &&
                fragment->count == dme_assemblies[i].count &&
                fragment->total == dme_assemblies[i].total &&
                fragment->tag == (u8)dme_assemblies[i].tag &&
                fragment->kind == dme_assemblies[i].kind &&
                fragment->id == dme_assemblies[i].id) {
                entry = &dme_assemblies[i];
            }
            break;
        case 0:
            if (available == -1) {
                available = i;
            }
            break;
        default:
            dme_free_slot(&dme_assemblies[i].data);
            dme_free_slot(&dme_assemblies[i].present);
            dme_assemblies[i].state = 0;
            if (available == -1) {
                available = i;
            }
        }
    }
    if (!entry && available != -1) {
        entry = &dme_assemblies[available];
        entry->state = 2;
        entry->count = fragment->count;
        entry->total = fragment->total;
        entry->connection = connection;
        entry->client = client;
        entry->received = 0;
        entry->tag = fragment->tag;
        entry->kind = fragment->kind;
        entry->id = fragment->id;
        entry->data = dme_alloc_zeroed(fragment->total);
        entry->present = dme_alloc_zeroed(fragment->count);
        if (!entry->data || !entry->present) {
            dme_free_slot(&entry->data);
            dme_free_slot(&entry->present);
            entry->state = 0;
            entry = 0;
        }
    }
    return entry;
}
/* localdecomp:end dme_find_assembly */

/* localdecomp:start dme_expire_assemblies */
/* dme_expire_assemblies: Free payload and presence buffers after 30 seconds without another
 * fragment. Return zero. */
s32 dme_expire_assemblies(void) {
    u32 now;
    u32 i;

    dme_get_milliseconds(&now);
    for (i = 0; i < 256; i++) {
        if (dme_assemblies[i].state == 2 && now - dme_assemblies[i].time > 30000) {
            dme_free_slot(&dme_assemblies[i].data);
            dme_free_slot(&dme_assemblies[i].present);
            dme_assemblies[i].state = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_expire_assemblies */
