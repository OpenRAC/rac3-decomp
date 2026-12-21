#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern void dme_inject_packet(u32 address, s32 port, void *data, s32 size);
extern void dme_on_peer_update(s32 client, s32 connected);
extern void dme_on_transport_event(void *source, u8 kind, s32 first, s32 second, s32 flags, s32 size, void *data);
extern s32 dme_session_slot(void);
/* --- end of declarations from other files --- */

extern SessionApi *dme_session_api;

/* localdecomp:start dme_session_slot */
/* dme_session_slot: Return the current session connection slot or -1 if there is no active
 * connection. */
s32 dme_session_slot(void) {
    if (dme_session_api && dme_session_api->connection) {
        return dme_session_api->connection->slot;
    }
    return -1;
}
/* localdecomp:end dme_session_slot */

extern DmeRuntime *dme_runtime;
extern SessionApi *dme_session_api;
extern MessageCallback dme_message_callback;
extern void *dme_message_user;
extern DmeConnection *dme_connection_at(u32 slot);
extern s32 dme_send_client_info(DmeConnection *connection, s32 target);
extern void dme_receive(s32 index, DmeConnection *connection, s32 client, void *data, s32 size);
extern s32 dme_session_slot(void);

/* localdecomp:start dme_inject_packet */
/* dme_inject_packet: Save sender address and port. Dispatch size bytes of data without a
 * connection using client 256 for an unassigned sender. */
void dme_inject_packet(u32 address, s32 port, void *data, s32 size) {
    dme_runtime->address = address;
    dme_runtime->peerPort = port;
    dme_receive(dme_session_slot(), 0, 256, data, size);
}
/* localdecomp:end dme_inject_packet */

/* localdecomp:start dme_on_peer_update */
/* dme_on_peer_update: Send the local client record to client when connected and the session is
 * running. */
void dme_on_peer_update(s32 client, s32 connected) {
    if (dme_session_api && connected && dme_session_api->running) {
        dme_send_client_info(dme_connection_at(0), client);
    }
}
/* localdecomp:end dme_on_peer_update */

/* localdecomp:start dme_on_transport_event */
/* dme_on_transport_event: Deliver data of size bytes, source, kind, first and second event
 * words and flags to the registered callback with its user context. */
void dme_on_transport_event(void *source, u8 kind, s32 first, s32 second, s32 flags, s32 size, void *data) {
    IncomingMessage message;

    if (dme_message_callback) {
        message.source = source;
        message.kind = kind;
        message.first = first;
        message.second = second;
        message.flags = flags;
        message.size = size;
        message.data = data;
        message.user = dme_message_user;
        dme_message_callback(&message);
    }
}
/* localdecomp:end dme_on_transport_event */

extern DmeRuntime *dme_runtime;
extern s32 dme_lock_enter(DmeLock *, u32 *);
extern s32 dme_lock_leave(DmeLock *, u32 *);

/* localdecomp:start dme_lock */
/* dme_lock: Acquire the recursive runtime lock. Return 43 if uninitialized or the lock status. */
s32 dme_lock(void) {
    if (!dme_runtime->lockReady) {
        return 43;
    }
    return dme_lock_enter(&dme_runtime->lock, 0);
}
/* localdecomp:end dme_lock */

/* localdecomp:start dme_unlock */
/* dme_unlock: Release one level of the runtime lock and return its status. */
s32 dme_unlock(void) {
    return dme_lock_leave(&dme_runtime->lock, 0);
}
/* localdecomp:end dme_unlock */
