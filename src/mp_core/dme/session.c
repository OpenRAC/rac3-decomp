#include "common.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_init_session_api(void);
extern s32 dme_send_to_recipients(s8 channel, DmeConnection *session, u32 type, u32 code, s32 size, void *data, DmeRecipients *recipients);
/* --- end of declarations from other files --- */

extern s32 dme_send_object_changes_ex(s32, s32, s32);

/* localdecomp:start dme_send_object_changes */
/* dme_send_object_changes: Return the result of sending the changed fields of objectId with no
 * extra flags or forced refresh. */
s32 dme_send_object_changes(void *objectId) {
    return dme_send_object_changes_ex(objectId, 0, 0);
}
/* localdecomp:end dme_send_object_changes */

/* localdecomp:start dme_publish_objects */
/* NetObject (structs/mp_dme.h) with the words at 0x30, 0x34 and 0x38 named. Naming them in
   mp_dme.h changes the code gcc 2.96 gives 0014E418 in 14BDB0.c. */
typedef struct {
    u8 pad00[4];
    s32 owner;
    s32 creator;
    u8 pad0c[0x30 - 0x0C];
    u32 refreshInterval;
    u32 lastSent;
    void **copies;
} NetObjectTimes_171B78;

extern SessionApi dme_session_state;
extern DmeRuntime *dme_runtime;
extern void *dme_object_at(u32);
extern ClientInfo *dme_get_client_info(DmeConnection *, s32);
extern s32 dme_send_object_changes_ex(s32, s32, s32);
extern void dme_send_full_object(s32, s32);

/* dme_publish_objects: Publish live objects owned by this client and unowned objects it created.
 * Broadcast the first copy and overdue refreshes. Otherwise send a full copy to each new client
 * before publishing changes. */
void dme_publish_objects(void) {
    DmeConnection *connection = dme_session_state.connection;
    NetObjectTimes_171B78 *object;
    NetObjectTimes_171B78 *copy;
    s32 localClient;
    s32 objectId;
    s32 client;

    if (connection == 0)
        return;
    localClient = connection->index;
    if ((u32)localClient >= 256)
        return;
    for (objectId = 0; objectId < dme_session_state.fielddc; objectId++) {
        if (dme_session_state.objectState.states[objectId] != 2)
            continue;
        object = (NetObjectTimes_171B78 *)dme_object_at(objectId);
        if (object == 0)
            continue;
        if (localClient != object->owner && (object->owner != -1 || localClient != object->creator))
            continue;
        if (object->lastSent == 0 ||
            (object->refreshInterval != 0 && object->lastSent + object->refreshInterval < dme_runtime->time)) {
            dme_send_full_object(-1, objectId);
            continue;
        }
        for (client = 0; client < connection->capacity; client++) {
            if (dme_get_client_info(connection, client) == 0)
                continue;
            copy = (NetObjectTimes_171B78 *)dme_object_at(objectId);
            if (copy == 0)
                continue;
            if (client == localClient)
                continue;
            if (copy->copies[client] != 0)
                continue;
            dme_send_full_object(client, objectId);
        }
        dme_send_object_changes_ex(objectId, 0, 0);
    }
}
/* localdecomp:end dme_publish_objects */

typedef struct {
    u8 pad00[0x408];
    u32 host;
} HostConnection_171D18;

/* localdecomp:start dme_set_session_host */
/* dme_set_session_host: Store hostId in connection. Return 0 or 23 for a null connection. */
s32 dme_set_session_host(HostConnection_171D18 *connection, u32 hostId) {
    if (!connection) {
        return 23;
    }
    connection->host = hostId;
    return 0;
}
/* localdecomp:end dme_set_session_host */

extern SessionApi dme_session_state;
extern SessionApi *dme_session_api;
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);

/* localdecomp:start dme_finish_session_join */
/* dme_finish_session_join: Signal success once the local member or host and all connected peers
 * have left the initial state. Return 8 for missing local data, otherwise 0 even while waiting. */
