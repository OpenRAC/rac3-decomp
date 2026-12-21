#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00125F40();
extern s32 func_00125F40(s32 cause, s32 (*handler)(void), s32 next);
extern ObjectSlot *dme_get_stream_slot(u32 index);
/* --- end of declarations from other files --- */

extern SessionApi dme_session_state;
extern void *dme_alloc_zeroed(u32 size);

/* localdecomp:start dme_get_stream_slot */
/* dme_get_stream_slot: Return the indexed stream slot, allocating the 2048-entry table on first
 * use. Return null on allocation failure or an invalid index. */
ObjectSlot *dme_get_stream_slot(u32 index)
{
    u32 slotIndex;

    if (index < 0x800) {
        if (dme_session_state.sessionData == 0) {
            dme_session_state.sessionData = dme_alloc_zeroed(0x800 * sizeof(ObjectSlot));
            if (dme_session_state.sessionData == 0) {
                return 0;
            }
            for (slotIndex = 0; slotIndex < 0x800; slotIndex++) {
                ((ObjectSlot *)dme_session_state.sessionData)[slotIndex].state = 0;
            }
        }
        return &((ObjectSlot *)dme_session_state.sessionData)[index];
    }
    return 0;
}
/* localdecomp:end dme_get_stream_slot */

/* localdecomp:start dme_read_host_index */
/* dme_read_host_index: Copy the connection's host index into the output, initially 256 for no
 * host. Return zero or 23 for a null argument. */
s32 dme_read_host_index(s32 *hostIndex, DmeConnection *connection) {
    if (!hostIndex) {
        return 23;
    }
    *hostIndex = 256;
    if (!connection) {
        return 23;
    }
    *hostIndex = connection->host;
    return 0;
}
/* localdecomp:end dme_read_host_index */

extern NetObject *dme_object_at(u32);
extern ObjectEvent dme_object_create_callbacks[16];

extern ObjectUpdate dme_object_update_callbacks[16];

extern ObjectEvent dme_object_destroy_callbacks[16];

/* localdecomp:start dme_notify_object_created */
/* dme_notify_object_created: Invoke the create callback for this object ID and creator if both
 * are valid and the type has a handler. */
void dme_notify_object_created(u32 creator, s32 id) {
    NetObject *object;
    ObjectEvent handler;

    if (creator >= 256) {
        return;
    }
    object = dme_object_at(id);
    if (object == 0) {
        return;
    }
    handler = dme_object_create_callbacks[object->type];
    if (handler != 0)
        handler(creator, id);
}
/* localdecomp:end dme_notify_object_created */

/* localdecomp:start dme_notify_object_update */
/* dme_notify_object_update: Notify the object's type handler with the client, object ID and
 * changed field index. Index -1 denotes a full update and -2 an ownership change. */
void dme_notify_object_update(s32 clientId, s32 id, s32 fieldIndex) {
    NetObject *object;
    ObjectUpdate handler;

    if ((u32)fieldIndex >= 64 && fieldIndex != -2 && fieldIndex != -1) {
        return;
    }

    object = dme_object_at(id);
    if (!object) {
        return;
    }

    handler = dme_object_update_callbacks[object->type];
    if (handler)
        handler(clientId, id, fieldIndex);
}
/* localdecomp:end dme_notify_object_update */

/* localdecomp:start dme_notify_object_destroyed */
/* dme_notify_object_destroyed: Notify the type's destroy callback of the creator and object ID
 * before its storage is released. */
void dme_notify_object_destroyed(u32 creator, s32 id) {
    NetObject *object;
    ObjectEvent handler;

    if (creator >= 256) {
        return;
    }
    object = dme_object_at(id);
    if (object == 0) {
        return;
    }
    handler = dme_object_destroy_callbacks[object->type];
    if (handler != 0)
        handler(creator, id);
}
/* localdecomp:end dme_notify_object_destroyed */

extern void dme_notify_object_destroyed(u32, s32);
extern ClientInfo *dme_get_client_info(DmeConnection *, s32);
extern void dme_free_slot(void *);
extern s32 dme_destroy_object(s32);
extern s32 dme_send_control(DmeConnection *, s32, s32, s32, void *);

/* localdecomp:start dme_destroy_object */
/* dme_destroy_object: Notify the destroy handler, free the object ID's buffers and return its
 * slot to the creator's range. Return 8 if missing or zero. */
s32 dme_destroy_object(s32 objectId) {
    DmeConnection *connection;
    NetObject *object;
    ClientInfo *range;

    connection = dme_session_state.connection;
    if (!connection) {
        return 8;
    }
    object = dme_object_at(objectId);
    if (!object) {
        return 8;
    }
    /* Look up the slot again after the callback in case it removed the record. */
    dme_notify_object_destroyed(object->creator, objectId);
    object = dme_object_at(objectId);
    if (object) {
        dme_session_state.objectState.states[objectId] = 1;
        range = dme_get_client_info(connection, object->creator);
        if (range) {
            if (objectId < (s32)range->objectBase || objectId >= (s32)((u32)range->objectBase + (u32)range->objectCount))
                dme_session_state.objectState.states[objectId] = 0;
        }
        dme_free_slot(&object->resource20);
        dme_free_slot(&object->data);
        dme_free_slot(&object->resource38);
        dme_free_slot(&object->resource3C);
        dme_session_state.objects[objectId] = 0;
        dme_free_slot(&object);
    }
    return 0;
}
/* localdecomp:end dme_destroy_object */

/* localdecomp:start dme_destroy_and_announce */
/* dme_destroy_and_announce: Free the given object ID locally and broadcast its 16-bit ID in
 * message 10. Return zero or an ID or session error. */
s32 dme_destroy_and_announce(u32 id) {
    u16 message;

    if (id >= 0x1000) {
        return 23;
    }
    if (!dme_session_state.connection) {
        return 8;
    }

    dme_destroy_object(id);
    message = (u16)id;
    dme_send_control(dme_session_state.connection, -1, 10, sizeof(message), &message);
    return 0;
}
/* localdecomp:end dme_destroy_and_announce */

extern DmeConnection *dme_session_connection;

/* localdecomp:start dme_remove_object */
/* dme_remove_object: Remove an object by ID. Announce its destruction only if the local client
 * created it. Return 8 if missing or zero. */
s32 dme_remove_object(s32 objectId) {
    DmeConnection *connection = dme_session_connection;
    NetObject *object;

    if (connection == 0) {
        return 8;
    }
    object = dme_object_at(objectId);
    if (object == 0) {
        return 8;
    }
    if (object->creator == connection->index) {
        dme_destroy_and_announce(objectId);
        return 0;
    }
    dme_destroy_object(objectId);
    return 0;
}
/* localdecomp:end dme_remove_object */

extern s32 func_001205B0(const char *, const char *);

/* localdecomp:start dme_find_named_object */
/* dme_find_named_object: Search the creator's active slots on the connection for a matching
 * object name. Return its ID or -1. */
s32 dme_find_named_object(const char *name, DmeConnection *connection, s32 creator) {
    ClientInfo *range;
    s32 index;
    s32 offset;
    NetObject *object;

    if (name) {
        range = dme_get_client_info(connection, creator);
        if (range) {
            offset = 0;
            while (offset < (s32)range->objectCount) {
                index = offset++ + (s32)range->objectBase;
                if (dme_session_state.objectState.states[index] != 2)
                    continue;
                object = dme_object_at(index);
                if (!object)
                    continue;
                if (!func_001205B0(object->name, name)) {
                    return index;
                }
            }
        }
    }
    return -1;
}
/* localdecomp:end dme_find_named_object */

/* localdecomp:start dme_find_free_object_slot */
/* dme_find_free_object_slot: Return the first unused object ID assigned to this session's local
 * client, or -1 if unavailable. */
s32 dme_find_free_object_slot(void) {
    SessionApi *state = &dme_session_state;
    DmeConnection *connection = state->connection;
    ClientInfo *range;
    s32 offset;
    if (!connection) {
        return -1;
    }
    range = dme_get_client_info(connection, connection->index);
    if (!range) {
        return -1;
    }
    for (offset = 0; offset < (s32)range->objectCount; offset++) {
        if (state->objectState.states[offset + (s32)range->objectBase] != 2) {
            return offset + (s32)range->objectBase;
        }
    }
    return -1;
}
/* localdecomp:end dme_find_free_object_slot */

