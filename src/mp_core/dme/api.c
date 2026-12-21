#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeRuntime *dme_runtime;
extern s32 dme_lock_enabled;
extern u32 dme_init_count;

extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 dme_lock_init(DmeLock *lock);
extern s32 dme_lock_destroy(DmeLock *lock);
extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_start_runtime(DmeConfig *config, DmeInitResult *result);
extern s32 dme_stop_runtime(void);
extern void dme_clear_interfaces(void);
extern s32 dme_median_delay(u32 *out, s32 client);

/* localdecomp:start dme_default_config */
/* dme_default_config: Clear config and set version 1, port 3658 and an unset address. Return 23
 * for null or zero on success. */
s32 dme_default_config(DmeConfig *config) {
    if (!config) {
        return 23;
    }
    func_0011D534(config, 0, sizeof(*config));
    config->version = 1;
    config->port = 3658;
    config->alias = 0;
    config->address = -1;
    return 0;
}
/* localdecomp:end dme_default_config */

/* localdecomp:start dme_initialize */
/* dme_initialize: Check config version and fill result. Share an existing runtime or create the
 * lock and initialize transports. Return zero or a configuration, lock or startup error. */
s32 dme_initialize(DmeConfig *config, DmeInitResult *result) {
    s32 status;

    dme_runtime->port = 3658;
    dme_runtime->lockReady = 0;
    dme_runtime->field60 = 0;
    if (!result) {
        return 23;
    }
    result->status = 18;
    result->version = 1;
    if (!config) {
        result->status = 23;
        return 23;
    }
    if (config->version != 1) {
        result->status = 38;
        return 23;
    }

    /* Further users share the initialized runtime. */
    if (dme_init_count) {
        dme_init_count++;
        result->status = 0;
        return 0;
    }
    if (dme_runtime->lockReady || dme_lock_init(&dme_runtime->lock)) {
        result->status = 43;
        return 43;
    }
    dme_runtime->lockReady = 1;
    dme_lock_enabled = 1;
    if (dme_lock()) {
        return 43;
    }
    status = dme_start_runtime(config, result);
    if (dme_unlock()) {
        return 43;
    }
    if (status) {
        dme_lock_destroy(&dme_runtime->lock);
        dme_runtime->lockReady = 0;
        dme_lock_enabled = 0;
        return status;
    }
    dme_init_count = 1;
    dme_lock_enabled = 1;
    return 0;
}
/* localdecomp:end dme_initialize */

/* localdecomp:start dme_shutdown */
/* dme_shutdown: Drop one runtime reference. On the last call shut down transports, remove the
 * lock and clear interfaces. Return 17 if inactive, 43 on lock failure or the shutdown status. */
s32 dme_shutdown(void) {
    s32 status;

    if (!dme_init_count) {
        return 17;
    }
    if (dme_init_count > 1) {
        dme_init_count--;
        return 0;
    }
    if (dme_lock()) {
        return 43;
    }
    status = dme_stop_runtime();
    if (dme_unlock()) {
        return 43;
    }
    if (!status) {
        if (dme_lock_destroy(&dme_runtime->lock)) {
            return 43;
        }
        dme_runtime->lockReady = 0;
        dme_lock_enabled = 0;
        dme_init_count = 0;
    }
    dme_clear_interfaces();
    return status;
}
/* localdecomp:end dme_shutdown */

/* localdecomp:start dme_get_median_ping */
/* dme_get_median_ping: Write the median timing sample for client to out. Return the query
 * status or 43 on lock failure. */
s32 dme_get_median_ping(u32 *out, s32 client) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_median_delay(out, client);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_get_median_ping */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AAA8);

extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_apply_timeouts(DmeConnection *connection, s32 first, s32 second);

/* localdecomp:start dme_set_timeouts */
/* dme_set_timeouts: Apply sendTimeout and receiveTimeout to connection under the DME lock.
 * Return transport status or 43 on lock failure. */
s32 dme_set_timeouts(DmeConnection *connection, s32 sendTimeout, s32 receiveTimeout) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_apply_timeouts(connection, sendTimeout, receiveTimeout);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_set_timeouts */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AB28);

extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_add_app_handler(s32 *channel, ReceiveHandler receive);
extern s32 dme_send_address_record(s8 kind, u32 address, s32 port, s32 id, s32 size, void *payload);
extern s32 dme_route_message(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *payload);

/* localdecomp:start dme_register_app_handler */
/* dme_register_app_handler: Register receive in application class 2 and write its ID to
 * channel. Return registration status or 43 on lock failure. */
