#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_map_peer_error(s32, s32);
extern s32 peer_api_leave(PeerState *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start dme_open_peer_streams */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 4 diffs: the order of four stores into config (retail stores +0x08 first, then
 * +0x00, +0x04, +0x10); all 24 orders of those four assignments were tried. Retail's instructions,
 * with symbol names. */
#if 0 /* C version (4 diffs) */
typedef struct {
    s32 version;
    s32 enabled;
    u32 count;
    s32 mediaCapacity;
    s32 mode;
    s32 inputChannels;
    s32 inputBits;
    s32 inputRate;
    s32 outputChannels;
    s32 outputBits;
    s32 outputRate;
    s32 readAudio;
    s32 readContext;
    s32 deliverAudio;
    s32 deliveryContext;
    s32 frameWidth;
    s32 frameHeight;
    void *onQuery;
    void *queryContext;
    void *onData;
    void *dataContext;
} StreamParams;

typedef struct {
    s32 id;
    s32 capacity;
    s32 active;
    s32 status;
    StreamParams params;
    void *handle;
    s32 ready;
    s32 enabled;
    s32 keys[64];
} StreamGroup;

typedef struct {
    s32 port;
    s32 inputChannels;
    s32 inputBits;
    s32 inputRate;
    s32 outputChannels;
    s32 outputBits;
    s32 outputRate;
    s32 frameWidth;
    s32 frameHeight;
    u8 pad24[4];
    s32 mediaCapacity;
    s32 socketOptions;
    void *readAudio;
    void *deliverAudio;
    void *onQuery;
    void *onData;
} StreamConfig;

typedef struct {
    s32 type;
    u8 address[16];
    s32 port;
} StreamServer;

/* 0017C130.c defines it void, but it leaves func_00175FB8's result in $v0 and this caller uses it. */

extern DmeRuntime *dme_runtime;

extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *dst, const char *format, ...);
extern s32 dme_get_resolver(void **out);

/* dme_open_peer_streams: Allocate a group for connectionId with capacity clients. Create the
 * channels in params and start a server connection for type 3. Return 0 or the first setup error. */