extern s32 dme_start_session_join(ObjectRequest *request);

/* localdecomp:start dme_clear_objects */
/* dme_clear_objects: Destroy live session objects and reset all 4096 reservation states. Return
 * zero. */
s32 dme_clear_objects(void) {
    s32 objectId;

    for (objectId = 0; objectId < 0x1000; objectId++) {
        if (dme_session_state.objectState.states[objectId] == 2) {
            dme_destroy_object(objectId);
        }
        dme_session_state.objectState.states[objectId] = 0;
    }
    return 0;
}
/* localdecomp:end dme_clear_objects */

/* localdecomp:start dme_session_join_request */
/* dme_session_join_request: Initialize the response and start a session join from the supplied
 * request. Return the join status or an argument error. */
s32 dme_session_join_request(ObjectRequest *request, ObjectResponse *response) {
    if (response == 0) {
        return 23;
    }
    response->status = 30;
    response->state = 1;
    if (request == 0) {
        response->status = 23;
        return 23;
    }
    if (request->data == 0) {
        return 38;
    }
    response->status = dme_start_session_join(request);
    return response->status;
}
/* localdecomp:end dme_session_join_request */

typedef struct ObjectTime {
    u8 pad00[0x50];
    u32 now;
} ObjectTime;
extern ObjectTime *dme_runtime;
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start dme_start_session_join */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 16 diffs: only the block that copies the request's callbacks into D_001A1B70
 * and the connection's words at 0x450 to 0x45C differs: retail loads field40 second and holds
 * leaving's store to the end, this C stores leaving right after its load, and &D_001D86A0 lands in
 * $t1 for retail's $t2. Other orders of those assignments are no closer; the request field types
 * were already tuned (17 to 96). Retail's instructions, with symbol names. */
#if 0 /* C version (16 diffs) */
typedef struct HostEvent_16F7D8 HostEvent_16F7D8;
typedef void (*SessionFn_16F7D8)(s32);
typedef void (*SessionDataFn_16F7D8)(void *, s32);

/* What func_0016F770 passes to func_0016F7D8: the session to join and its callbacks. */
typedef struct {
    void *data;
    DmeConnection *connection;
    char name[12];
    u32 objectCount;
    u32 streamCount;
    s32 leaving;
    void (*onLeave)(SessionEvent *);
    void *leaveUser;
    void (*onClientLeave)(void *event);
    void *clientLeaveUser;
    void (*onHostChange)(HostEvent_16F7D8 *event);
    void *hostUser;
    SessionDataFn_16F7D8 onOwnerChange;
    void *ownerContext;
    SessionFn_16F7D8 onOwnerRequest;
    void *requestContext;
} SessionJoinRequest;

/* A DmeConnection with the four session words that follow it. */
typedef struct {
    DmeConnection base;
    SessionDataFn_16F7D8 ownerChangeHandler;
    void *ownerChangeUser;
    SessionFn_16F7D8 ownerRequestHandler;
    void *ownerRequestUser;
} SessionConnection;

extern SessionApi *dme_session_api;
extern ClientInfo *dme_alloc_client_info(DmeConnection *connection, s32 client);
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern s32 dme_set_transport_value(DmeConnection *connection, s32 value);
extern u32 dme_local_milliseconds(void);
extern s32 dme_update_runtime(void);
extern void dme_send_client_status(DmeConnection *connection, s32 target);

extern char *func_00120D28(char *dst, const char *src, u32 n);
extern s32 dme_client_byte(s32 client);

/* dme_start_session_join: Set up the requested session callbacks and object and stream ranges.
 * Notify connected clients and wait up to 30 seconds when no leave callback was supplied.
 * Return the join status. */