s32 dme_register_app_handler(s32 *channel, ReceiveHandler receive) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_add_app_handler(channel, receive);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_register_app_handler */

/* localdecomp:start dme_send_to_address */
/* dme_send_to_address: Send size bytes of payload with group and id to address. The inner
 * sender ignores kind and uses the runtime port. Return send status or 43 on lock failure. */
s32 dme_send_to_address(s8 kind, DmeAddress *address, s32 group, s32 id, s32 size, void *payload) {
    union { DmeAddress bytes; u32 addr; } ip;
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    ip.bytes = *address;
    status = dme_send_address_record(kind, ip.addr, group, id, size, payload);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_send_to_address */

/* localdecomp:start dme_send_message */
/* dme_send_message: Send size bytes of payload on connection to target using kind, group and
 * id. Return send status or 43 on lock failure. */
s32 dme_send_message(s8 kind, void *connection, s32 target, s32 group, s32 id, s32 size, void *payload) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_route_message(kind, connection, target, group, id, size, payload);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_send_message */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AD00);

extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_send_app_record(s8 kind, DmeConnection *connection, s32 target, s32 channel, s32 size, void *payload);

/* localdecomp:start dme_send_app */
/* dme_send_app: Send size bytes of application payload on channel to target via connection with
 * delivery kind. Return send status or 43 on lock failure. */
s32 dme_send_app(s8 kind, void *connection, s32 target, s32 channel, s32 size, void *payload) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_send_app_record(kind, connection, target, channel, size, payload);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_send_app */

LINKER_REMNANT("asm/mp_core/remnants", func_0014ADB0);

/* localdecomp:start dme_set_allocator */
extern s32 dme_install_allocator(DmeAllocate allocate, DmeFree release);
/* dme_set_allocator: Install allocate and release hooks before startup. Return zero or 22 if
 * rejected. */
s32 dme_set_allocator(DmeAllocate allocate, DmeFree release)
{
    return dme_install_allocator(allocate, release);
}
/* localdecomp:end dme_set_allocator */

typedef struct {
    s32 version;
    u8 pad04[0x1c - 4];
    s32 type;
    u8 pad20[0x48 - 0x20];
} ConnectOptions;

extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_begin_connect(void *info, void *result);
extern void *func_0011D534(void *dst, s32 fill, u32 size);

/* localdecomp:start dme_connect */
/* dme_connect: Start a world connection described by info and fill result. Return connection
 * status or 43 on lock failure. */
s32 dme_connect(void *info, void *result) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_begin_connect(info, result);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_connect */

/* localdecomp:start dme_default_join_options */
/* dme_default_join_options: Clear options and select type 2 and version 1 for session join.
 * Return zero or 23 for null. */
s32 dme_default_join_options(ConnectOptions *options) {
    if (!options) {
        return 23;
    }
    func_0011D534(options, 0, sizeof(*options));
    options->type = 2;
    options->version = 1;
    return 0;
}
/* localdecomp:end dme_default_join_options */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AE78);

extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_init_address_options(void *connection);
extern s32 dme_begin_address_lookup(void *connection, void *options);

/* localdecomp:start dme_default_address_options */
/* dme_default_address_options: Initialize version 1 address lookup options. Return
 * initialization status or 43 on lock failure. */
s32 dme_default_address_options(void *options) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_init_address_options(options);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_default_address_options */

/* localdecomp:start dme_resolve_address */
/* dme_resolve_address: Start address resolution for request and write status to result. Return
 * the operation status or 43 on lock failure. */
s32 dme_resolve_address(void *request, void *result) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_begin_address_lookup(request, result);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_resolve_address */

LINKER_REMNANT("asm/mp_core/remnants", func_0014AF38);

extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_read_local_index(s32 *out, DmeConnection *connection);
extern u32 dme_local_milliseconds(void);
extern u32 dme_room_milliseconds(void);
extern s32 dme_read_link_state(s32 *out, DmeConnection *connection);
extern void *func_0011D534(void *dst, s32 fill, u32 size);

/* localdecomp:start dme_my_index */
/* dme_my_index: Read the local client index on connection into out. Return query status or 43
 * on lock failure. */
s32 dme_my_index(s32 *out, DmeConnection *connection) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_read_local_index(out, connection);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_my_index */

/* localdecomp:start dme_get_local_time */
/* dme_get_local_time: Write the local timer reading to time. Return zero or 23 for null. */
s32 dme_get_local_time(s32 *time) {
    if (!time) {
        return 23;
    }
    *time = dme_local_milliseconds();
    return 0;
}
/* localdecomp:end dme_get_local_time */