s32 dme_open_peer_streams(s32 connectionId, s32 capacity, StreamParams *params) {
    extern char dme_channel_name_format[];
    extern StreamGroup *dme_allocate_peer_slot(s32 id, s32 count);
    extern s32 peer_api_open(void **out, void *params);
    extern s32 dme_map_peer_error(s32, s32);
    extern s32 peer_channel_mode(s32 mode, s32 *value);
    extern s32 peer_api_create_channel(void *handle, s32 mode, s32 *key, char *name);
    extern s32 peer_api_leave(void *handle, s32 key);
    extern s32 peer_api_connect(void *handle, u8 *address, s32 port, void *callback);
    extern s32 peer_request_stream_data(s32 id, s32 *out, s32 x, s32 y);
    extern s32 peer_deliver_stream_data(s32 id, s32 key, s32 x, s32 y, s32 z);
    extern s32 peer_request_image(void *id, void *first, void *second, void *third);
    extern s32 peer_deliver_image(void *id, void *data, s32 size);
    extern s32 dme_enable_peer_slot(void *handle);
    char name[64];
    StreamConfig config;
    s32 mode;
    StreamServer *server = 0;
    s32 key = 0;
    StreamGroup *group;
    s32 result;
    u32 channelIndex;

    if (params->count > 64) {
        return 23;
    }
    group = dme_allocate_peer_slot(connectionId, capacity);
    if (group == 0) {
        return 41;
    }
    func_0011D380(&group->params, params, sizeof(StreamParams));
    func_0011D534(&config, 0, sizeof(config));
    config.mediaCapacity = group->params.mediaCapacity;
    config.port = dme_runtime->port;
    config.inputChannels = params->inputChannels;
    config.outputChannels = params->outputChannels;
    config.inputBits = params->inputBits;
    config.outputBits = params->outputBits;
    config.inputRate = params->inputRate;
    config.outputRate = params->outputRate;
    config.frameWidth = params->frameWidth;
    config.frameHeight = params->frameHeight;
    config.socketOptions = dme_runtime->field60;
    if (params->deliverAudio != 0 || params->readAudio != 0) {
        config.readAudio = peer_request_stream_data;
        config.deliverAudio = peer_deliver_stream_data;
    }
    if (params->onQuery != 0) {
        config.onQuery = peer_request_image;
    }
    if (params->onData != 0) {
        config.onData = peer_deliver_image;
    }
    result = dme_map_peer_error(peer_api_open(&group->handle, &config), 42);
    if (result != 0) {
        return result;
    }
    result = peer_channel_mode(group->params.mode, &mode);
    if (result != 0) {
        return result;
    }
    channelIndex = 0;
    if (group->params.count != 0) {
        do {
            func_00120048(name, dme_channel_name_format, channelIndex);
            result = dme_map_peer_error(peer_api_create_channel(group->handle, mode, &key, name), 42);
            if (result != 0) {
                return result;
            }
            group->keys[channelIndex] = key;
            channelIndex++;
        } while (channelIndex < group->params.count);
    }
    if (channelIndex != 0) {
        result = dme_map_peer_error(peer_api_leave(group->handle, key), 42);
        if (result != 0) {
            return result;
        }
    }
    group->active = 1;
    result = dme_get_resolver((void **)&server);
    if (result != 0) {
        return result;
    }
    if (server == 0) {
        return 10;
    }
    /* Server-backed streams wait for the open callback before enabling delivery. */
    if (server->type == 3) {
        group->ready = 0;
        result = dme_map_peer_error(peer_api_connect(group->handle, server->address, server->port, dme_enable_peer_slot), 42);
        if (result != 0) {
            return result;
        }
    } else {
        group->enabled = 1;
    }
    group->status = 1;
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_open_peer_streams\n"
    ".ent dme_open_peer_streams\n"
    "dme_open_peer_streams:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0xC0\n"
    "	addiu $2, $0, 0x17\n"
    "	sd $16, 0x90($sp)\n"
    "	daddu $16, $6, $0\n"
    "	sd $17, 0x98($sp)\n"
    "	sd $18, 0xA0($sp)\n"
    "	sd $19, 0xA8($sp)\n"
    "	sd $31, 0xB0($sp)\n"
    "	sw $0, 0x88($sp)\n"
    "	lw $3, 0x8($16)\n"
    "	sltiu $3, $3, 0x41\n"
    "	beqz $3, .L00174E34\n"
    "	sw $0, 0x84($sp)\n"
    "	jal dme_allocate_peer_slot\n"
    "	nop\n"
    "	daddu $18, $2, $0\n"
    "	beqz $18, .L00174E34\n"
    "	addiu $2, $0, 0x29\n"
    "	addiu $4, $18, 0x10\n"
    "	daddu $5, $16, $0\n"
    "	jal func_0011D380\n"
    "	addiu $6, $0, 0x54\n"
    "	daddu $5, $0, $0\n"
    "	addiu $17, $sp, 0x40\n"
    "	addiu $6, $0, 0x40\n"
    "	jal func_0011D534\n"
    "	daddu $4, $17, $0\n"
    "	lw $3, 0x1C($18)\n"
    "	lui $2, %hi(dme_runtime_short)\n"
    "	lw $10, 0x14($16)\n"
    "	lw $11, %lo(dme_runtime_short)($2)\n"
    "	sw $3, 0x68($sp)\n"
    "	lw $2, 0x5C($11)\n"
    "	lw $3, 0x18($16)\n"
    "	lw $9, 0x20($16)\n"
    "	lw $4, 0x24($16)\n"
    "	lw $5, 0x1C($16)\n"
    "	lw $6, 0x28($16)\n"
    "	lw $7, 0x3C($16)\n"
    "	lw $8, 0x40($16)\n"
    "	sw $3, 0x48($sp)\n"
    "	sw $2, 0x40($sp)\n"
    "	sw $10, 0x44($sp)\n"
    "	sw $9, 0x50($sp)\n"
    "	sw $4, 0x54($sp)\n"
    "	sw $5, 0x4C($sp)\n"
    "	sw $6, 0x58($sp)\n"
    "	sw $7, 0x5C($sp)\n"
    "	sw $8, 0x60($sp)\n"
    "	lw $3, 0x34($16)\n"
    "	lw $2, 0x60($11)\n"
    "	bnez $3, .L00174CC0\n"
    "	sw $2, 0x6C($sp)\n"
    "	lw $2, 0x2C($16)\n"
    "	beql $2, $0, .L00174CDC\n"
    "	lw $2, 0x44($16)\n"
    ".L00174CC0:\n"
    "	lui $2, %hi(peer_request_stream_data)\n"
    "	lui $3, %hi(peer_deliver_stream_data)\n"
    "	addiu $2, $2, %lo(peer_request_stream_data)\n"
    "	addiu $3, $3, %lo(peer_deliver_stream_data)\n"
    "	sw $2, 0x70($sp)\n"
    "	sw $3, 0x74($sp)\n"
    "	lw $2, 0x44($16)\n"
    ".L00174CDC:\n"
    "	beqz $2, .L00174CEC\n"
    "	lui $2, %hi(peer_request_image)\n"
    "	addiu $2, $2, %lo(peer_request_image)\n"
    "	sw $2, 0x78($sp)\n"
    ".L00174CEC:\n"
    "	lw $2, 0x4C($16)\n"
    "	beqz $2, .L00174D00\n"
    "	lui $2, %hi(peer_deliver_image)\n"
    "	addiu $2, $2, %lo(peer_deliver_image)\n"
    "	sw $2, 0x7C($sp)\n"
    ".L00174D00:\n"
    "	daddu $5, $17, $0\n"
    "	jal peer_api_open\n"
    "	addiu $4, $18, 0x64\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal dme_map_peer_error\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $4, 0x20($18)\n"
    "	jal peer_channel_mode\n"
    "	addiu $5, $sp, 0x80\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $2, 0x18($18)\n"
    "	beqz $2, .L00174D9C\n"
    "	daddu $17, $0, $0\n"
    "	lui $19, %hi(dme_channel_name_format)\n"
    "	addiu $16, $18, 0x70\n"
    ".L00174D48:\n"
    "	daddu $4, $sp, $0\n"
    "	daddu $6, $17, $0\n"
    "	addiu $5, $19, %lo(dme_channel_name_format)\n"
    "	jal func_00120048\n"
    "	addiu $17, $17, 0x1\n"
    "	lw $4, 0x64($18)\n"
    "	lw $5, 0x80($sp)\n"
    "	addiu $6, $sp, 0x84\n"
    "	jal peer_api_create_channel\n"
    "	daddu $7, $sp, $0\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal dme_map_peer_error\n"
    "	daddu $4, $2, $0\n"
    "	bnel $2, $0, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $2, 0x84($sp)\n"
    "	sw $2, 0x0($16)\n"
    "	lw $2, 0x18($18)\n"
    "	sltu $2, $17, $2\n"
    "	bnez $2, .L00174D48\n"
    "	addiu $16, $16, 0x4\n"
    ".L00174D9C:\n"
    "	beqz $17, .L00174DC0\n"
    "	lw $5, 0x84($sp)\n"
    "	jal peer_api_leave\n"
    "	lw $4, 0x64($18)\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal dme_map_peer_error\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    ".L00174DC0:\n"
    "	addiu $16, $0, 0x1\n"
    "	addiu $4, $sp, 0x88\n"
    "	jal dme_get_resolver\n"
    "	sw $16, 0x8($18)\n"
    "	bnel $2, $0, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    "	lw $3, 0x88($sp)\n"
    "	beqz $3, .L00174E34\n"
    "	addiu $2, $0, 0xA\n"
    "	lw $3, 0x0($3)\n"
    "	addiu $2, $0, 0x3\n"
    "	bnel $3, $2, .L00174E28\n"
    "	sw $16, 0x6C($18)\n"
    "	sw $0, 0x68($18)\n"
    "	lui $7, %hi(dme_enable_peer_slot)\n"
    "	lw $4, 0x64($18)\n"
    "	addiu $7, $7, %lo(dme_enable_peer_slot)\n"
    "	lw $5, 0x88($sp)\n"
    "	lw $6, 0x14($5)\n"
    "	jal peer_api_connect\n"
    "	addiu $5, $5, 0x4\n"
    "	addiu $5, $0, 0x2A\n"
    "	jal dme_map_peer_error\n"
    "	daddu $4, $2, $0\n"
    "	bnez $2, .L00174E38\n"
    "	ld $16, 0x90($sp)\n"
    ".L00174E28:\n"
    "	addiu $3, $0, 0x1\n"
    "	daddu $2, $0, $0\n"
    "	sw $3, 0xC($18)\n"
    ".L00174E34:\n"
    "	ld $16, 0x90($sp)\n"
    ".L00174E38:\n"
    "	ld $17, 0x98($sp)\n"
    "	ld $18, 0xA0($sp)\n"
    "	ld $19, 0xA8($sp)\n"
    "	ld $31, 0xB0($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0xC0\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_open_peer_streams\n"
);
#endif
/* localdecomp:end dme_open_peer_streams */