s32 dme_start_session_join(ObjectRequest *request) {
    extern s32 dme_set_session_host(DmeConnection *connection, u32 client);
    extern void dme_activate_client(DmeConnection *context, s32 key);
    extern s32 dme_leave_session(DmeConnection *connection);
    SessionJoinRequest *options = (SessionJoinRequest *)request;
    SessionConnection *session;
    ClientInfo *info;
    DmeClient *client;
    s32 localIndex;
    s32 clientIndex;
    s32 peersNotified;
    s32 result;
    u32 deadline;
    u8 message[4];

    if (options == 0) {
        return 0x17;
    }
    if (options->data == 0) {
        return 0x26;
    }
    session = (SessionConnection *)options->connection;
    if (session == 0) {
        return 0x17;
    }
    if (options->objectCount > 0x1000) {
        return 0x17;
    }
    if (options->streamCount > 0x800) {
        return 0x17;
    }
    if (dme_session_state.connection != 0) {
        return 0x10;
    }
    if (session->base.state == 4) {
        return 0xF;
    }
    if (session->base.active != 1) {
        return 0x17;
    }
    dme_session_state.leaveUser = options->leaveUser;
    dme_session_api->lastPing = 0;
    dme_session_api->clientLeaveUser = options->clientLeaveUser;
    dme_session_api->fielddc = 0;
    dme_session_api->hostUser = options->hostUser;
    session->ownerChangeUser = options->ownerContext;
    session->ownerRequestHandler = options->onOwnerRequest;
    session->ownerRequestUser = options->requestContext;
    dme_session_api->onClientLeave = options->onClientLeave;
    dme_session_api->onHostChange = (void (*)(void *))options->onHostChange;
    session->ownerChangeHandler = options->onOwnerChange;
    dme_session_api->leaving = options->leaving;
    dme_session_api->connection = &session->base;
    dme_session_state.onLeave = options->onLeave;
    info = dme_alloc_client_info(&session->base, session->base.index);
    if (info == 0) {
        return 0x16;
    }
    localIndex = session->base.index;
    if (localIndex == 0x100) {
        return 8;
    }
    client = session->base.local;
    if (client == 0) {
        return 0x17;
    }
    client->state = 3;
    for (clientIndex = 0; clientIndex < session->base.capacity; clientIndex++) {
        client = dme_client_at(&session->base, clientIndex);
        if (client != 0 && client->connected != 0 && clientIndex != localIndex) {
            client->state = 0;
        }
    }
    /* One past each table marks a range that has yet to be assigned. */
    info->objectBase = 0x1000;
    info->objectCount = (u16)options->objectCount;
    info->streamBase = 0x800;
    info->streamCount = (u16)options->streamCount;
    func_00120D28(info->name, options->name, 11);
    info->name[11] = 0;
    client = session->base.local;
    if (client == 0) {
        return 0x17;
    }
    client->field0c = options->objectCount;
    client->field10 = options->streamCount;
    message[0] = 3;
    message[1] = dme_client_byte(session->base.index);
    message[2] = options->objectCount;
    message[3] = options->streamCount;
    peersNotified = 0;
    for (clientIndex = 0; clientIndex < session->base.capacity; clientIndex++) {
        client = dme_client_at(&session->base, clientIndex);
        if (client != 0 && client->connected != 0 && clientIndex != localIndex) {
            dme_send_control(&session->base, clientIndex, 0x15, 4, message);
            peersNotified++;
        }
    }
    client = session->base.local;
    if (client == 0) {
        return 0x17;
    }
    /* The first client in an empty session can claim ranges starting at zero. */
    if ((peersNotified | session->base.pending) == 0) {
        client->state = 5;
        client->joinOrder = 1;
        result = dme_set_session_host(&session->base, localIndex);
        if (result != 0) {
            return result;
        }
        info->objectBase = 0;
        info->streamBase = 0;
        dme_session_api->running = 1;
        dme_activate_client(&session->base, localIndex);
        dme_set_transport_value(&session->base, 1);
    }
    if (dme_session_state.onLeave == 0) {
        deadline = dme_local_milliseconds() + 30000;
        while (dme_session_api->count == 0) {
            dme_update_runtime();
            if (dme_local_milliseconds() > deadline) {
                goto timeout;
            }
        }
        return dme_session_api->count != 0 ? 0 : 7;
    }
    return 0;
timeout:
    client->state = 2;
    dme_send_client_status(&session->base, -1);
    dme_leave_session(&session->base);
    return 0xE;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_start_session_join\n"
    ".ent dme_start_session_join\n"
    "dme_start_session_join:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x60\n"
    "	addiu $2, $0, 0x17\n"
    "	sd $19, 0x28($sp)\n"
    "	daddu $19, $4, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $18, 0x20($sp)\n"
    "	sd $20, 0x30($sp)\n"
    "	sd $21, 0x38($sp)\n"
    "	sd $22, 0x40($sp)\n"
    "	sd $23, 0x48($sp)\n"
    "	sd $fp, 0x50($sp)\n"
    "	beqz $19, .L0016FB44\n"
    "	sd $31, 0x58($sp)\n"
    "	lw $3, 0x0($19)\n"
    "	beqz $3, .L0016FB44\n"
    "	addiu $2, $0, 0x26\n"
    "	lw $17, 0x4($19)\n"
    "	beqz $17, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x14($19)\n"
    "	sltiu $3, $3, 0x1001\n"
    "	beql $3, $0, .L0016FB48\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $3, 0x18($19)\n"
    "	sltiu $3, $3, 0x801\n"
    "	beql $3, $0, .L0016FB48\n"
    "	ld $16, 0x10($sp)\n"
    "	lui $fp, %hi(dme_session_state_short)\n"
    "	addiu $10, $fp, %lo(dme_session_state_short)\n"
    "	lw $3, 0xE8($10)\n"
    "	bnez $3, .L0016FB44\n"
    "	addiu $2, $0, 0x10\n"
    "	lw $4, 0x444($17)\n"
    "	addiu $3, $0, 0x4\n"
    "	beq $4, $3, .L0016FB44\n"
    "	addiu $2, $0, 0xF\n"
    "	lw $4, 0x430($17)\n"
    "	addiu $3, $0, 0x1\n"
    "	bne $4, $3, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x24($19)\n"
    "	lui $23, %hi(dme_session_api_short)\n"
    "	lw $2, %lo(dme_session_api_short)($23)\n"
    "	daddu $4, $17, $0\n"
    "	sw $3, 0xF4($10)\n"
    "	lw $5, 0x40($19)\n"
    "	lw $3, 0x2C($19)\n"
    "	sw $0, 0xE4($2)\n"
    "	sw $3, 0xFC($2)\n"
    "	sw $0, 0xDC($2)\n"
    "	lw $3, 0x34($19)\n"
    "	lw $9, 0x28($19)\n"
    "	sw $3, 0x104($2)\n"
    "	lw $8, 0x30($19)\n"
    "	lw $3, 0x3C($19)\n"
    "	lw $7, 0x38($19)\n"
    "	sw $3, 0x454($17)\n"
    "	lw $6, 0x1C($19)\n"
    "	lw $3, 0x44($19)\n"
    "	sw $5, 0x458($17)\n"
    "	sw $3, 0x45C($17)\n"
    "	lw $3, 0x20($19)\n"
    "	sw $9, 0xF8($2)\n"
    "	sw $8, 0x100($2)\n"
    "	sw $7, 0x450($17)\n"
    "	sw $6, 0xEC($2)\n"
    "	sw $17, 0xE8($2)\n"
    "	lw $5, 0x404($17)\n"
    "	jal dme_alloc_client_info\n"
    "	sw $3, 0xF0($10)\n"
    "	daddu $20, $2, $0\n"
    "	beqz $20, .L0016FB44\n"
    "	addiu $2, $0, 0x16\n"
    "	lw $21, 0x404($17)\n"
    "	addiu $3, $0, 0x100\n"
    "	beq $21, $3, .L0016FB44\n"
    "	addiu $2, $0, 0x8\n"
    "	lw $16, 0x400($17)\n"
    "	beqz $16, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x43C($17)\n"
    "	addiu $2, $0, 0x3\n"
    "	sw $2, 0x8($16)\n"
    "	blez $3, .L0016F974\n"
    "	daddu $18, $0, $0\n"
    "	daddu $5, $18, $0\n"
    "	nop\n"
    ".L0016F938:\n"
    "	jal dme_client_at\n"
    "	daddu $4, $17, $0\n"
    "	daddu $16, $2, $0\n"
    "	beql $16, $0, .L0016F964\n"
    "	lw $2, 0x43C($17)\n"
    "	lw $2, 0x1C($16)\n"
    "	beql $2, $0, .L0016F964\n"
    "	lw $2, 0x43C($17)\n"
    "	bnel $18, $21, .L0016F960\n"
    "	sw $0, 0x8($16)\n"
    ".L0016F960:\n"
    "	lw $2, 0x43C($17)\n"
    ".L0016F964:\n"
    "	addiu $18, $18, 0x1\n"
    "	slt $2, $18, $2\n"
    "	.word 0x1440FFF2\n" /* bnez $2, .L0016F938 -- raw so ee-as can't pad the short loop */
    "	daddu $5, $18, $0\n"
    ".L0016F974:\n"
    "	addiu $2, $0, 0x1000\n"
    "	addiu $7, $0, 0x800\n"
    "	sw $2, 0x8($20)\n"
    "	addiu $4, $20, 0x18\n"
    "	addiu $5, $19, 0x8\n"
    "	addiu $6, $0, 0xB\n"
    "	lhu $3, 0x14($19)\n"
    "	sw $7, 0x10($20)\n"
    "	sw $3, 0xC($20)\n"
    "	lhu $2, 0x18($19)\n"
    "	jal func_00120D28\n"
    "	sw $2, 0x14($20)\n"
    "	sb $0, 0x23($20)\n"
    "	lw $16, 0x400($17)\n"
    "	beqz $16, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $3, 0x14($19)\n"
    "	addiu $4, $0, 0x3\n"
    "	daddu $18, $0, $0\n"
    "	daddu $22, $0, $0\n"
    "	sw $3, 0xC($16)\n"
    "	lw $2, 0x18($19)\n"
    "	sw $2, 0x10($16)\n"
    "	sb $4, 0x0($sp)\n"
    "	jal dme_client_byte\n"
    "	lw $4, 0x404($17)\n"
    "	lbu $3, 0x14($19)\n"
    "	lbu $4, 0x18($19)\n"
    "	sb $2, 0x1($sp)\n"
    "	sb $3, 0x2($sp)\n"
    "	sb $4, 0x3($sp)\n"
    "	lw $2, 0x43C($17)\n"
    "	blezl $2, .L0016FA58\n"
    "	lw $16, 0x400($17)\n"
    "	daddu $5, $18, $0\n"
    ".L0016FA00:\n"
    "	jal dme_client_at\n"
    "	daddu $4, $17, $0\n"
    "	daddu $16, $2, $0\n"
    "	beql $16, $0, .L0016FA44\n"
    "	lw $2, 0x43C($17)\n"
    "	lw $2, 0x1C($16)\n"
    "	beql $2, $0, .L0016FA44\n"
    "	lw $2, 0x43C($17)\n"
    "	beq $18, $21, .L0016FA40\n"
    "	daddu $5, $18, $0\n"
    "	daddu $4, $17, $0\n"
    "	addiu $6, $0, 0x15\n"
    "	addiu $7, $0, 0x4\n"
    "	daddu $8, $sp, $0\n"
    "	jal dme_send_control\n"
    "	addiu $22, $22, 0x1\n"
    ".L0016FA40:\n"
    "	lw $2, 0x43C($17)\n"
    ".L0016FA44:\n"
    "	addiu $18, $18, 0x1\n"
    "	slt $2, $18, $2\n"
    "	bnez $2, .L0016FA00\n"
    "	daddu $5, $18, $0\n"
    "	lw $16, 0x400($17)\n"
    ".L0016FA58:\n"
    "	beqz $16, .L0016FB44\n"
    "	addiu $2, $0, 0x17\n"
    "	lw $2, 0x438($17)\n"
    "	or $2, $22, $2\n"
    "	bnez $2, .L0016FAC0\n"
    "	addiu $2, $fp, %lo(dme_session_state_short)\n"
    "	addiu $2, $0, 0x5\n"
    "	addiu $18, $0, 0x1\n"
    "	sw $2, 0x8($16)\n"
    "	daddu $4, $17, $0\n"
    "	sw $18, 0x18($16)\n"
    "	jal dme_set_session_host\n"
    "	daddu $5, $21, $0\n"
    "	bnel $2, $0, .L0016FB48\n"
    "	ld $16, 0x10($sp)\n"
    "	sw $0, 0x10($20)\n"
    "	daddu $5, $21, $0\n"
    "	sw $0, 0x8($20)\n"
    "	daddu $4, $17, $0\n"
    "	lw $2, %lo(dme_session_api_short)($23)\n"
    "	jal dme_activate_client\n"
    "	sw $18, 0x108($2)\n"
    "	daddu $4, $17, $0\n"
    "	jal dme_set_transport_value\n"
    "	addiu $5, $0, 0x1\n"
    "	addiu $2, $fp, %lo(dme_session_state_short)\n"
    ".L0016FAC0:\n"
    "	lw $3, 0xF0($2)\n"
    "	bnel $3, $0, .L0016FB44\n"
    "	daddu $2, $0, $0\n"
    "	jal dme_local_milliseconds\n"
    "	nop\n"
    "	lw $3, %lo(dme_session_api_short)($23)\n"
    "	addiu $18, $2, 0x7530\n"
    "	lw $2, 0x10C($3)\n"
    "	bnez $2, .L0016FB18\n"
    "	addiu $2, $0, 0x7\n"
    ".L0016FAE8:\n"
    "	jal dme_update_runtime\n"
    "	nop\n"
    "	jal dme_local_milliseconds\n"
    "	nop\n"
    "	sltu $2, $18, $2\n"
    "	bnez $2, .L0016FB28\n"
    "	addiu $2, $0, 0x2\n"
    "	lw $2, %lo(dme_session_api_short)($23)\n"
    "	lw $3, 0x10C($2)\n"
    "	.word 0x1060FFF6\n" /* beqz $3, .L0016FAE8 -- raw so ee-as can't pad the short loop */
    "	addiu $2, $0, 0x7\n"
    "	lw $3, %lo(dme_session_api_short)($23)\n"
    ".L0016FB18:\n"
    "	lw $4, 0x10C($3)\n"
    "	b .L0016FB44\n"
    "	movn $2, $0, $4\n"
    "	nop\n"
    ".L0016FB28:\n"
    "	addiu $5, $0, -0x1\n"
    "	sw $2, 0x8($16)\n"
    "	jal dme_send_client_status\n"
    "	daddu $4, $17, $0\n"
    "	jal dme_leave_session\n"
    "	daddu $4, $17, $0\n"
    "	addiu $2, $0, 0xE\n"
    ".L0016FB44:\n"
    "	ld $16, 0x10($sp)\n"
    ".L0016FB48:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $20, 0x30($sp)\n"
    "	ld $21, 0x38($sp)\n"
    "	ld $22, 0x40($sp)\n"
    "	ld $23, 0x48($sp)\n"
    "	ld $fp, 0x50($sp)\n"
    "	ld $31, 0x58($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x60\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_start_session_join\n"
);
#endif
/* localdecomp:end dme_start_session_join */
/* localdecomp:start dme_request_object */
/* The object types inside D_001D86A0 (at 0xD2D0, which is D_001E5970). */
typedef struct {
    u8 pad00[4];
    u32 size;
    u32 count;
} CreateFieldSize;

