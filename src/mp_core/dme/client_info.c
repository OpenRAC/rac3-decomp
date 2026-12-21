#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern SessionApi *dme_session_api;
extern ClientInfo **dme_client_info_table;
extern void *dme_alloc_zeroed(u32 size);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_init_client_info */
/* dme_init_client_info: Allocate and clear the 256 client slots, reset the session count and
 * return the table. */
void *dme_init_client_info(void) {
    dme_client_info_table = dme_alloc_zeroed(256 * sizeof(*dme_client_info_table));
    if (dme_session_api) {
        dme_session_api->count = 0;
    }
    return func_0011D534(dme_client_info_table, 0, 256 * sizeof(*dme_client_info_table));
}
/* localdecomp:end dme_init_client_info */

extern SessionApi *dme_session_api;
extern ClientInfo **dme_client_info_table;

/* localdecomp:start dme_get_client_info */
/* dme_get_client_info: Return the record for index if connection owns the active session and
 * the table exists, otherwise null. */
ClientInfo *dme_get_client_info(DmeConnection *connection, s32 index) {
    if (dme_session_api && connection && connection == dme_session_api->connection && (u32)index < 256 && dme_client_info_table) {
        return dme_client_info_table[index];
    }
    return 0;
}
/* localdecomp:end dme_get_client_info */

LINKER_REMNANT("asm/mp_core/remnants", func_0014A4E8);

extern ClientInfo **dme_client_info_table;
extern void *dme_alloc_zeroed(u32 size);

/* localdecomp:start dme_alloc_client_info */
/* dme_alloc_client_info: Allocate and store a client record for index on connection. Return the
 * record or null. */
ClientInfo *dme_alloc_client_info(DmeConnection *connection, s32 index) {
    if ((u32)index >= 256) {
        return 0;
    }
    if (connection) {
        return dme_client_info_table[index] = dme_alloc_zeroed(sizeof(ClientInfo));
    }
    return 0;
}
/* localdecomp:end dme_alloc_client_info */

typedef struct {
    u8 index;
    u8 pad01[7];
    u16 playerObject;
    u16 objectBase;
    u16 objectCount;
    u16 streamBase;
    u16 streamCount;
    u8 pad12[4];
    char name[12];
    u8 pad22[2];
} ClientRecord;

extern ClientInfo **dme_client_info_table;
extern SessionApi *dme_session_api;
extern const char dme_version_format[];

extern void dme_free_slot(void *slot);
extern DmeConnection *dme_connection_at(u32 index);
extern s32 dme_client_byte(s32 client);
extern char *func_00120D28(char *dst, const char *src, u32 size);
extern s32 dme_send_control(DmeConnection *connection, s32 target, s32 id, s32 size, void *payload);
extern s32 func_00120048(char *dst, const char *format, ...);

/* localdecomp:start dme_free_client_info */
/* dme_free_client_info: Release the record at index for a non-null connection if the index is
 * in range. */
void dme_free_client_info(DmeConnection *connection, s32 index) {
    if ((u32)index >= 256) {
        return;
    }
    if (connection) {
        dme_free_slot(&dme_client_info_table[index]);
    }
}
/* localdecomp:end dme_free_client_info */

/* localdecomp:start dme_clear_client_info */
/* dme_clear_client_info: Release every client record for connection and reset the session
 * count. */
void dme_clear_client_info(DmeConnection *connection) {
    s32 i;

    if (connection && dme_client_info_table) {
        for (i = 0; i < 256; i++) {
            dme_free_client_info(connection, i);
        }
    }
    if (dme_session_api) {
        dme_session_api->count = 0;
    }
}
/* localdecomp:end dme_clear_client_info */

/* localdecomp:start dme_clear_all_clients */
/* dme_clear_all_clients: Clear client information for each of the four connection slots during
 * shutdown. */
void dme_clear_all_clients(void) {
    u32 i;

    if (dme_client_info_table) {
        for (i = 0; i < 4; i++) {
            dme_clear_client_info(dme_connection_at(i));
        }
    }
    if (dme_session_api) {
        dme_session_api->count = 0;
    }
}
/* localdecomp:end dme_clear_all_clients */

/* localdecomp:start dme_destroy_client_table */
/* dme_destroy_client_table: Release the table after the client records have been cleared. */
void dme_destroy_client_table(void) {
    dme_free_slot(&dme_client_info_table);
}
/* localdecomp:end dme_destroy_client_table */

/* localdecomp:start dme_send_client_info */
/* dme_send_client_info: Send the local name and object and stream ranges on connection to
 * target, or all clients for -1. Return zero after submitting record 15 or a validation or
 * state error. */
s32 dme_send_client_info(DmeConnection *connection, s32 target) {
    ClientRecord record;
    ClientInfo *info = 0;
    DmeClient *session;

    if (target < -1 || target > 255) {
        return 23;
    }
    if (!connection) {
        return 8;
    }
    session = connection->local;
    if (!session) {
        return 8;
    }
    if (dme_session_api) {
        info = dme_session_api->getClient(connection, connection->index);
    }
    if (!info || !dme_session_api) {
        return 21;
    }

    /* The client record is sent only once the session has joined. */
    if (session->state == 4 || session->state == 5) {
        record.index = dme_client_byte(connection->index);
        record.playerObject = info->playerObject;
        record.objectBase = info->objectBase;
        record.objectCount = info->objectCount;
        record.streamBase = info->streamBase;
        record.streamCount = info->streamCount;
        func_00120D28(record.name, info->name, sizeof(record.name));
        dme_send_control(dme_session_api->connection, target, 15, sizeof(record), &record);
        return 0;
    }
    return 21;
}
/* localdecomp:end dme_send_client_info */
TEXT_FILL(1);

/* localdecomp:start dme_format_version */
/* dme_format_version: Write the library version 2.7.10 into version. Return 23 for null or zero
 * on success. */
s32 dme_format_version(char *version) {
    if (!version) {
        return 23;
    }
    func_00120048(version, dme_version_format, 2, 7, 10);
    return 0;
}
/* localdecomp:end dme_format_version */

LINKER_REMNANT("asm/mp_core/remnants", func_0014A7C0);