extern PeerSlot *dme_peer_slots[4];
extern PeerSlot *dme_find_peer_slot(void *);
extern s32 peer_api_disconnect(void *);
extern void peer_api_close(void *);
extern s32 dme_free_peer_slot(DmeConnection *);

/* localdecomp:start dme_close_peer_streams */
/* dme_close_peer_streams: Disconnect the peer service and free the recipient table for
 * connection. Return 0 or 23 for an unknown connection. */
s32 dme_close_peer_streams(DmeConnection *connection) {
    PeerSlot *slot = dme_find_peer_slot(connection);

    if (!slot) {
        return 23;
    }
    peer_api_disconnect(slot->handle);
    peer_api_close(slot->handle);
    slot->active = 0;
    slot->handle = 0;
    slot->status = 0;
    dme_free_peer_slot(connection);
    return 0;
}
/* localdecomp:end dme_close_peer_streams */

extern PeerSlot *dme_find_peer_slot(void *);
extern PeerRecipient *dme_peer_recipient(PeerSlot *, u32);
extern s32 peer_api_set_id(PeerState *, u32);
extern s32 dme_map_peer_error(s32, s32);

/* localdecomp:start dme_connect_peer_recipient */
/* dme_connect_peer_recipient: Connect entryId on sessionId and mark the recipient ready. Return
 * 0, 23 for a bad slot or 42 for a failed connection. */