typedef struct {
    u32 size;
    s32 fieldCount;
    u8 pad08[0x20];
    CreateFieldSize *fields[64];
    s32 offsets[64];
} CreateTypeLayout;

typedef struct {
    u8 pad[0xD2D0];
    CreateTypeLayout types[16];
} CreateTypeTable;

/* The create message: this header, then every field of the object. */
typedef struct {
    u8 client;
    u8 type;
    u8 filterIndex;
    u8 sendMode;
    u8 initialState;
    u8 pad05;
    s16 id;
    s16 objectId;
    u8 pad0A[2];
    u32 time;
    u32 lifetime;
    char name[16];
    u8 pad24[0x20C];
} ObjectCreateHeader;

extern u8 dme_object_request_buffer[];
extern char *func_001206F4(char *dst, const char *src);
extern s32 dme_client_byte(s32 client);

/* dme_request_object: Find the creator's named object or send its type, initial data, state,
 * delay, filter, lifetime and mode in a create request. Write the known ID or -1. The second
 * argument is unused. Return zero or a validation error. */
s32 dme_request_object(s32 *outId, s32 unused, s32 initialState, s32 delay, s32 filterIndex, u32 lifetime, s32 sendMode,
                  u8 *data, const char *name, u32 type, u32 creator) {
    ObjectCreateHeader header;
    CreateTypeLayout *layout;
    s32 id;
    u32 offset;
    s32 fieldIndex;
    u32 size;

    if (outId == 0) {
        return 0x17;
    }
    if (data == 0) {
        return 0x17;
    }
    if (name == 0) {
        return 0x17;
    }
    if (type >= 16) {
        return 0x17;
    }
    if (creator >= 0x100) {
        return 0x17;
    }
    if (dme_session_state.connection == 0) {
        return 0x17;
    }
    id = dme_find_named_object(name, dme_session_state.connection, creator);
    *outId = id;
    if (id != -1) {
        return 0;
    }
    layout = &((CreateTypeTable *)&dme_session_state)->types[type];
    func_001206F4(header.name, name);
    header.id = id;
    header.client = dme_client_byte(creator);
    header.type = type;
    header.filterIndex = filterIndex;
    header.initialState = initialState;
    header.sendMode = sendMode;
    header.objectId = 0;
    header.time = dme_runtime->now + delay;
    header.lifetime = lifetime;
    func_0011D380(dme_object_request_buffer, &header, 0x24);
    offset = 0x24;
    for (fieldIndex = 0; fieldIndex < layout->fieldCount; fieldIndex++) {
        size = layout->fields[fieldIndex]->size * layout->fields[fieldIndex]->count;
        func_0011D380(dme_object_request_buffer + offset, data + layout->offsets[fieldIndex], size);
        offset += size;
    }
    dme_send_control(dme_session_state.connection, creator, 4, offset, dme_object_request_buffer);
    return 0;
}
/* localdecomp:end dme_request_object */
/* localdecomp:start dme_create_local_object */
/* The object 0016FD68 allocates (0x44 bytes). */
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
    u32 time;
    s32 lifetime;
    u32 sent;
    s32 *clientSendTimes;
    u32 *fieldTimes;
    u8 pad40[4];
} LocalNetObject;

extern char *func_00120D28(char *dst, const char *src, u32 n);
extern void *func_0011D534(void *, s32, u32);

/* dme_create_local_object: Allocate a named object of the requested type and copy optional
 * data. Set its ownership, state, delay, filter, lifetime and mode. Write its ID and return
 * zero or an allocation or session error. */