s32 dme_finish_session_join(void) {
    DmeConnection *connection = dme_session_state.connection;
    DmeClient *local;
    DmeClient *client;
    SessionEvent event;
    s32 clientId = 0;

    if (connection == 0) {
        return 0;
    }
    if (dme_session_api->count == 0) {
        local = connection->local;
        if (local == 0) {
            return 8;
        }
        /* States 4 and 5 identify a member and the host. */
        if ((u32)(local->state - 4) >= 2) {
            return 0;
        }
        for (clientId = 0; clientId < 256; clientId++) {
            if (clientId == connection->index) {
                continue;
            }
            client = dme_client_at(connection, clientId);
            if (client == 0) {
                continue;
            }
            if (client->connected != 1) {
                continue;
            }
            if (client->state == 0) {
                return 0;
            }
        }
        dme_session_api->count = 1;
        if (dme_session_state.onLeave != 0) {
            event.status = 0;
            event.user = dme_session_state.leaveUser;
            dme_session_state.onLeave(&event);
            dme_session_state.onLeave = 0;
            dme_session_state.leaveUser = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_finish_session_join */

extern SessionApi dme_session_state;
extern void dme_free_slot(void *);
extern s32 dme_ring_destroy(DmeRing *);

/* localdecomp:start dme_free_stream_storage */
/* dme_free_stream_storage: Release data and ring storage for all 2048 session streams. Return 0
 * even if the table is absent. */
s32 dme_free_stream_storage(void) {
    u32 streamId;

    if (!dme_session_state.sessionData) {
        return 0;
    }

    for (streamId = 0; streamId < 0x800; streamId++) {
        if (((ObjectSlot *)dme_session_state.sessionData)[streamId].destination) {
            dme_free_slot(&((ObjectSlot *)dme_session_state.sessionData)[streamId].destination);
        }
        if (&((ObjectSlot *)dme_session_state.sessionData)[streamId].buffer != 0) {
            dme_ring_destroy(&((ObjectSlot *)dme_session_state.sessionData)[streamId].buffer);
        }
    }
    return 0;
}
/* localdecomp:end dme_free_stream_storage */

/* localdecomp:start dme_leave_session */
/* Words 0xF8..0x10C of the session interface. mp_dme.h keeps 0xF8 and 0xFC as padding: naming them
 * there changes how ee-gcc 2.96 compiles 14BDB0.c. */
typedef struct {
    u8 pad00[0xF8];
    void *onClient;
    void *clientUser;
    void *onHostChange;
    void *hostUser;
    s32 running;
    s32 joinComplete;
} SessionTail_171EE8;
/* The connection is the first member of an owner session (173558.c's RequestSession). */
typedef struct {
    DmeConnection connection;
    void (*onOwnerChange)(void *event);
    void *ownerContext;
    s32 (*onOwnerRequest)(void *request);
    void *requestContext;
} OwnerSession_171EE8;
extern SessionTail_171EE8 *dme_session_api_00171EE8;
extern SessionApi dme_session_state;
extern s32 dme_set_transport_value(DmeConnection *connection, s32 value);
extern s32 dme_client_byte(s32 client);
extern s32 dme_send_control(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern s32 dme_free_stream_storage(void);
extern s32 dme_clear_objects(void);
extern void dme_clear_client_info(DmeConnection *connection);
extern void dme_send_client_status(DmeConnection *connection, s32 target);
extern DmeConnection *dme_connection_at(u32 slot);
extern s32 dme_set_session_host(HostConnection_171D18 *, u32);

/* dme_leave_session: Announce departure from connection with message 0x12. Drop the objects,
 * reset the local client to state 2 and clear the hosts and session callbacks. Return 23 for a
 * missing connection or local client, otherwise 0. */
s32 dme_leave_session(DmeConnection *connection) {
    u8 message;
    DmeClient *local;
    DmeConnection *listedConnection;
    s32 connectionIndex;

    if (connection == 0) {
        return 23;
    }
    dme_set_transport_value(connection, 0);
    message = dme_client_byte(connection->index);
    dme_send_control(connection, -1, 0x12, 1, &message);
    dme_free_stream_storage();
    dme_clear_objects();
    dme_clear_client_info(connection);
    dme_session_state.connection = 0;
    dme_session_api_00171EE8->running = 0;
    dme_session_api_00171EE8->joinComplete = 0;
    local = connection->local;
    if (local == 0) {
        return 23;
    }
    local->state = 2;
    local->field0c = 0;
    local->field10 = 0;
    dme_send_client_status(connection, -1);
    for (connectionIndex = 0; connectionIndex < 4; connectionIndex++) {
        listedConnection = dme_connection_at(connectionIndex);
        if (listedConnection != 0) {
            /* 256 means that no client is host. */
            dme_set_session_host(listedConnection, 256);
            ((OwnerSession_171EE8 *)connection)->onOwnerChange = 0;
            ((OwnerSession_171EE8 *)connection)->ownerContext = 0;
            ((OwnerSession_171EE8 *)connection)->onOwnerRequest = 0;
            ((OwnerSession_171EE8 *)connection)->requestContext = 0;
        }
    }
    dme_session_state.fielddc = 0;
    dme_session_state.onLeave = 0;
    dme_session_state.leaveUser = 0;
    dme_session_api_00171EE8->onClient = 0;
    dme_session_api_00171EE8->clientUser = 0;
    dme_session_api_00171EE8->onHostChange = 0;
    dme_session_api_00171EE8->hostUser = 0;
    return 0;
}
/* localdecomp:end dme_leave_session */

extern ClientInfo *dme_get_client_info(DmeConnection *, s32);
extern ClientInfo *dme_alloc_client_info(DmeConnection *, s32);
extern s32 dme_send_client_info(DmeConnection *, s32);
extern void dme_reserve_client_slots(ClientInfo *);

/* localdecomp:start dme_activate_client */
/* dme_activate_client: Find or allocate clientId on connection, clear its player association and
 * reserve its object and stream ranges. Broadcast the local record. */
void dme_activate_client(DmeConnection *connection, s32 clientId) {
    ClientInfo *entry;

    entry = dme_get_client_info(connection, clientId);
    if (entry == 0) {
        entry = dme_alloc_client_info(connection, clientId);
        if (entry == 0) {
            return;
        }
    }

    /* The sentinel lies just beyond the object table. */
    entry->playerObject = 0x1000;
    dme_send_client_info(connection, -1);
    dme_reserve_client_slots(entry);
}
/* localdecomp:end dme_activate_client */

typedef struct {
    s32 eventType;
    DmeConnection *connection;
    s32 client;
    void *user;
} ClientEvent_1720B0;

typedef struct {
    u8 pad00[0xF8];
    void (*onClient)(ClientEvent_1720B0 *event);
    void *clientUser;
} Session_1720B0;

extern DmeRuntime *dme_runtime;
extern Session_1720B0 *dme_session_api_001720B0;
extern ClientInfo *dme_get_client_info(DmeConnection *connection, s32 client);
extern ClientInfo *dme_alloc_client_info(DmeConnection *connection, s32 client);
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern void dme_reserve_client_slots(ClientInfo *);
extern s32 dme_send_client_info(DmeConnection *connection, s32 target);

/* localdecomp:start dme_notify_client_join */
/* dme_notify_client_join: Record the join time for client on connection, reserve its slots and
 * report event 0 before sending it the local record. */
void dme_notify_client_join(DmeConnection *connection, u32 client) {
    ClientInfo *info;
    ClientEvent_1720B0 event;

    if (client >= 0x100) {
        return;
    }
    if (connection == 0) {
        return;
    }
    info = dme_get_client_info(connection, client);
    if (info == 0) {
        info = dme_alloc_client_info(connection, client);
    }
    if (dme_client_at(connection, client) == 0) {
        return;
    }
    info->field00 = dme_runtime->time;
    dme_reserve_client_slots(info);
    if (dme_session_api_001720B0->onClient != 0) {
        event.eventType = 0;
        event.connection = connection;
        event.client = client;
        event.user = dme_session_api_001720B0->clientUser;
        dme_session_api_001720B0->onClient(&event);
    }
    dme_send_client_info(connection, client);
}
/* localdecomp:end dme_notify_client_join */

extern SessionApi dme_session_state;
extern ObjectSlot *dme_stream_at(u32);

/* localdecomp:start dme_reserve_client_slots */
/* dme_reserve_client_slots: Mark the object and stream IDs assigned by range as reserved. Keep
 * object slots already in use. */
void dme_reserve_client_slots(ClientInfo *range) {
    s32 objectOffset;
    u32 streamOffset;
    s8 *slotState;
    ObjectSlot *entry;

    if (range != 0) {
        if ((s32)range->objectBase < 0x1000) {
            objectOffset = 0;
            while (objectOffset < (s32)range->objectCount) {
                u32 offset = (u32)objectOffset + range->objectBase + 0x110U;
                slotState = (s8 *)&dme_session_state + offset;
                if (*slotState == 0)
                    *slotState = 1;
                ++objectOffset;
            }
        }

        if (range->streamBase >= 0x800U) {
            return;
        }

        streamOffset = 0;
        while (streamOffset < range->streamCount) {
            entry = dme_stream_at(streamOffset + range->streamBase);
            if (entry != 0)
                entry->state = 1;
            ++streamOffset;
        }
    }
}
/* localdecomp:end dme_reserve_client_slots */

/* localdecomp:start dme_init_session_api */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 188 diffs: the shape is retail's (nine saved registers loaded with function
 * addresses ahead of the 51 table stores, sd saves), but the order of the stores and which
 * registers hold which address are not; storing the table in offset order is no closer. Retail's
 * instructions, with symbol names. */
#if 0 /* C version (188 diffs) */
typedef void (*ApiFn_172248)(void);

typedef struct {
    ApiFn_172248 fn[51];
    u8 padCC[0xDC - 0xCC];
    s32 objectLimit;
    s32 streamStorage;
    s32 lastPing;
    u8 padE8[0xF4 - 0xE8];
    s32 joinContext;
    u8 padF8[4];
    s32 clientContext;
    s32 onHostChange;
    s32 hostContext;
    s32 running;
    s32 joinComplete;
} SessionDispatch_172248;

extern SessionDispatch_172248 dme_session_state_00172248;
extern SessionDispatch_172248 *dme_session_api_00172248;

extern void dme_get_client_info(void);
extern void dme_handle_session_start(void);
extern void *dme_object_at(u32);
extern void dme_count_local_objects(void);
extern void dme_stream_at(void);
extern void dme_read_host_index(void);
extern void dme_notify_object_update(void);
extern void dme_destroy_object(void);
extern void dme_remove_object(void);
extern void dme_clear_objects(void);
extern void dme_session_join_request(void);
extern void dme_request_object(void);
extern void dme_create_local_object(void);
extern void dme_create_local_stream(void);
extern void dme_activate_stream(void);
extern void dme_claim_object(void);
extern void dme_release_object_owner(void);
extern void dme_send_full_object(void);
extern void dme_write_stream(void);
extern void dme_stream_free_space(void);
extern void dme_flush_streams(void);
extern void dme_send_object_changes(void);
extern void dme_publish_objects(void);
extern s32 dme_set_session_host(HostConnection_171D18 *, u32);
extern void dme_finish_session_join(void);
extern void dme_leave_session(void);
extern void dme_activate_client(void);
extern void dme_notify_client_join(void);

/* dme_init_session_api: Install object, stream and membership operations and receive handlers.
 * Return the address of the initialized session table. */
s32 dme_init_session_api(void) {
    extern void dme_set_player_object_impl(void);
    extern void dme_remove_session_client(void);
    extern void dme_receive_object_destroy(void);
    extern void dme_start_host_session(void);
    extern void dme_receive_object_create(void);
    extern void dme_receive_object_changes(void);
    extern void dme_receive_owner_request(void);
    extern void dme_receive_owner_reply(void);
    extern void dme_receive_owner_release(void);
    extern void dme_receive_stream_chunk(void);
    extern void dme_receive_stream_close(void);
    extern void dme_receive_join_state(void);
    extern void dme_receive_join_order(void);
    extern void dme_receive_peer_config(void);
    extern void dme_reserve_object_range(void);
    extern void dme_assign_client_ranges(void);
    extern void dme_begin_object_layout(void);
    extern void dme_register_object_field(void);
    extern void dme_register_object_type(void);
    extern void dme_register_session_value(void);
    extern void dme_set_object_callbacks_impl(void);
    extern void dme_register_stream_type(void);
    SessionDispatch_172248 *api = &dme_session_state_00172248;

    api->fn[0] = (ApiFn_172248)dme_stream_free_space;
    api->fn[1] = (ApiFn_172248)dme_write_stream;
    api->fn[2] = (ApiFn_172248)dme_remove_session_client;
    api->fn[3] = (ApiFn_172248)dme_activate_client;
    api->fn[4] = (ApiFn_172248)dme_activate_stream;
    api->fn[5] = (ApiFn_172248)dme_create_local_stream;
    api->fn[6] = (ApiFn_172248)dme_count_local_objects;
    api->fn[7] = (ApiFn_172248)dme_leave_session;
    api->fn[8] = (ApiFn_172248)dme_register_stream_type;
    api->fn[9] = (ApiFn_172248)dme_notify_client_join;
    api->fn[10] = (ApiFn_172248)dme_object_at;
    api->fn[11] = (ApiFn_172248)dme_session_join_request;
    api->fn[12] = (ApiFn_172248)dme_read_host_index;
    api->fn[13] = (ApiFn_172248)dme_stream_at;
    api->fn[14] = (ApiFn_172248)dme_destroy_object;
    api->fn[15] = (ApiFn_172248)dme_notify_object_update;
    api->fn[16] = (ApiFn_172248)dme_reserve_object_range;
    api->fn[17] = (ApiFn_172248)dme_set_session_host;
    api->fn[18] = (ApiFn_172248)dme_get_client_info;
    api->fn[20] = (ApiFn_172248)dme_begin_object_layout;
    api->fn[21] = (ApiFn_172248)dme_register_object_field;
    api->fn[22] = (ApiFn_172248)dme_register_object_type;
    api->fn[23] = (ApiFn_172248)dme_set_object_callbacks_impl;
    api->fn[24] = (ApiFn_172248)dme_register_session_value;
    api->fn[25] = (ApiFn_172248)dme_create_local_object;
    api->fn[26] = (ApiFn_172248)dme_request_object;
    api->fn[27] = (ApiFn_172248)dme_send_full_object;
    api->fn[28] = (ApiFn_172248)dme_set_player_object_impl;
    api->fn[29] = (ApiFn_172248)dme_remove_object;
    api->fn[30] = (ApiFn_172248)dme_claim_object;
    api->fn[31] = (ApiFn_172248)dme_release_object_owner;
    api->fn[32] = (ApiFn_172248)dme_start_host_session;
    api->fn[33] = (ApiFn_172248)dme_publish_objects;
    api->fn[34] = (ApiFn_172248)dme_flush_streams;
    api->fn[35] = (ApiFn_172248)dme_finish_session_join;
    dme_session_api_00172248 = api;
    api->fn[36] = (ApiFn_172248)dme_clear_objects;
    api->fn[37] = (ApiFn_172248)dme_assign_client_ranges;
    api->objectLimit = 0;
    api->fn[38] = (ApiFn_172248)dme_receive_object_changes;
    api->streamStorage = 0;
    api->fn[39] = (ApiFn_172248)dme_receive_object_create;
    api->lastPing = 0;
    api->fn[40] = (ApiFn_172248)dme_receive_stream_close;
    api->joinContext = 0;
    api->fn[41] = (ApiFn_172248)dme_handle_session_start;
    api->clientContext = 0;
    api->fn[42] = (ApiFn_172248)dme_receive_object_destroy;
    api->onHostChange = 0;
    api->fn[43] = (ApiFn_172248)dme_receive_owner_request;
    api->hostContext = 0;
    api->fn[44] = (ApiFn_172248)dme_receive_owner_reply;
    api->fn[45] = (ApiFn_172248)dme_receive_owner_release;
    api->fn[46] = (ApiFn_172248)dme_receive_stream_chunk;
    api->fn[47] = (ApiFn_172248)dme_receive_join_state;
    api->fn[48] = (ApiFn_172248)dme_receive_join_order;
    api->fn[49] = (ApiFn_172248)dme_receive_peer_config;
    api->fn[50] = (ApiFn_172248)dme_send_object_changes;
    api->running = 0;
    api->joinComplete = 0;
    return (s32)api;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_init_session_api\n"
    ".ent dme_init_session_api\n"
    "dme_init_session_api:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	lui $2, %hi(dme_session_state_short)\n"
    "	lui $3, %hi(dme_activate_stream)\n"
    "	addiu $2, $2, %lo(dme_session_state_short)\n"
    "	addiu $sp, $sp, -0x50\n"
    "	addiu $3, $3, %lo(dme_activate_stream)\n"
    "	sd $16, 0x0($sp)\n"
    "	sd $17, 0x8($sp)\n"
    "	lui $17, %hi(dme_reserve_object_range)\n"
    "	sd $18, 0x10($sp)\n"
    "	lui $18, %hi(dme_read_host_index)\n"
    "	sd $19, 0x18($sp)\n"
    "	lui $19, %hi(dme_set_session_host)\n"
    "	sd $20, 0x20($sp)\n"
    "	lui $20, %hi(dme_get_client_info)\n"
    "	sd $21, 0x28($sp)\n"
    "	lui $21, %hi(dme_begin_object_layout)\n"
    "	sd $22, 0x30($sp)\n"
    "	lui $22, %hi(dme_register_object_field)\n"
    "	sd $23, 0x38($sp)\n"
    "	lui $23, %hi(dme_register_object_type)\n"
    "	sd $fp, 0x40($sp)\n"
    "	lui $fp, %hi(dme_session_api_short)\n"
    "	sw $3, 0x10($2)\n"
    "	lui $3, %hi(dme_notify_client_join)\n"
    "	addiu $3, $3, %lo(dme_notify_client_join)\n"
    "	lui $8, %hi(dme_stream_free_space)\n"
    "	sw $3, 0x24($2)\n"
    "	lui $3, %hi(dme_create_local_object)\n"
    "	lui $9, %hi(dme_write_stream)\n"
    "	lui $10, %hi(dme_remove_session_client)\n"
    "	lui $11, %hi(dme_activate_client)\n"
    "	lui $4, %hi(dme_create_local_stream)\n"
    "	lui $5, %hi(dme_count_local_objects)\n"
    "	lui $6, %hi(dme_leave_session)\n"
    "	lui $7, %hi(dme_register_stream_type)\n"
    "	lui $12, %hi(dme_object_at)\n"
    "	lui $13, %hi(dme_session_join_request)\n"
    "	lui $14, %hi(dme_stream_at)\n"
    "	lui $15, %hi(dme_destroy_object)\n"
    "	lui $16, %hi(dme_notify_object_update)\n"
    "	lui $24, %hi(dme_set_object_callbacks_impl)\n"
    "	lui $25, %hi(dme_register_session_value)\n"
    "	addiu $8, $8, %lo(dme_stream_free_space)\n"
    "	addiu $9, $9, %lo(dme_write_stream)\n"
    "	addiu $10, $10, %lo(dme_remove_session_client)\n"
    "	addiu $11, $11, %lo(dme_activate_client)\n"
    "	addiu $4, $4, %lo(dme_create_local_stream)\n"
    "	addiu $5, $5, %lo(dme_count_local_objects)\n"
    "	addiu $6, $6, %lo(dme_leave_session)\n"
    "	addiu $7, $7, %lo(dme_register_stream_type)\n"
    "	addiu $12, $12, %lo(dme_object_at)\n"
    "	addiu $13, $13, %lo(dme_session_join_request)\n"
    "	addiu $14, $14, %lo(dme_stream_at)\n"
    "	addiu $15, $15, %lo(dme_destroy_object)\n"
    "	addiu $16, $16, %lo(dme_notify_object_update)\n"
    "	addiu $17, $17, %lo(dme_reserve_object_range)\n"
    "	addiu $18, $18, %lo(dme_read_host_index)\n"
    "	addiu $19, $19, %lo(dme_set_session_host)\n"
    "	addiu $20, $20, %lo(dme_get_client_info)\n"
    "	addiu $21, $21, %lo(dme_begin_object_layout)\n"
    "	addiu $22, $22, %lo(dme_register_object_field)\n"
    "	addiu $23, $23, %lo(dme_register_object_type)\n"
    "	addiu $24, $24, %lo(dme_set_object_callbacks_impl)\n"
    "	addiu $25, $25, %lo(dme_register_session_value)\n"
    "	addiu $3, $3, %lo(dme_create_local_object)\n"
    "	sw $16, 0x3C($2)\n"
    "	sw $17, 0x40($2)\n"
    "	sw $18, 0x30($2)\n"
    "	sw $19, 0x44($2)\n"
    "	sw $20, 0x48($2)\n"
    "	sw $21, 0x50($2)\n"
    "	sw $22, 0x54($2)\n"
    "	sw $23, 0x58($2)\n"
    "	sw $8, 0x0($2)\n"
    "	sw $9, 0x4($2)\n"
    "	sw $10, 0x8($2)\n"
    "	sw $11, 0xC($2)\n"
    "	sw $4, 0x14($2)\n"
    "	sw $5, 0x18($2)\n"
    "	sw $6, 0x1C($2)\n"
    "	sw $7, 0x20($2)\n"
    "	sw $12, 0x28($2)\n"
    "	sw $13, 0x2C($2)\n"
    "	sw $14, 0x34($2)\n"
    "	sw $15, 0x38($2)\n"
    "	sw $24, 0x5C($2)\n"
    "	sw $25, 0x60($2)\n"
    "	sw $3, 0x64($2)\n"
    "	lui $3, %hi(dme_request_object)\n"
    "	addiu $3, $3, %lo(dme_request_object)\n"
    "	sw $3, 0x68($2)\n"
    "	lui $3, %hi(dme_send_full_object)\n"
    "	addiu $3, $3, %lo(dme_send_full_object)\n"
    "	sw $3, 0x6C($2)\n"
    "	lui $3, %hi(dme_set_player_object_impl)\n"
    "	addiu $3, $3, %lo(dme_set_player_object_impl)\n"
    "	sw $3, 0x70($2)\n"
    "	lui $3, %hi(dme_remove_object)\n"
    "	addiu $3, $3, %lo(dme_remove_object)\n"
    "	sw $3, 0x74($2)\n"
    "	lui $3, %hi(dme_claim_object)\n"
    "	addiu $3, $3, %lo(dme_claim_object)\n"
    "	sw $3, 0x78($2)\n"
    "	lui $3, %hi(dme_release_object_owner)\n"
    "	addiu $3, $3, %lo(dme_release_object_owner)\n"
    "	sw $3, 0x7C($2)\n"
    "	lui $3, %hi(dme_start_host_session)\n"
    "	addiu $3, $3, %lo(dme_start_host_session)\n"
    "	sw $3, 0x80($2)\n"
    "	lui $3, %hi(dme_publish_objects)\n"
    "	addiu $3, $3, %lo(dme_publish_objects)\n"
    "	sw $3, 0x84($2)\n"
    "	lui $3, %hi(dme_flush_streams)\n"
    "	addiu $3, $3, %lo(dme_flush_streams)\n"
    "	sw $3, 0x88($2)\n"
    "	lui $3, %hi(dme_finish_session_join)\n"
    "	addiu $3, $3, %lo(dme_finish_session_join)\n"
    "	sw $2, %lo(dme_session_api_short)($fp)\n"
    "	sw $3, 0x8C($2)\n"
    "	lui $3, %hi(dme_clear_objects)\n"
    "	addiu $3, $3, %lo(dme_clear_objects)\n"
    "	sw $0, 0xDC($2)\n"
    "	sw $3, 0x90($2)\n"
    "	lui $3, %hi(dme_assign_client_ranges)\n"
    "	addiu $3, $3, %lo(dme_assign_client_ranges)\n"
    "	sw $0, 0xE0($2)\n"
    "	sw $3, 0x94($2)\n"
    "	lui $3, %hi(dme_receive_object_changes)\n"
    "	addiu $3, $3, %lo(dme_receive_object_changes)\n"
    "	sw $0, 0xE4($2)\n"
    "	sw $3, 0x98($2)\n"
    "	lui $3, %hi(dme_receive_object_create)\n"
    "	addiu $3, $3, %lo(dme_receive_object_create)\n"
    "	sw $0, 0xF4($2)\n"
    "	sw $3, 0x9C($2)\n"
    "	lui $3, %hi(dme_receive_stream_close)\n"
    "	addiu $3, $3, %lo(dme_receive_stream_close)\n"
    "	sw $0, 0xFC($2)\n"
    "	sw $3, 0xA0($2)\n"
    "	lui $3, %hi(dme_handle_session_start)\n"
    "	addiu $3, $3, %lo(dme_handle_session_start)\n"
    "	sw $0, 0x100($2)\n"
    "	sw $3, 0xA4($2)\n"
    "	lui $3, %hi(dme_receive_object_destroy)\n"
    "	addiu $3, $3, %lo(dme_receive_object_destroy)\n"
    "	sw $0, 0x104($2)\n"
    "	sw $3, 0xA8($2)\n"
    "	lui $3, %hi(dme_receive_owner_request)\n"
    "	addiu $3, $3, %lo(dme_receive_owner_request)\n"
    "	sw $3, 0xAC($2)\n"
    "	lui $3, %hi(dme_receive_owner_reply)\n"
    "	addiu $3, $3, %lo(dme_receive_owner_reply)\n"
    "	sw $3, 0xB0($2)\n"
    "	lui $3, %hi(dme_receive_owner_release)\n"
    "	addiu $3, $3, %lo(dme_receive_owner_release)\n"
    "	sw $3, 0xB4($2)\n"
    "	lui $3, %hi(dme_receive_stream_chunk)\n"
    "	addiu $3, $3, %lo(dme_receive_stream_chunk)\n"
    "	sw $3, 0xB8($2)\n"
    "	lui $3, %hi(dme_receive_join_state)\n"
    "	addiu $3, $3, %lo(dme_receive_join_state)\n"
    "	sw $3, 0xBC($2)\n"
    "	lui $3, %hi(dme_receive_join_order)\n"
    "	addiu $3, $3, %lo(dme_receive_join_order)\n"
    "	sw $3, 0xC0($2)\n"
    "	lui $3, %hi(dme_receive_peer_config)\n"
    "	addiu $3, $3, %lo(dme_receive_peer_config)\n"
    "	sw $3, 0xC4($2)\n"
    "	lui $3, %hi(dme_send_object_changes)\n"
    "	addiu $3, $3, %lo(dme_send_object_changes)\n"
    "	sw $3, 0xC8($2)\n"
    "	sw $0, 0x108($2)\n"
    "	ld $16, 0x0($sp)\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $20, 0x20($sp)\n"
    "	ld $21, 0x28($sp)\n"
    "	ld $22, 0x30($sp)\n"
    "	ld $23, 0x38($sp)\n"
    "	ld $fp, 0x40($sp)\n"
    "	sw $0, 0x10C($2)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_init_session_api\n"
);
#endif
/* localdecomp:end dme_init_session_api */

extern DmeConnection *dme_session_connection;
extern ClientInfo *dme_get_client_info(DmeConnection *, s32);
extern void *dme_object_at(u32);
extern s32 dme_send_client_info(DmeConnection *, s32);

/* localdecomp:start dme_set_player_object_impl */
/* dme_set_player_object_impl: Associate locally owned playerId with this client and broadcast the
 * record. Return 0 on success or a session, slot or ownership error. */
s32 dme_set_player_object_impl(s32 playerId) {
    DmeConnection *session = dme_session_connection;
    ClientInfo *slot;
    NetObject *player;

    if (!session) {
        return 8;
    }
    slot = dme_get_client_info(session, session->index);
    if (!slot) {
        return 21;
    }
    player = dme_object_at(playerId);
    if (!player) {
        return 30;
    }
    if (player->owner != session->index) {
        return 8;
    }
    slot->playerObject = playerId;
    dme_send_client_info(session, -1);
    return 0;
}
/* localdecomp:end dme_set_player_object_impl */

/* What 001725C0 passes to SessionApi.onClientLeave. */
typedef struct {
    s32 type;
    DmeConnection *connection;
    s32 client;
    void *user;
} ClientLeaveEvent;

extern SessionApi dme_session_state;
extern SessionApi *dme_session_api;
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern ClientInfo *dme_get_client_info(DmeConnection *connection, s32 index);
extern s32 dme_read_host_index(s32 *out, DmeConnection *connection);
extern s32 dme_elect_session_host(DmeConnection *connection, u32 self, s32 *host);
extern void *dme_object_at(u32);
extern void dme_notify_object_update(s32 creator, s32 id, s32 index);
extern s32 dme_destroy_object(s32 index);
extern ObjectSlot *dme_stream_at(u32 index);
extern void dme_free_slot(void *address);
extern void dme_free_client_info(DmeConnection *connection, s32 index);

/* localdecomp:start dme_remove_session_client */
/* dme_remove_session_client: Remove client from connection, elect a replacement host if needed
 * and notify the game. Reclaim its object and stream slots and drop or reassign its objects. */
void dme_remove_session_client(DmeConnection *connection, s32 client) {
    ClientLeaveEvent event;
    s32 host;
    s32 nextHost = 0x100;
    DmeClient *peer;
    ClientInfo *info;
    NetObject *entry;
    ObjectSlot *slot;
    s32 i;

    if (connection == 0) {
        return;
    }
    if (connection != dme_session_state.connection) {
        return;
    }
    peer = dme_client_at(connection, client);
    if (peer == 0) {
        return;
    }
    peer->field0c = 0;
    peer->state = 2;
    peer->field10 = 0;
    info = dme_get_client_info(connection, client);
    if (info == 0) {
        return;
    }
    dme_read_host_index(&host, connection);
    nextHost = host;
    if (client == host) {
        if (dme_elect_session_host(connection, client, &nextHost) != 0) {
            return;
        }
        if (nextHost == 0x100) {
            return;
        }
    }
    if (dme_session_api->onClientLeave != 0) {
        event.type = 1;
        event.user = dme_session_api->clientLeaveUser;
        event.connection = connection;
        event.client = client;
        dme_session_api->onClientLeave(&event);
    }
    for (i = 0; i < dme_session_state.fielddc; i++) {
        if (dme_session_state.objectState.states[i] != 2) {
            continue;
        }
        entry = dme_object_at(i);
        if (entry == 0) {
            continue;
        }
        ((s32 *)entry->resource38)[client] = 0;
        if (entry->creator == client) {
            s32 *creator = &entry->creator;
            /* Objects in states 3 and 4 survive their creator. */
            if ((u8)(entry->state - 3) < 2) {
                dme_read_host_index(creator, connection);
                if (entry->owner == client) {
                    entry->owner = -1;
                    dme_notify_object_update(-1, i, -2);
                }
            } else {
                dme_destroy_object(i);
                dme_session_state.objectState.states[i] = 0;
            }
        } else if (entry->owner == client) {
            entry->owner = -1;
            dme_notify_object_update(-1, i, -2);
        }
    }
    for (i = info->objectBase; i < (s32)(info->objectBase + info->objectCount); i++) {
        if (dme_session_state.objectState.states[i] == 1) {
            dme_session_state.objectState.states[i] = 0;
        }
    }
    if (info->streamBase < 0x800) {
        for (i = 0; i < info->streamCount; i++) {
            slot = dme_stream_at(i + info->streamBase);
            if (slot != 0) {
                if (slot->state == 2 && slot->allocated != 0) {
                    dme_free_slot(&slot->destination);
                }
                slot->state = 0;
            }
        }
    }
    dme_free_client_info(connection, client);
}
/* localdecomp:end dme_remove_session_client */
/* localdecomp:start dme_elect_session_host */
/* What 00172898 passes to SessionApi.onHostChange. Kept out of mp_dme.h: with it there, ee-gcc 2.96
 * compiles 14BDB0.c's func_0014E418 differently (fewer reloads of `connection`). */
typedef struct {
    DmeConnection *connection;
    s32 client;
    void *user;
} HostEvent;

extern s32 dme_set_session_host(HostConnection_171D18 *, u32);

/* dme_elect_session_host: Skip departingClient and choose the member of connection in state 4
 * with the lowest nonzero join order. Promote it to state 5 and write its ID to host. Return 23
 * on error or 0 even if host stays 256. */
s32 dme_elect_session_host(DmeConnection *connection, u32 departingClient, s32 *host) {
    DmeClient *client;
    HostEvent event;
    u32 earliestOrder = 0x0FFFFFFF;
    u32 order;
    s32 clientId;

    if (departingClient >= 256) {
        return 23;
    }
    if (host == 0) {
        return 23;
    }
    *host = 256;
    if (connection == 0) {
        return 23;
    }
    for (clientId = 0; clientId < 256; clientId++) {
        if (departingClient == clientId) {
            continue;
        }
        client = dme_client_at(connection, clientId);
        if (client == 0) {
            continue;
        }
        if (client->state != 4) {
            continue;
        }
        order = client->joinOrder;
        if (order == 0) {
            continue;
        }
        if (order < earliestOrder) {
            *host = clientId;
            earliestOrder = order;
        }
    }
    if (*host != 256) {
        client = dme_client_at(connection, *host);
        if (client == 0) {
            return 23;
        }
        client->state = 5;
        dme_set_session_host(connection, *host);
        if (dme_session_api->onHostChange != 0) {
            event.connection = connection;
            event.client = *host;
            event.user = dme_session_api->hostUser;
            dme_session_api->onHostChange(&event);
        }
    }
    return 0;
}
/* localdecomp:end dme_elect_session_host */

LINKER_REMNANT("asm/mp_core/remnants", func_001729D0);

extern ClientInfo *dme_get_client_info(DmeConnection *, s32);
extern s32 dme_route_message(s8, DmeConnection *, s32, s32, s32, s32, void *);

/* localdecomp:start dme_send_to_recipients */
/* dme_send_to_recipients: Send size bytes of data with channel, type and code to selected remote
 * session members. Return 23 for invalid input, 15 for state 4 or 13 if any send failed, else 0. */
s32 dme_send_to_recipients(s8 channel, DmeConnection *session, u32 type, u32 code, s32 size, void *data, DmeRecipients *recipients) {
    s32 result = 0;
    s32 clientId;

    if (type > 5) {
        return 23;
    }
    if (code > 255) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (data == 0) {
        return 23;
    }
    if (session == 0) {
        return 23;
    }
    if (session->state == 4) {
        return 15;
    }

    if (recipients->last >= 0) {
        clientId = recipients->first;
        while (clientId <= recipients->last) {
            if (clientId != session->index) {
                if (dme_get_client_info(session, clientId)) {
                    /* Each bit selects one client within the inclusive recipient range. */
                    if (((s8)recipients->bits[clientId >> 3] >> (clientId & 7)) & 1) {
                        if (dme_route_message(channel, session, clientId, type, code, size, data) != 0)
                            result = 13;
                    }
                }
            }
            ++clientId;
        }
    }
    return result;
}
/* localdecomp:end dme_send_to_recipients */

extern s32 dme_destroy_object(s32);

/* localdecomp:start dme_receive_object_destroy */
/* dme_receive_object_destroy: Release the object whose 16-bit ID starts packet. Return the two
 * bytes consumed. connection, messageIndex and sender are unused. */
s32 dme_receive_object_destroy(void *connection, s32 messageIndex, s32 sender, u16 *packet) {
    dme_destroy_object(*packet);
    return 2;
}
/* localdecomp:end dme_receive_object_destroy */

typedef struct {
    u8 pad00[4];
    s32 count;
    s32 size;
} ObjectField;

typedef struct {
    u32 size;
    s32 fieldCount;
    u8 pad08[0x20];
    ObjectField *fields[64];
    s32 offsets[64];
} ObjectType;

typedef struct {
    u8 pad[0xD2D0];
    ObjectType types[16];
} ObjectTypeTable;

typedef struct {
    u8 type;
    u8 flags;
    u8 state;
    u8 mode;
    s32 owner;
    s32 creator;
    char name[16];
    u8 *data;
    u8 *shadow;
    u8 pad24[8];
    s32 nextUpdate;
    s32 refreshInterval;
    u32 time;
    s32 *acks;
    u32 *fieldTimes;
    u8 pad40[4];
} SyncObject;

typedef struct {
    u8 pad[0x1110];
    SyncObject *objects[4096];
} SyncSession;

typedef struct {
    u8 creator;
    u8 type;
    u8 flags;
    u8 mode;
    u8 state;
    u8 pad05;
    s16 owner;
    u16 id;
    u8 pad0a[2];
    s32 nextUpdate;
    s32 refreshInterval;
    char name[16];
    u8 data[1];
} CreatePacket;

extern SessionApi *dme_session_api;
extern DmeRuntime *dme_runtime;
extern s32 dme_find_named_object(const char *name, DmeConnection *group, s32 category);
extern s32 dme_find_free_object_slot(void);
extern void *dme_object_at(u32);
extern void *dme_alloc_zeroed(u32 size);
extern void dme_free_slot(void *address);
extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern char *func_001206F4(char *, const char *);
extern void dme_notify_object_created(u32 creator, s32 id);
extern void dme_notify_object_update(s32, s32, s32);

/* localdecomp:start dme_start_host_session */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 22 diffs: register allocation only: retail keeps host * 4 in $s0 across both
 * arms of the info test (here $v0), the high half of D_001A1B70 in $s6 (here $s4) and the loop
 * constants 5 and 3 in $s5/$s4 (here $s6/$s5); self loaded once before the test, s32 host, a
 * combined state test and an equality form of the leaving test give the same or worse. Retail's
 * instructions, with symbol names. */
#if 0 /* C version (22 diffs) */
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern ClientInfo *dme_get_client_info(DmeConnection *connection, s32 index);
extern void dme_send_client_status(DmeConnection *connection, s32 target);
extern s32 dme_set_session_host(HostConnection_171D18 *, u32);
extern void dme_activate_client(DmeConnection *connection, s32 client);
extern s32 dme_set_transport_value(DmeConnection *connection, s32 value);

/* dme_start_host_session: Promote the first waiting client if it is local and no host or member
 * remains on connection. Complete the join and allocate ranges for other waiters. */
void dme_start_host_session(DmeConnection *connection) {
    extern void dme_assign_client_ranges(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount);
    SessionEvent event;
    DmeClient *peer;
    DmeClient *self;
    ClientInfo *info;
    s32 members = 0;
    u32 host = 0x100;
    u32 clientId;

    if (connection == 0) {
        return;
    }
    if (connection->pending != 0) {
        return;
    }
    if ((u32)(dme_session_api->leaving - 1) >= 2) {
        return;
    }
    for (clientId = 0; clientId < 0x100; clientId++) {
        peer = dme_client_at(connection, clientId);
        if (peer == 0 || peer->connected == 0) {
            continue;
        }
        if (peer->state == 0) {
            return;
        }
        if (peer->state == 5) {
            return;
        }
        /* The first client in state 3 wins the host election. */
        if (peer->state == 3 && host == 0x100) {
            host = clientId;
        }
        if (peer->state == 4) {
            members++;
        }
    }
    if (members != 0) {
        return;
    }
    if (host != connection->index) {
        return;
    }
    info = dme_get_client_info(connection, host);
    if (info == 0) {
        self = connection->clients[host];
        self->state = 2;
        dme_send_client_status(connection, -1);
        if (dme_session_api->onLeave != 0) {
            event.status = 0x16;
            event.user = dme_session_api->leaveUser;
            dme_session_api->onLeave(&event);
            dme_session_api->onLeave = 0;
            dme_session_api->leaveUser = 0;
        }
        return;
    }
    self = connection->clients[host];
    self->state = 5;
    self->joinOrder = 1;
    dme_set_session_host(connection, host);
    dme_send_client_status(connection, -1);
    info->objectBase = 0;
    info->streamBase = 0;
    dme_session_api->running = 1;
    dme_activate_client(connection, host);
    dme_set_transport_value(connection, 1);
    if (dme_session_api->onLeave != 0) {
        event.status = 0;
        event.user = dme_session_api->leaveUser;
        dme_session_api->onLeave(&event);
        dme_session_api->onLeave = 0;
        dme_session_api->leaveUser = 0;
    }
    for (clientId = 0; clientId < 0x100; clientId++) {
        peer = dme_client_at(connection, clientId);
        if (peer == 0 || peer->connected == 0) {
            continue;
        }
        if (peer->state != 3) {
            continue;
        }
        if (host != clientId) {
            dme_assign_client_ranges(connection, clientId, peer->field0c, peer->field10);
        }
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_start_host_session\n"
    ".ent dme_start_host_session\n"
    "dme_start_host_session:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	sd $17, 0x18($sp)\n"
    "	daddu $17, $4, $0\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $0, $0\n"
    "	sd $19, 0x28($sp)\n"
    "	addiu $19, $0, 0x100\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $20, 0x30($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $22, 0x40($sp)\n"
    "	beqz $17, .L00172D94\n"
    "	sd $31, 0x48($sp)\n"
    "	lw $2, 0x438($17)\n"
    "	bnez $2, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	lui $22, %hi(dme_session_api_short)\n"
    "	lw $3, %lo(dme_session_api_short)($22)\n"
    "	lw $2, 0xEC($3)\n"
    "	addiu $2, $2, -0x1\n"
    "	sltiu $2, $2, 0x2\n"
    "	beql $2, $0, .L00172D9C\n"
    "	ld $17, 0x18($sp)\n"
    "	daddu $16, $0, $0\n"
    "	addiu $21, $0, 0x5\n"
    "	addiu $20, $0, 0x3\n"
    "	daddu $5, $16, $0\n"
    "	nop\n"
    ".L00172BC8:\n"
    "	jal dme_client_at\n"
    "	daddu $4, $17, $0\n"
    "	daddu $3, $2, $0\n"
    "	beql $3, $0, .L00172C18\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x1C($3)\n"
    "	beql $2, $0, .L00172C18\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x8($3)\n"
    "	beqz $2, .L00172D94\n"
    "	xori $3, $2, 0x4\n"
    "	beql $2, $21, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	bne $2, $20, .L00172C10\n"
    "	addiu $2, $18, 0x1\n"
    "	xori $2, $19, 0x100\n"
    "	movz $19, $16, $2\n"
    "	addiu $2, $18, 0x1\n"
    ".L00172C10:\n"
    "	movz $18, $2, $3\n"
    "	addiu $16, $16, 0x1\n"
    ".L00172C18:\n"
    "	sltiu $2, $16, 0x100\n"
    "	bnez $2, .L00172BC8\n"
    "	daddu $5, $16, $0\n"
    "	bnel $18, $0, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $2, 0x404($17)\n"
    "	bnel $19, $2, .L00172D98\n"
    "	ld $16, 0x10($sp)\n"
    "	daddu $4, $17, $0\n"
    "	jal dme_get_client_info\n"
    "	daddu $5, $19, $0\n"
    "	daddu $18, $2, $0\n"
    "	bnez $18, .L00172CA8\n"
    "	sll $16, $19, 2\n"
    "	addiu $2, $0, 0x2\n"
    "	addu $3, $17, $16\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $6, 0x0($3)\n"
    "	daddu $4, $17, $0\n"
    "	addiu $20, $22, %lo(dme_session_api_short)\n"
    "	jal dme_send_client_status\n"
    "	sw $2, 0x8($6)\n"
    "	lw $2, 0x0($20)\n"
    "	lw $5, 0xF0($2)\n"
    "	beqz $5, .L00172CA8\n"
    "	addiu $3, $0, 0x16\n"
    "	lw $2, 0xF4($2)\n"
    "	sw $3, 0x0($sp)\n"
    "	daddu $4, $sp, $0\n"
    "	jalr $5\n"
    "	sw $2, 0x4($sp)\n"
    "	lw $2, 0x0($20)\n"
    "	sw $0, 0xF4($2)\n"
    "	b .L00172D94\n"
    "	sw $0, 0xF0($2)\n"
    "	nop\n"
    ".L00172CA8:\n"
    "	addu $2, $17, $16\n"
    "	addiu $16, $0, 0x1\n"
    "	lw $6, 0x0($2)\n"
    "	addiu $3, $0, 0x5\n"
    "	daddu $5, $19, $0\n"
    "	daddu $4, $17, $0\n"
    "	sw $3, 0x8($6)\n"
    "	addiu $20, $22, %lo(dme_session_api_short)\n"
    "	jal dme_set_session_host\n"
    "	sw $16, 0x18($6)\n"
    "	daddu $4, $17, $0\n"
    "	jal dme_send_client_status\n"
    "	addiu $5, $0, -0x1\n"
    "	sw $0, 0x8($18)\n"
    "	daddu $5, $19, $0\n"
    "	daddu $4, $17, $0\n"
    "	lw $2, 0x0($20)\n"
    "	sw $0, 0x10($18)\n"
    "	jal dme_activate_client\n"
    "	sw $16, 0x108($2)\n"
    "	daddu $4, $17, $0\n"
    "	jal dme_set_transport_value\n"
    "	addiu $5, $0, 0x1\n"
    "	lw $2, 0x0($20)\n"
    "	lw $3, 0xF0($2)\n"
    "	beql $3, $0, .L00172D38\n"
    "	daddu $16, $0, $0\n"
    "	lw $2, 0xF4($2)\n"
    "	daddu $4, $sp, $0\n"
    "	sw $0, 0x0($sp)\n"
    "	jalr $3\n"
    "	sw $2, 0x4($sp)\n"
    "	lw $2, 0x0($20)\n"
    "	sw $0, 0xF4($2)\n"
    "	sw $0, 0xF0($2)\n"
    "	daddu $16, $0, $0\n"
    ".L00172D38:\n"
    "	addiu $18, $0, 0x3\n"
    "	daddu $5, $16, $0\n"
    ".L00172D40:\n"
    "	jal dme_client_at\n"
    "	daddu $4, $17, $0\n"
    "	daddu $3, $2, $0\n"
    "	beql $3, $0, .L00172D88\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x1C($3)\n"
    "	beql $2, $0, .L00172D88\n"
    "	addiu $16, $16, 0x1\n"
    "	lw $2, 0x8($3)\n"
    "	bnel $2, $18, .L00172D88\n"
    "	addiu $16, $16, 0x1\n"
    "	beq $19, $16, .L00172D84\n"
    "	daddu $5, $16, $0\n"
    "	lw $7, 0x10($3)\n"
    "	lw $6, 0xC($3)\n"
    "	jal dme_assign_client_ranges\n"
    "	daddu $4, $17, $0\n"
    ".L00172D84:\n"
    "	addiu $16, $16, 0x1\n"
    ".L00172D88:\n"
    "	sltiu $2, $16, 0x100\n"
    "	bnez $2, .L00172D40\n"
    "	daddu $5, $16, $0\n"
    ".L00172D94:\n"
    "	ld $16, 0x10($sp)\n"
    ".L00172D98:\n"
    "	ld $17, 0x18($sp)\n"
    ".L00172D9C:\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_start_host_session\n"
);
#endif
/* localdecomp:end dme_start_host_session */
/* localdecomp:start dme_receive_object_create */
/* dme_receive_object_create: Read a full object from packet sent by client on connection.
 * Allocate or refresh its data and shadow. Return bytes consumed, 0x24 on allocation failure or
 * -1 for invalid session input. index is unused. */
s32 dme_receive_object_create(DmeConnection *connection, s32 index, u32 client, CreatePacket *packet) {
    SyncObject *entry = 0;
    s32 created = 0;
    s32 oldObjectLimit;
    SessionApi *api = dme_session_api;
    ObjectType *type;
    ObjectField *field;
    s32 id;
    s32 oldSlotState;
    s32 consumed;
    s32 size;
    s32 fieldIndex;
    u8 *src;

    if (connection != api->connection) {
        return -1;
    }
    if (client >= 0x100) {
        return -1;
    }
    if (connection == 0) {
        return -1;
    }
    type = &((ObjectTypeTable *)api)->types[packet->type];
    id = packet->id;
    if (packet->creator == connection->index) {
        if (api->objectState.states[id] == 2) {
            goto existing;
        }
        entry = 0;
        if (dme_find_named_object(packet->name, connection, packet->creator) < 0) {
            id = dme_find_free_object_slot();
            if (id >= 0) {
                entry = dme_object_at(id);
            }
        } else {
            /* The fixed header precedes the registered fields in declaration order. */
            consumed = 0x24;
            for (fieldIndex = 0; fieldIndex < type->fieldCount; fieldIndex++) {
                field = type->fields[fieldIndex];
                consumed += field->count * field->size;
            }
            return consumed;
        }
    }
    oldSlotState = dme_session_api->objectState.states[id];
    if (oldSlotState == 2) {
        goto existing;
    }
    oldObjectLimit = dme_session_api->fielddc;
    entry = dme_alloc_zeroed(sizeof(SyncObject));
    if (entry == 0) {
        return 0x24;
    }
    dme_session_api->objectState.states[id] = 2;
    ((SyncSession *)dme_session_api)->objects[id] = entry;
    if (dme_session_api->fielddc < id + 1) {
        dme_session_api->fielddc = id + 1;
    }
    entry->creator = packet->creator;
    entry->nextUpdate = packet->nextUpdate;
    entry->refreshInterval = packet->refreshInterval;
    entry->time = 0;
    entry->data = dme_alloc_zeroed(type->size);
    entry->shadow = dme_alloc_zeroed(type->size);
    entry->acks = dme_alloc_zeroed(connection->capacity * 4);
    entry->fieldTimes = dme_alloc_zeroed(type->fieldCount * 4);
    if (entry->data == 0 || entry->shadow == 0 || entry->acks == 0 || entry->fieldTimes == 0) {
        dme_free_slot(&entry->data);
        dme_free_slot(&entry->shadow);
        dme_free_slot(&entry->acks);
        dme_free_slot(&entry->fieldTimes);
        dme_free_slot(&entry);
        dme_session_api->fielddc = oldObjectLimit;
        ((SyncSession *)dme_session_api)->objects[id] = 0;
        dme_session_api->objectState.states[id] = oldSlotState;
        return 0x24;
    }
    created = 1;
    func_0011D534(entry->acks, 0, connection->capacity * 4);
    func_0011D534(entry->fieldTimes, 0, type->fieldCount * 4);
    goto update;
existing:
    entry = dme_object_at(id);
update:
    if (entry == 0) {
        return 0x24;
    }
    entry->owner = packet->owner;
    entry->type = packet->type;
    func_001206F4(entry->name, packet->name);
    entry->flags = packet->flags;
    entry->state = packet->state;
    entry->mode = packet->mode;
    consumed = 0x24;
    src = (u8 *)packet + consumed;
    for (fieldIndex = 0; fieldIndex < type->fieldCount; fieldIndex++) {
        field = type->fields[fieldIndex];
        size = field->count * field->size;
        if (entry != 0) {
            func_0011D380(entry->data + type->offsets[fieldIndex], src, size);
        }
        src += size;
        consumed += size;
        entry->fieldTimes[fieldIndex] = dme_runtime->time;
    }
    func_0011D380(entry->shadow, entry->data, type->size);
    entry->time = dme_runtime->time;
    if (created) {
        dme_notify_object_created(entry->creator, id);
    } else {
        dme_notify_object_update(entry->creator, id, -1);
    }
    return consumed;
}
/* localdecomp:end dme_receive_object_create */
/* localdecomp:start dme_receive_object_changes */
typedef struct {
    u8 type;
    u8 count;
    u16 id;
    u8 data[1];
} UpdatePacket_173210;

/* dme_receive_object_changes: Apply the indexed fields from client to both object copies and
 * notify the owner hook. Return packet bytes consumed or -1 for a bad client, object or field.
 * connection and index are unused. */
s32 dme_receive_object_changes(DmeConnection *connection, s32 index, u32 client, UpdatePacket_173210 *packet) {
    SessionApi *api;
    ObjectType *type;
    ObjectField *field;
    SyncObject *entry;
    u8 *src;
    u8 *shadow;
    s32 consumed;
    s32 size;
    u32 i;
    s32 fieldIndex;

    if (client >= 0x100) {
        return -1;
    }
    if (packet->id >= 0x1000) {
        return -1;
    }
    api = dme_session_api;
    consumed = 4;
    src = packet->data;
    /* Count the field bytes even when the object has not arrived. */
    if (api->objectState.states[packet->id] != 2) {
        type = &((ObjectTypeTable *)api)->types[packet->type];
        for (i = 0; i < packet->count;) {
            /* FAKEMATCH: register pin: retail holds field->size in $v1 and the loop test in $a0
             * (plain C swaps the two, 4 diffs). */
            register s32 fieldSize __asm__("$3");

            fieldIndex = *src++;
            if (fieldIndex >= type->fieldCount) {
                return -1;
            }
            field = type->fields[fieldIndex];
            if (field == 0) {
                return -1;
            }
            consumed++;
            fieldSize = field->size;
            i++;
            /* FAKEMATCH: barrier: keeps field->size and the counter step ahead of the
             * field->count load, as retail orders them (with the pin alone they swap). */
            __asm__ volatile("");
            src += field->count * fieldSize;
            consumed += field->count * fieldSize;
        }
        return consumed;
    }
    entry = dme_object_at(packet->id);
    if (entry == 0) {
        return -1;
    }
    type = &((ObjectTypeTable *)dme_session_api)->types[entry->type];
    if (type == 0) {
        return -1;
    }
    for (i = 0; i < packet->count; i++) {
        fieldIndex = *src++;
        if (fieldIndex >= type->fieldCount) {
            return -1;
        }
        field = type->fields[fieldIndex];
        if (field == 0) {
            return -1;
        }
        consumed++;
        shadow = entry->shadow + type->offsets[fieldIndex];
        func_0011D380(entry->data + type->offsets[fieldIndex], src, field->count * field->size);
        func_0011D380(shadow, src, field->count * field->size);
        size = field->count * field->size;
        entry->fieldTimes[fieldIndex] = dme_runtime->time;
        src += size;
        consumed += size;
        dme_notify_object_update(entry->owner, packet->id, fieldIndex);
    }
    return consumed;
}
/* localdecomp:end dme_receive_object_changes */