s32 dme_connect_peer_recipient(void *sessionId, s32 entryId) {
    PeerSlot *session;
    PeerRecipient *entry;
    s32 result;

    session = dme_find_peer_slot(sessionId);
    if (!session) {
        return 0x17;
    }

    entry = dme_peer_recipient(session, entryId);
    if (!entry) {
        return 0x17;
    }

    result = dme_map_peer_error(peer_api_set_id(session->handle, entryId), 0x2A);
    if (result) {
        return result;
    }

    entry->active = 1;
    entry->configured = 1;
    entry->complete = 1;
    return result;
}
/* localdecomp:end dme_connect_peer_recipient */

/* localdecomp:start dme_has_peer_streams */
extern PeerSlot *dme_find_peer_slot(void *);

/* dme_has_peer_streams: Return whether connection has an active peer slot. */
s32 dme_has_peer_streams(void **connection) {
    return dme_find_peer_slot(connection) != 0;
}
/* localdecomp:end dme_has_peer_streams */

extern PeerSlot *dme_peer_slots[4];
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *);

/* localdecomp:start dme_allocate_peer_slot */
/* dme_allocate_peer_slot: Allocate or resize the slot for transportId and number its count
 * recipients. Return the slot or null on allocation failure or a count outside 1 to 256. */
PeerSlot *dme_allocate_peer_slot(s32 transportId, s32 count) {
    PeerSlot *group;
    PeerRecipient *entry;
    PeerSlot **slot;
    s32 clientId;

    if (count < 1 || count > 256) {
        return 0;
    }

    slot = dme_peer_slots + transportId;
    if (*slot == 0 && dme_heap_calloc(slot, 0x19CUL) != 0) {
        return 0;
    }

    group = *slot;
    if (group->items) {
        dme_heap_free(&group->items);
    }

    if (dme_heap_calloc(&group->items, (u32)(count * 16)) != 0) {
        dme_heap_free(slot);
        return 0;
    }

    entry = group->items;
    clientId = 0;
    while (clientId < count) {
        entry->destination = clientId;
        ++clientId;
        ++entry;
    }
    group->id = transportId;
    group->capacity = count;
    return group;
}
/* localdecomp:end dme_allocate_peer_slot */

extern PeerSlot *dme_peer_slots[4];
extern s32 dme_heap_free(void *);

/* localdecomp:start dme_free_peer_slot */
/* dme_free_peer_slot: Free the recipient array and slot for connection. Return 0 or 23 if either
 * connection or slot is absent. */
s32 dme_free_peer_slot(DmeConnection *connection) {
    PeerSlot **slot;
    PeerSlot *entry;

    if (connection == 0) {
        return 0x17;
    }
    slot = &dme_peer_slots[connection->transport];
    entry = *slot;
    if (entry == 0) {
        return 0x17;
    }
    if (entry->items != 0) {
        dme_heap_free(&entry->items);
    }
    dme_heap_free(slot);
    *slot = 0;
    return 0;
}
/* localdecomp:end dme_free_peer_slot */

extern PeerSlot *dme_peer_slots_short[];

/* localdecomp:start dme_find_peer_slot */
/* dme_find_peer_slot: Return the active slot for the transport of connection, or null. */
PeerSlot *dme_find_peer_slot(void *connection) {
    PeerSlot *slot;

    if (connection != 0) {
        slot = dme_peer_slots_short[((DmeConnection *)connection)->transport];
        if (slot != 0 && slot->active != 0) {
            return slot;
        }
    }
    return 0;
}
/* localdecomp:end dme_find_peer_slot */

extern PeerSlot *dme_peer_slots[4];