s32 dme_create_local_object(s32 *objectId, s32 ownership, s32 state, s32 delay, s32 filterIndex, s32 lifetime, s32 sendMode, void *data,
                  const char *name, u32 type) {
    LocalNetObject *object;
    DmeConnection *connection;
    ClientInfo *range;
    CreateTypeLayout *layout;
    s32 slotCount;
    s32 offset;
    u32 index;
    s8 previousState;
    u32 size;
    s32 oldLimit;

    object = 0;
    if (objectId == 0) {
        return 0x17;
    }
    *objectId = -1;
    if (name == 0) {
        return 0x17;
    }
    if (type >= 16) {
        return 0x17;
    }
    connection = dme_session_state.connection;
    if (connection == 0) {
        return 0x17;
    }
    if (connection->index == 0x100) {
        return 0x15;
    }
    range = dme_get_client_info(connection, connection->index);
    if (range == 0) {
        return 0x15;
    }
    slotCount = range->objectCount;
    if (slotCount <= 0) {
        return 0x13;
    }
    layout = &((CreateTypeTable *)&dme_session_state)->types[type];
    for (offset = 0; offset < slotCount; offset++) {
        index = offset + range->objectBase;
        if (index >= 0x1000) {
            continue;
        }
        previousState = dme_session_state.objectState.states[index];
        if (previousState == 2) {
            continue;
        }
        size = ((CreateTypeTable *)&dme_session_state)->types[type].size;
        oldLimit = dme_session_state.fielddc;
        object = dme_alloc_zeroed(sizeof(LocalNetObject));
        if (object == 0) {
            return 0x16;
        }
        dme_session_state.objects[index] = (NetObject *)object;
        dme_session_state.objectState.states[index] = 2;
        if (dme_session_state.fielddc < (s32)(index + 1)) {
            dme_session_state.fielddc = index + 1;
        }
        /* Policy 2 leaves the object unowned until a client claims it. */
        if (ownership == 2) {
            object->owner = -1;
        } else {
            object->owner = connection->index;
        }
        object->creator = connection->index;
        object->state = state;
        object->mode = sendMode;
        object->flags = filterIndex;
        object->time = dme_runtime->now + delay;
        object->data = dme_alloc_zeroed(size);
        object->shadow = dme_alloc_zeroed(size);
        object->clientSendTimes = dme_alloc_zeroed(connection->capacity * 4);
        object->fieldTimes = dme_alloc_zeroed(layout->fieldCount * 4);
        if (object->data == 0 || object->shadow == 0 || object->clientSendTimes == 0 || object->fieldTimes == 0) {
            dme_free_slot(&object->data);
            dme_free_slot(&object->shadow);
            dme_free_slot(&object->clientSendTimes);
            dme_free_slot(&object->fieldTimes);
            dme_free_slot(&object);
            dme_session_state.fielddc = oldLimit;
            dme_session_state.objects[index] = 0;
            dme_session_state.objectState.states[index] = previousState;
            return 0x16;
        }
        func_0011D534(object->clientSendTimes, 0, connection->capacity * 4);
        func_0011D534(object->fieldTimes, 0, layout->fieldCount * 4);
        func_00120D28(object->name, name, 15);
        object->name[15] = 0;
        object->type = type;
        object->sent = 0;
        object->lifetime = lifetime;
        if (data != 0) {
            func_0011D380(object->data, data, size);
        }
        *objectId = index;
        return 0;
    }
    return 0x13;
}
/* localdecomp:end dme_create_local_object */

/* localdecomp:start dme_create_local_stream */
/* ObjectSlot (structs/mp_dme_item.h) as the stream opener fills it. */
typedef struct {
    u8 state;
    u8 flags;
    u8 mode;
    u8 type;
    u8 active;
    u8 broadcast;
    u8 pad06[2];
    s32 target;
    s32 ownerId;
    u8 *data;
    u8 *end;
    u8 *read;
    s32 pending;
    s32 owner;
    u16 channel;
    u16 priority;
    s32 sent;
    DmeRing buffer;
} LocalStream;

extern s32 dme_ring_init(DmeRing *ring, u32 capacity, u8 *scratch);

/* dme_create_local_stream: Allocate a local stream and ring of the requested size. Store owner,
 * type, mode, target, flags, channel and priority. Write the stream ID and return a setup
 * status. */
s32 dme_create_local_stream(s32 *streamId, s32 size, s32 owner, u32 type, u32 mode, s32 target, u32 flags,
                  u32 channel, u32 priority) {
    DmeConnection *connection;
    ClientInfo *range;
    LocalStream *stream;
    u8 *data;
    u32 offset;
    s32 index;

    if (!streamId) {
        return 23;
    }
    *streamId = -1;
    if (size < 0) {
        return 23;
    }
    if (owner < 0) {
        return 23;
    }
    connection = dme_session_state.connection;
    if (!connection) {
        return 15;
    }
    if (type >= dme_session_state.fieldd8) {
        return 23;
    }
    if (connection->index == 0x100) {
        return 21;
    }
    range = dme_get_client_info(connection, connection->index);
    if (!range) {
        return 21;
    }
    if (!range->streamCount) {
        return 20;
    }
    offset = 0;
    if (offset < range->streamCount) do {
        index = offset + range->streamBase;
        stream = (LocalStream *)dme_get_stream_slot(index);
        if (!stream) {
            break;
        }
        if (stream->state != 2) {
            data = dme_alloc_zeroed(size);
            stream->data = data;
            if (!data) {
                stream->state = 0;
                return 22;
            }
            if (dme_ring_init(&stream->buffer, size, data) != 0) {
                dme_free_slot(&stream->data);
                return 20;
            }
            stream->state = 2;
            stream->channel = channel;
            stream->ownerId = connection->index;
            stream->owner = owner;
            stream->type = type;
            stream->mode = mode;
            stream->priority = priority;
            stream->end = stream->data + size;
            stream->read = stream->data;
            stream->flags = flags;
            stream->target = target;
            stream->active = 0;
            stream->sent = 0;
            stream->pending = 0;
            /* A target of -1 selects broadcast delivery. */
            if (target == -1) {
                stream->broadcast = 1;
            } else {
                stream->broadcast = 0;
            }
            *streamId = index;
            return 0;
        }
        offset++;
    } while (offset < range->streamCount);
    return 20;
}
/* localdecomp:end dme_create_local_stream */

extern ObjectSlot *dme_stream_at(u32);

/* localdecomp:start dme_activate_stream */
/* dme_activate_stream: Enable a stream by ID if it belongs to this client. Return zero or an ID
 * or ownership error. */
s32 dme_activate_stream(u32 streamId) {
    DmeConnection *connection;
    ObjectSlot *stream;

    if (streamId >= 0x800) {
        return 23;
    }
    connection = dme_session_connection;
    if (connection == 0) {
        return 9;
    }
    stream = dme_stream_at(streamId);
    if (stream == 0) {
        return 9;
    }
    if (stream->ownerId != connection->index) {
        return 9;
    }
    stream->active = 1;
    return 0;
}
/* localdecomp:end dme_activate_stream */