/* localdecomp:start dme_get_time */
/* dme_get_time: Copy the synchronized room clock in milliseconds to time. Return zero or 23 for
 * null. */
s32 dme_get_time(s32 *time) {
    if (!time) {
        return 23;
    }
    *time = dme_room_milliseconds();
    return 0;
}
/* localdecomp:end dme_get_time */

/* localdecomp:start dme_connect_status */
/* dme_connect_status: Write the current link state of connection to out. Return query status or
 * 43 on lock failure. */
s32 dme_connect_status(s32 *out, DmeConnection *connection) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_read_link_state(out, connection);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_connect_status */

/* localdecomp:start dme_default_voice_config */
/* dme_default_voice_config: Initialize config for mono 16-bit voice input and output at 8 kHz.
 * Return zero or 23 for null. */
s32 dme_default_voice_config(VoiceConfig *config) {
    if (!config) {
        return 23;
    }
    func_0011D534(config, 0, sizeof(*config));
    config->mode = 1;
    config->field0c = 1;
    config->field10 = 0;
    config->inputChannels = 1;
    config->inputBits = 16;
    config->inputRate = 8000;
    config->outputChannels = 1;
    config->outputBits = 16;
    config->outputRate = 8000;
    config->version = 1;
    return 0;
}
/* localdecomp:end dme_default_voice_config */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B110);

extern StreamApi *dme_stream_api;
extern SessionApi *dme_session_api;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);
extern s32 dme_update_runtime(void);
extern s32 dme_copy_poll_status(void *connection);
extern s32 dme_close_connection(void *connection);

/* localdecomp:start dme_update */
/* dme_update: Poll transports, advance the room clock and service messages and session objects.
 * Return update status or 43 on lock failure. */
s32 dme_update(void) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_update_runtime();
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_update */

/* localdecomp:start dme_get_poll_status */
/* dme_get_poll_status: Copy the latest transport poll results to out. Return query status or 43
 * on lock failure. */
s32 dme_get_poll_status(void *out) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_copy_poll_status(out);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_get_poll_status */

/* localdecomp:start dme_leave */
/* dme_leave: Ask the session interface to leave connection. Return its status or 43 on lock
 * failure. */
s32 dme_leave(void *connection) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_session_api->leave(connection);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_leave */

/* localdecomp:start dme_disconnect */
/* dme_disconnect: Close connection under the runtime lock. Return disconnect status or 43 on
 * lock failure. */
s32 dme_disconnect(void *connection) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_close_connection(connection);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_disconnect */

/* localdecomp:start dme_configure_voice */
/* dme_configure_voice: Apply voice options to connection through the stream interface. Return
 * its status or 43 on lock failure. */
s32 dme_configure_voice(void *connection, void *options) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_stream_api->configure(connection, options);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_configure_voice */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B2E0);

extern StreamApi *dme_stream_api;
extern SessionApi *dme_session_api;
extern s32 dme_lock(void);
extern s32 dme_unlock(void);

/* localdecomp:start dme_get_stream */
/* dme_get_stream: Look up stream on connection in out. Return the stream status or 43 on lock
 * failure. */
s32 dme_get_stream(void *connection, s32 stream, void *out) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_stream_api->getStream(connection, stream, out);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_get_stream */

/* localdecomp:start dme_stop_stream */
/* dme_stop_stream: Stop stream on connection. Return the stream interface result or 43 on lock
 * failure. */
s32 dme_stop_stream(void *connection, s32 stream) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_stream_api->stopStream(connection, stream);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_stop_stream */

/* localdecomp:start dme_get_voice_status */
/* dme_get_voice_status: Query voice state on connection into out. Return stream status or 43 on
 * lock failure. */
s32 dme_get_voice_status(void *connection, void *out) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_stream_api->getStatus(connection, out);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_get_voice_status */

/* localdecomp:start dme_join */
/* dme_join: Join the peer session described by options and fill result. Return join status or
 * 43 on lock failure. */
s32 dme_join(void *options, void *result) {
    s32 status;

    if (dme_lock()) {
        return 43;
    }
    status = dme_session_api->join(options, result);
    if (dme_unlock()) {
        return 43;
    }
    return status;
}
/* localdecomp:end dme_join */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B4B8);

extern LanResponder dme_lan_responder;

/* localdecomp:start dme_set_lan_responder */
/* dme_set_lan_responder: Install callback to filter LAN queries and optionally append
 * application data. */
void dme_set_lan_responder(LanResponder callback) {
    dme_lan_responder = callback;
}
/* localdecomp:end dme_set_lan_responder */

LINKER_REMNANT("asm/mp_core/remnants", func_0014B4F8);