/* localdecomp:start dme_find_peer_handle */
/* dme_find_peer_handle: Search the four active transport slots for handle. Return its slot or
 * null. */
PeerSlot *dme_find_peer_handle(void *handle) {
    s32 transportId;

    for (transportId = 0; transportId < 4; transportId++) {
        PeerSlot *slot = dme_peer_slots[transportId];

        if (slot && slot->active && handle == slot->handle) {
            return slot;
        }
    }
    return 0;
}
/* localdecomp:end dme_find_peer_handle */

LINKER_REMNANT("asm/mp_core/remnants", func_00175158);

/* localdecomp:start dme_peer_recipient */
/* dme_peer_recipient: Return the recipient at index in slot or null if absent or out of range. */
PeerRecipient *dme_peer_recipient(PeerSlot *slot, u32 index) {
    if (!slot->items) {
        return 0;
    }
    if (index >= slot->capacity) {
        return 0;
    }
    return slot->items + index;
}
/* localdecomp:end dme_peer_recipient */

extern PeerSlot *dme_find_peer_slot(void *);
extern PeerRecipient *dme_peer_recipient(PeerSlot *, u32);
extern s32 dme_send_peer_config(PeerSlot *, PeerRecipient *);

/* localdecomp:start dme_open_stream_client */
/* dme_open_stream_client: Mark client active on connection and send its configuration if enabled.
 * Return 0, 23 for invalid input or the send error. */
s32 dme_open_stream_client(DmeConnection *connection, s32 client) {
    PeerSlot *slot;
    PeerRecipient *entry;
    s32 result;

    slot = dme_find_peer_slot(connection);
    if (slot == 0) {
        return 0x17;
    }
    entry = dme_peer_recipient(slot, client);
    if (entry == 0) {
        return 0x17;
    }
    entry->active = 1;
    if (slot->enabled) {
        result = dme_send_peer_config(slot, entry);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end dme_open_stream_client */

extern PeerSlot *dme_find_peer_slot(void *);
extern PeerRecipient *dme_peer_recipient(PeerSlot *, u32);
extern void peer_api_remove_member(PeerState *ptr, u32 id);

/* localdecomp:start dme_close_stream_client */
/* dme_close_stream_client: Remove any configured recipient at index on connection and clear its
 * flags. Return 0 or 23 for a missing slot or recipient. */
s32 dme_close_stream_client(void *connection, u32 index) {
    PeerSlot *slot;
    PeerRecipient *recipient;

    slot = dme_find_peer_slot(connection);
    if (slot == 0) {
        return 0x17;
    }
    recipient = dme_peer_recipient(slot, index);
    if (recipient == 0) {
        return 0x17;
    }
    if (recipient->configured != 0) {
        peer_api_remove_member(slot->handle, index);
        recipient->configured = 0;
    }
    recipient->active = 0;
    recipient->complete = 0;
    return 0;
}
/* localdecomp:end dme_close_stream_client */

typedef struct { u32 reserved; u32 id; u32 alternateAddress; u32 alternatePort; u32 primaryAddress; u32 primaryPort; u32 channelKey; } PeerConfig;
extern PeerSlot *dme_find_peer_slot(void *);
extern s32 dme_map_peer_error(s32, s32);
extern PeerRecipient *dme_peer_recipient(PeerSlot *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 peer_api_register_member(PeerState *, PeerParamsBlock *);

/* localdecomp:start dme_apply_peer_config */
/* dme_apply_peer_config: Reorder the fields of request into a peer record for connection and mark
 * its recipient configured. Return 0, 23 for invalid input or 42 on failure. */
s32 dme_apply_peer_config(DmeConnection *connection, const PeerConfig *request) {
    PeerParamsBlock params;
    PeerSlot *slot;
    PeerRecipient *entry;
    s32 result;

    slot = dme_find_peer_slot(connection);
    if (!slot) {
        return 0x17;
    }
    entry = dme_peer_recipient(slot, request->id);
    if (!entry) {
        return 0x17;
    }

    func_0011D534(&params, 0, sizeof(params));
    /* Undo the wire ordering used by message 0x18. */
    params.field04 = request->alternateAddress;
    params.field0C = request->alternatePort;
    params.field00 = request->primaryAddress;
    params.field08 = request->primaryPort;
    params.field10 = request->channelKey;
    params.id = request->id;
    params.flags = 0;

    result = dme_map_peer_error(peer_api_register_member(slot->handle, &params), 0x2A);
    if (result != 0) {
        return result;
    }
    entry->configured = 1;
    return result;
}
/* localdecomp:end dme_apply_peer_config */