/* localdecomp:start dme_claim_object */
extern void dme_notify_object_update(s32, s32, s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_client_byte(s32 client);

/* The owner announcement sent to every client: the new owner's client number and the object. */
typedef struct {
    u8 owner;
    u8 pad01;
    u16 id;
    u8 pad04[2];
} OwnerAnnouncement;

/* dme_claim_object: Claim an unowned object by ID. Ask a remote creator via message 11 or
 * assign ownership locally and announce it with message 12. Return zero, 8 if missing or 11 if
 * busy. */
s32 dme_claim_object(s32 id) {
    OwnerSession *session = (OwnerSession *)dme_session_state.connection;
    NetObject *object;
    OwnerAnnouncement message;
    ObjectOwnerEvent event;
    u16 requestedId;
    s32 result;

    if (session == 0) {
        return 8;
    }
    object = dme_object_at(id);
    if (object == 0) {
        return 8;
    }
    if (object->creator != session->connection.index) {
        if (object->owner != -1) {
            goto busy;
        }
        requestedId = (u16)id;
        dme_send_control(dme_session_state.connection, object->creator, 11, sizeof(requestedId), &requestedId);
        result = 0;
    } else {
        if (object->owner != -1) {
            goto busy;
        }
        object->owner = object->creator;
        if (session->onOwnerChange == 0) {
            dme_notify_object_update(object->creator, id, -2);
        } else {
            func_0011D534(&event, 0, sizeof(event));
            event.session = dme_session_state.connection;
            event.owner = object->owner;
            event.id = id;
            event.type = 1;
            event.context = session->ownerContext;
            (*session->onOwnerChange)(&event);
        }
        message.id = (u16)id;
        message.owner = dme_client_byte(object->owner);
        dme_send_control(dme_session_state.connection, -1, 12, sizeof(message), &message);
        result = 0;
    }
    return result;
busy:
    return 11;
}
/* localdecomp:end dme_claim_object */

extern s32 dme_send_object_changes_ex(s32, s32, s32);

/* localdecomp:start dme_release_object_owner */
/* dme_release_object_owner: Clear local ownership of the object ID, send a final update and
 * announce release with message 13. Return zero or 8 if not locally owned. */
s32 dme_release_object_owner(s32 id) {
    OwnerSession *session = (OwnerSession *)dme_session_state.connection;
    NetObject *object;
    ObjectOwnerEvent event;
    u16 releasedId;
    s32 result;

    if (session == 0) {
        return 8;
    }
    object = dme_object_at(id);
    if (object == 0) {
        return 8;
    }

    if (object->owner == session->connection.index) {
        object->owner = -1;
        if (session->onOwnerChange == 0) {
            dme_notify_object_update(-1, id, -2);
        } else {
            func_0011D534(&event, 0, sizeof(event));
            event.session = dme_session_state.connection;
            event.owner = object->owner;
            event.id = id;
            event.type = 4;
            event.context = session->ownerContext;
            (*session->onOwnerChange)(&event);
        }
        releasedId = (u16)id;
        dme_send_object_changes_ex(id, 0x50, 1);
        dme_send_control(dme_session_state.connection, -1, 13, sizeof(releasedId), &releasedId);
        result = 0;
    } else {
        result = 8;
    }
    return result;
}
/* localdecomp:end dme_release_object_owner */

/* localdecomp:start dme_object_recipients */
typedef s32 (*Filter_001705F0)(s32 client, s32 id);
typedef struct {
    SessionApi api;
    Filter_001705F0 filters[16];
} FilteredSession;
typedef struct {
    u8 pad000[0x404];
    s32 self;
    u8 pad408[0x34];
    s32 clientCount;
} RecipientConnection;
extern void dme_include_recipient(DmeRecipients *, s32);

/* dme_object_recipients: Build the recipient mask for an object ID by testing its filter
 * against session clients other than the local one. */
void dme_object_recipients(DmeRecipients *recipients, s32 id) {
    FilteredSession *session = (FilteredSession *)&dme_session_state;
    RecipientConnection *connection = (RecipientConnection *)session->api.connection;
    NetObject *object;
    Filter_001705F0 filter;
    s32 clientIndex;
    s32 byteIndex;

    if (connection == 0) {
        return;
    }
    object = dme_object_at(id);
    if (object == 0) {
        return;
    }
    filter = session->filters[object->pad01];
    recipients->first = connection->clientCount;
    recipients->last = -1;
    for (byteIndex = 0; byteIndex < 32; byteIndex++) {
        recipients->bits[byteIndex] = 0;
    }
    for (clientIndex = 0; clientIndex < connection->clientCount; clientIndex++) {
        if (dme_get_client_info((DmeConnection *)connection, clientIndex) == 0) {
            continue;
        }
        if (clientIndex == connection->self) {
            continue;
        }
        if (filter(clientIndex, id)) {
            dme_include_recipient(recipients, clientIndex);
        }
    }
}
/* localdecomp:end dme_object_recipients */

typedef struct ObjectField {
    u32 offset;
    u32 size;
    u32 count;
    u32 fieldType;
    u32 delay;
    s32 comparisonMode;
    u32 comparison;
    u8 flags;
} ObjectField;
typedef struct ObjectFieldLayout {
    u8 pad00[0x20];
    ObjectField *fields[64];
    u32 offsets[64];
} ObjectFieldLayout;
typedef struct ObjectTypeLayout {
    u32 recordSize;
    s32 fieldCount;
    ObjectFieldLayout layout;
} ObjectTypeLayout;
typedef struct SerializedObject {
    u8 type;
    u8 pad01[0x1B];
    u8 *data;
    u8 *shadow;
    s32 highBits;
    s32 lowBits;
    u8 pad2C[0x10];
    u32 *lastUpdate;
} SerializedObject;
extern ObjectTypeLayout dme_object_type_layouts[16];
extern s32 dme_object_field_changed(SerializedObject *, s32, u8);
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start dme_pack_object_changes */
/* dme_pack_object_changes: Pack changed fields of the object into the destination, combining
 * flags and updating bytes used. Force bypasses field delays. Pass the ID to custom checks.
 * Return the number of fields written. */
u8 dme_pack_object_changes(SerializedObject *object, s32 objectId, u8 force, u8 *flags, u8 *destination, u32 *used) {
    ObjectTypeLayout *typeLayout;
    ObjectField *field;
    u8 *source;
    u8 *shadow;
    u8 index;
    u8 changed = 0;
    s32 *bits;
    u32 shift;
    u32 size;

    if (destination == 0) {
        return 0;
    }
    if (used == 0) {
        return 0;
    }
    if (object == 0) {
        return 0;
    }
    if (object->type >= 16) {
        return 0;
    }
    typeLayout = &dme_object_type_layouts[object->type];
    if (typeLayout == 0) {
        return 0;
    }

    for (index = 0; index < typeLayout->fieldCount; ++index) {
        if (*used < 511U) {
            field = typeLayout->layout.fields[index];
            if (!field)
                continue;
            if (index < 32) {
                bits = &object->lowBits;
                shift = index;
            } else {
                bits = &object->highBits;
                /* The upper mask uses the original half-index shift. */
                shift = index >> 1;
            }
            if ((*bits >> shift) & 1) {
                source = object->data + typeLayout->layout.offsets[index];
                shadow = object->shadow + typeLayout->layout.offsets[index];
            } else {
                if (!field->comparisonMode)
                    continue;
                if (!force && object->lastUpdate[index] + field->delay >= dme_runtime->now)
                    continue;
                source = object->data + typeLayout->layout.offsets[index];
                shadow = object->shadow + typeLayout->layout.offsets[index];
                if (!dme_object_field_changed(object, objectId, index))
                    continue;
            }
            /* Allow one field index byte plus the values within the 510-byte message limit. */
            if (field->size * field->count + 1U <= 510U - *used) {
                *destination++ = index;
                ++*used;
                func_0011D380(destination, source, field->size * field->count);
                size = field->size * field->count;
                ++changed;
                *used += size;
                destination += size;
                *flags |= field->flags;
                func_0011D380(shadow, source, field->size * field->count);
                object->lastUpdate[index] = dme_runtime->now;
            }
        }
    }
    return changed;
}
/* localdecomp:end dme_pack_object_changes */

/* The four-byte header in front of an object update: the object type,
 * whether anything changed, and the object id. */
typedef struct {
    u8 type;
    u8 changed;
    u16 id;
} ObjectUpdateHeader;

/* A network object (NetObject) seen from the update path: whether only
 * some peers see it, and the two change masks it clears. */
typedef struct {
    u8 type;
    u8 restricted;
    u8 pad02[0x22];
    s32 highBits;
    s32 lowBits;
} NetObjectUpdate;

/* The update being built: the header and the serialized fields. */
typedef struct {
    ObjectUpdateHeader header;
    u8 data[1];
} ObjectUpdateBuffer;

extern ObjectUpdateBuffer dme_object_update_buffer;
extern u8 dme_pack_object_changes();
extern s32 dme_send_to_recipients(s8 channel, DmeConnection *session, u32 type, u32 code, s32 size, void *data, DmeRecipients *recipients);
extern s32 dme_route_message(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data);

/* localdecomp:start dme_send_object_changes_ex */
/* dme_send_object_changes_ex: Send changed fields for this object ID to eligible clients,
 * combining the supplied flags and optionally forcing checks. Clear both change masks. Return
 * 23 if missing or zero. */
s32 dme_send_object_changes_ex(s32 id, s32 sendFlags, s32 force)
{
    ObjectUpdateHeader header;
    DmeRecipients recipients;
    u32 used = 0;
    u8 flags = 0;
    NetObjectUpdate *object;
    ObjectUpdateBuffer *update;
    u8 extraFlags = sendFlags;
    u8 forced = force;

    object = (NetObjectUpdate *)dme_object_at(id);
    if (object == 0) {
        return 0x17;
    }
    if (object->restricted) {
        dme_object_recipients(&recipients, id);
    }
    *(u32 *)&header = 0;
    update = &dme_object_update_buffer;
    header.id = id;
    header.type = object->type;
    used = 4;
    header.changed = dme_pack_object_changes(object, id, forced, &flags, update->data, &used);
    *(u32 *)&update->header = *(u32 *)&header;
    object->lowBits = 0;
    object->highBits = 0;
    flags |= extraFlags;
    if (header.changed == 0) {
        return 0;
    }
    if (object->restricted) {
        dme_send_to_recipients(flags, dme_session_connection, 0, 3, used, update, &recipients);
    } else {
        dme_route_message(flags, dme_session_connection, -1, 0, 3, used, update);
    }
    return 0;
}
/* localdecomp:end dme_send_object_changes_ex */
/* localdecomp:start dme_send_full_object */
/* The header in front of a full object (00170AE0): who created it, its
 * type, filter and state, its owner and id, and its name. */
typedef struct {
    u8 creator;
    u8 type;
    u8 filter;
    u8 flags;
    u8 state;
    u8 pad05;
    u16 owner;
    u16 id;
    u16 pad0A;
    s32 creationTime;
    s32 lifetime;
    char name[16];
} FullObjectHeader;

typedef struct {
    u8 type;
    u8 filter;
    u8 state;
    u8 flags;
    s32 owner;
    s32 creator;
    char name[16];
    u8 *data;
    u8 *shadow;
    u8 pad24[8];
    s32 startTime;
    s32 lifetime;
    u32 sent;
    u32 *clientSent;
    u32 *lastUpdate;
} NetObjectCreate;

extern u8 D_1D82A0[];
/* dme_send_full_object: Send the object ID's full record to one client or broadcast for -1,
 * applying its recipient filter. Update the send times and broadcast shadow. Return zero or a
 * lookup or ownership error. */
s32 dme_send_full_object(s32 client, s32 id)
{
    FilteredSession *session;
    NetObjectCreate *object;
    DmeConnection *connection;
    ObjectTypeLayout *typeLayout;
    /* FAKEMATCH: register pin: retail keeps the field in $a1 and &def->layout in $t0; plain C
     * swaps them into $a0/$v1 and $a1 (13 diffs). */
    register ObjectField *field __asm__("$5");
    FullObjectHeader header;
    DmeRecipients recipients;
    s32 used;
    s32 size;
    s32 fieldIndex;
    s32 result;

    object = (NetObjectCreate *)dme_object_at(id);
    if (object == 0) {
        return 10;
    }
    session = (FilteredSession *)&dme_session_state;
    connection = session->api.connection;
    if (connection == 0) {
        return 8;
    }
    if (object->filter) {
        if (client == -1) {
            dme_object_recipients(&recipients, id);
        } else if (!session->filters[object->filter](client, id)) {
            return 0;
        }
    }
    typeLayout = &dme_object_type_layouts[object->type];
    if (typeLayout == 0) {
        return 10;
    }
    if (object->owner != -1 && object->owner != connection->index) {
        return 8;
    }
    used = sizeof(header);
    header.creator = dme_client_byte(object->creator);
    header.id = id;
    header.owner = object->owner;
    header.type = object->type;
    header.filter = object->filter;
    header.state = object->state;
    header.flags = object->flags;
    header.creationTime = object->startTime;
    header.lifetime = object->lifetime;
    func_001206F4(header.name, object->name);
    func_0011D380(D_1D82A0, &header, sizeof(header));
    for (fieldIndex = 0; fieldIndex < typeLayout->fieldCount; fieldIndex++) {
        field = typeLayout->layout.fields[fieldIndex];
        if (field == 0) {
            return 10;
        }
        size = field->size * field->count;
        if (0x1FE - used < size) {
            break;
        }
        func_0011D380(D_1D82A0 + used, object->data + typeLayout->layout.offsets[fieldIndex], size);
        used += size;
        object->lastUpdate[fieldIndex] = dme_runtime->now;
    }
    if (object->filter && client == -1) {
        result = dme_send_to_recipients(0x50, connection, 0, 4, used, D_1D82A0, &recipients);
    } else {
        result = dme_send_control(connection, client, 4, used, D_1D82A0);
    }
    if (client == -1) {
        object->sent = dme_runtime->now;
        func_0011D380(object->shadow, object->data, typeLayout->recordSize);
        return 0;
    }
    if (result == 0) {
        object->clientSent[client] = dme_runtime->now;
    }
    return 0;
}
/* localdecomp:end dme_send_full_object */

extern s32 dme_stream_free_space(s32 *, s32);
extern ObjectSlot *dme_get_stream_slot(u32);
extern s32 dme_ring_append(DmeRing *, u8 *, u32);
extern s32 dme_ring_normalize(DmeRing *, s32);

/* localdecomp:start dme_write_stream */
/* dme_write_stream: Append the given data and length to a locally owned stream ID and refresh
 * its contiguous copy. Return zero or a space, ownership or argument error. */
s32 dme_write_stream(s32 id, u8 *data, s32 length) {
    s32 result = 0x17;
    s32 available = 0;
    ObjectSlot *stream;
    DmeRing *buffer;

    if ((u32)id >= 0x800) {
        return result;
    }
    if (data == 0) {
        return result;
    }
    if (length < 1) {
        return result;
    }

    result = dme_stream_free_space(&available, id);
    if (result == 0) {
        if (available < length) {
            return 0x1F;
        }
        stream = dme_get_stream_slot(id);
        if (!stream) {
            return 0x17;
        }
        if (!dme_session_connection) {
            return 8;
        }
        if (dme_session_connection->index != stream->ownerId) {
            return 9;
        }
        buffer = &stream->buffer;
        if (dme_ring_append(buffer, data, length)) {
            return 0x1F;
        }
        dme_ring_normalize(buffer, 1);
        func_0011D380(stream->destination, stream->buffer.data, stream->buffer.capacity);
        return 0;
    }
    return result;
}
/* localdecomp:end dme_write_stream */

/* The arguments 001714A8 hands to a custom field's callback. */
typedef struct {
    s32 context;
    s32 index;
    u32 size;
    u32 count;
    u8 *data;
    u8 *shadow;
} ObjectFieldCall;

s32 dme_field_value_changed(ObjectField *field, u8 *data, u8 *shadow);

/* localdecomp:start dme_field_value_changed */
/* What 00170EE8 reads of a field: its type, its compare mode (1: any change)
 * and the tolerance a change has to exceed. */
typedef struct {
    u32 offset;
    u32 size;
    u32 count;
    u32 type;
    u32 delay;
    s32 mode;
    f32 tolerance;
} ObjectFieldCompare;

/* dme_field_value_changed: Compare a field's current data with its shadow using the declared
 * numeric type, mode and tolerance. Return one for a qualifying change or zero otherwise. */
s32 dme_field_value_changed(ObjectField *field, u8 *data, u8 *shadow)
{
    ObjectFieldCompare *comparison = (ObjectFieldCompare *)field;

    if (field == 0) {
        return 0;
    }
    if (data == 0) {
        return 0;
    }
    if (shadow == 0) {
        return 0;
    }
    switch (comparison->type) {
    case 0: {
        s8 difference;
        s8 currentValue = *(s8 *)data;
        s8 previousValue = *(s8 *)shadow;
        difference = currentValue - previousValue < 0 ? previousValue - currentValue : currentValue - previousValue;

        if (comparison->mode == 1) {
            return difference != 0;
        }
        return (s8)comparison->tolerance < difference;
    }
    case 1: {
        u8 currentValue = *(u8 *)data;
        u8 previousValue = *(u8 *)shadow;
        u8 difference = currentValue - previousValue < 0 ? previousValue - currentValue : currentValue - previousValue;

        if (comparison->mode == 1) {
            return difference != 0;
        }
        return (u8)comparison->tolerance < difference;
    }
    case 2: {
        s16 currentValue = *(s16 *)data;
        s16 previousValue = *(s16 *)shadow;
        s16 difference = currentValue - previousValue < 0 ? previousValue - currentValue : currentValue - previousValue;

        if (comparison->mode == 1) {
            return difference != 0;
        }
        return (s16)comparison->tolerance < difference;
    }
    case 3: {
        u16 currentValue = *(u16 *)data;
        u16 previousValue = *(u16 *)shadow;
        s16 delta = currentValue - previousValue;
        u16 difference = delta < 0 ? -delta : delta;

        if (comparison->mode == 1) {
            return difference != 0;
        }
        return (u16)comparison->tolerance < difference;
    }
    case 4: {
        s32 difference = *(s32 *)data - *(s32 *)shadow;

        if (difference < 0) {
            difference = *(s32 *)shadow - *(s32 *)data;
        }

        if (comparison->mode == 1) {
            return difference != 0;
        }
        return (s32)comparison->tolerance < difference;
    }
    case 5: {
        u32 currentValue = *(u32 *)data;
        u32 previousValue = *(u32 *)shadow;
        u32 difference = (s32)(currentValue - previousValue) < 0 ? previousValue - currentValue : currentValue - previousValue;

        if (comparison->mode == 1) {
            return difference != 0;
        }
        return (u32)comparison->tolerance < difference;
    }
    case 6: {
        f32 difference = *(f32 *)data - *(f32 *)shadow;

        if (difference < 0.0f) {
            difference = -difference;
        }
        if (comparison->mode == 1) {
            return difference != 0.0f;
        }
        return comparison->tolerance < difference;
    }
    case 7: {
        double difference = *(double *)data - *(double *)shadow;

        if (difference < 0.0) {
            difference = -difference;
        }
        if (comparison->mode == 1) {
            return difference != 0.0;
        }
        return difference > comparison->tolerance;
    }
    /* Vector types compare squared distance against squared tolerance. */
    case 8: {
        s32 dx = ((s16 *)data)[0] - ((s16 *)shadow)[0];
        s32 dy = ((s16 *)data)[1] - ((s16 *)shadow)[1];

        return !((f32)(dx * dx + dy * dy) <= comparison->tolerance * comparison->tolerance);
    }
    case 9: {
        s32 dx = ((s16 *)data)[0] - ((s16 *)shadow)[0];
        s32 dy = ((s16 *)data)[1] - ((s16 *)shadow)[1];
        s32 dz = ((s16 *)data)[2] - ((s16 *)shadow)[2];

        return !((f32)(dx * dx + dy * dy + dz * dz) <= comparison->tolerance * comparison->tolerance);
    }
    case 10: {
        s32 dx = ((s32 *)data)[0] - ((s32 *)shadow)[0];
        s32 dy = ((s32 *)data)[1] - ((s32 *)shadow)[1];

        return !((f32)(dx * dx + dy * dy) <= comparison->tolerance * comparison->tolerance);
    }
    case 11: {
        s32 dx = ((s32 *)data)[0] - ((s32 *)shadow)[0];
        s32 dy = ((s32 *)data)[1] - ((s32 *)shadow)[1];
        s32 dz = ((s32 *)data)[2] - ((s32 *)shadow)[2];

        return !((f32)(dx * dx + dy * dy + dz * dz) <= comparison->tolerance * comparison->tolerance);
    }
    case 12: {
        f32 dx = ((f32 *)data)[0] - ((f32 *)shadow)[0];
        f32 dy = ((f32 *)data)[1] - ((f32 *)shadow)[1];

        return !(dx * dx + dy * dy <= comparison->tolerance * comparison->tolerance);
    }
    case 13: {
        f32 dx = ((f32 *)data)[0] - ((f32 *)shadow)[0];
        f32 dy = ((f32 *)data)[1] - ((f32 *)shadow)[1];
        f32 dz = ((f32 *)data)[2] - ((f32 *)shadow)[2];

        return !(dx * dx + dy * dy + dz * dz <= comparison->tolerance * comparison->tolerance);
    }
    case 14:
        return !((((double *)data)[0] - ((double *)shadow)[0]) * (((double *)data)[0] - ((double *)shadow)[0]) +
                     (((double *)data)[1] - ((double *)shadow)[1]) * (((double *)data)[1] - ((double *)shadow)[1]) <=
                 comparison->tolerance * comparison->tolerance);
    case 15:
        return !((((double *)data)[0] - ((double *)shadow)[0]) * (((double *)data)[0] - ((double *)shadow)[0]) +
                     (((double *)data)[1] - ((double *)shadow)[1]) * (((double *)data)[1] - ((double *)shadow)[1]) +
                     (((double *)data)[2] - ((double *)shadow)[2]) * (((double *)data)[2] - ((double *)shadow)[2]) <=
                 comparison->tolerance * comparison->tolerance);
    }
    return 0;
}
/* localdecomp:end dme_field_value_changed */
/* localdecomp:start dme_object_field_changed */
/* dme_object_field_changed: Check the indexed object field against its shadow. Pass the object
 * ID to a mode 5 callback or compare each element. Return the callback result or a change flag. */
s32 dme_object_field_changed(SerializedObject *object, s32 objectId, u8 index)
{
    ObjectTypeLayout *typeLayout;
    ObjectFieldLayout *layout;
    ObjectField *field;
    ObjectFieldCall call;
    u8 *data;
    u8 *shadow;
    s32 (*callback)(ObjectFieldCall *);
    s32 element;

    if (object == 0) {
        return 0;
    }
    typeLayout = &dme_object_type_layouts[object->type];
    if (typeLayout == 0) {
        return 0;
    }
    layout = &typeLayout->layout;
    field = layout->fields[index];
    if (field == 0) {
        return 0;
    }
    data = object->data + layout->offsets[index];
    if (data == 0) {
        return 0;
    }
    shadow = object->shadow + layout->offsets[index];
    if (shadow == 0) {
        return 0;
    }
    if (field->comparisonMode == 5) {
        call.context = objectId;
        call.index = index;
        call.data = data;
        call.shadow = shadow;
        call.size = field->size;
        call.count = field->count;
        callback = (s32 (*)(ObjectFieldCall *))field->comparison;
        if (callback != 0) {
            return callback(&call);
        }
        return 0;
    }
    for (element = 0; element < (s32)field->count; element++) {
        if (dme_field_value_changed(field, data, shadow) != 0) {
            return 1;
        }
        data += field->size;
        shadow += field->size;
    }
    return 0;
}
/* localdecomp:end dme_object_field_changed */
/* localdecomp:start dme_pack_stream_chunk */
/* What 001715E8 reads of the slot 0016F130 returns: the object's base address,
 * two positions inside it, and its incoming ring. */
typedef struct {
    u8 state;
    u8 streamFlags;
    u8 streamMode;
    u8 type;
    u8 active;
    u8 isBroadcast;
    u8 pad06[10];
    u8 *base;
    u8 *cursor;
    u8 *limit;
    u8 pad1C[0x10];
    DmeRing buffer;
} SendingStream;

/* The 12-byte header written before the object's bytes. */
typedef struct {
    u8 id;
    u8 isBroadcast;
    u8 type;
    u8 streamFlags;
    u8 streamMode;
    u8 pad05;
    u16 cursor;
    u16 limit;
    u16 size;
} StreamHeader;

extern ObjectSlot *dme_get_stream_slot(u32 index);
extern void *func_0011D380(void *, const void *, u32);
extern s32 dme_ring_is_wrapped(DmeRing *, s32 *);
extern s32 dme_ring_normalize(DmeRing *, s32);
extern s32 dme_ring_read_pointer(DmeRing *, u8 **);

/* dme_pack_stream_chunk: Write the stream ID, relative offsets and size to the destination,
 * then copy that many queued bytes. Return the header plus payload length or zero on failure. */
s32 dme_pack_stream_chunk(u8 *destination, s32 id, s32 size) {
    StreamHeader header;
    s32 wrapped;
    u8 *data;
    SendingStream *slot;
    s32 cursorOffset;
    s32 limitOffset;

    data = 0;
    wrapped = 0;

    if (destination == 0) {
        return 0;
    }
    if (size <= 0) {
        return 0;
    }
    slot = (SendingStream *)dme_get_stream_slot(id);
    if (slot == 0) {
        return 0;
    }
    header.id = id;
    header.isBroadcast = slot->isBroadcast;
    header.type = slot->type;
    header.streamFlags = slot->streamFlags;
    header.streamMode = slot->streamMode;
    header.size = size;
    cursorOffset = slot->cursor - slot->base;
    limitOffset = slot->limit - slot->base;
    header.cursor = cursorOffset;
    header.limit = limitOffset;
    func_0011D380(destination, &header, sizeof(header));
    if (dme_ring_is_wrapped(&slot->buffer, &wrapped) != 0) {
        return 0;
    }
    if (wrapped != 0) {
        if (dme_ring_normalize(&slot->buffer, 1) != 0) {
            return 0;
        }
        func_0011D380(slot->base, slot->buffer.data, slot->buffer.capacity);
    }
    if (dme_ring_read_pointer(&slot->buffer, &data) != 0) {
        return 0;
    }
    func_0011D380(destination + sizeof(header), data, size);
    return size + sizeof(header);
}
/* localdecomp:end dme_pack_stream_chunk */
