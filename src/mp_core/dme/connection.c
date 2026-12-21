#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_start_runtime(DmeConfig *config, DmeInitResult *result);
extern s32 dme_stop_runtime(void);
extern s32 dme_median_delay(u32 *out, s32 client);
extern s32 dme_apply_timeouts(DmeConnection *connection, s32 first, s32 second);
extern s32 dme_send_address_record(s8 kind, u32 address, s32 port, s32 id, s32 size, void *payload);
extern s32 dme_route_message(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *payload);
extern s32 dme_send_app_record(s8 kind, DmeConnection *connection, s32 target, s32 channel, s32 size, void *payload);
extern s32 dme_install_allocator(DmeAllocate allocate, DmeFree release);
extern s32 dme_begin_connect(void *info, void *result);
extern s32 dme_init_address_options(void *connection);
extern s32 dme_begin_address_lookup(void *connection, void *options);
extern s32 dme_read_local_index(s32 *out, DmeConnection *connection);
extern s32 dme_read_link_state(s32 *out, DmeConnection *connection);
extern s32 dme_update_runtime(void);
extern s32 dme_copy_poll_status(void *connection);
extern s32 dme_close_connection(void *connection);
extern s32 dme_check_lan_responder(s32 *enabled);
extern u32 dme_local_address(void);
extern s32 dme_count_clients(s32 *count, DmeConnection *connection);
/* --- end of declarations from other files --- */

extern DmeRuntime *dme_runtime;
extern Endpoint dme_local_endpoints[2];
extern SocketApi *dme_socket_api;
extern const char dme_address_error_format[];
extern s32 func_0011E718(const char *, ...);

/* localdecomp:start func_0014BCF8 */
/* dme_preinit_stub: Empty startup hook called before installing allocator callbacks. */
void func_0014BCF8(void) {
}
/* localdecomp:end func_0014BCF8 */

/* localdecomp:start dme_application_id */
/* dme_application_id: Return the configured application identifier for transport handshakes. */
s32 dme_application_id(void) {
    return dme_runtime->application;
}
/* localdecomp:end dme_application_id */

/* localdecomp:start dme_local_address */
/* dme_local_address: Return the cached local IP address. Query the socket interface on a cache
 * miss. */
u32 dme_local_address(void) {
    u32 address = dme_local_endpoints[1].address;

    if (!address) {
        s32 result = dme_socket_api->getAddress(&address);

        if (result) {
            func_0011E718(dme_address_error_format, result);
        }
        dme_local_endpoints[1].address = address;
    }
    return address;
}
/* localdecomp:end dme_local_address */

/* localdecomp:start dme_default_address */
/* dme_default_address: Return the first endpoint address, seeding it with the local address
 * when empty. */
u32 dme_default_address(void) {
    if (!dme_local_endpoints[0].address) {
        dme_local_endpoints[0].address = dme_local_address();
    }
    return dme_local_endpoints[0].address;
}
/* localdecomp:end dme_default_address */

extern DmeRuntime *dme_runtime;
extern DmeTiming *dme_client_timing(s32 client);
extern Endpoint dme_local_endpoints[2];
extern SessionApi *dme_session_api;
extern s32 dme_send_buffer_size;
extern s32 dme_receive_buffer_size;
extern s32 func_0011E718(const char *format, ...);
extern DmeClient *dme_client_at(DmeConnection *connection, s32 client);
extern s32 dme_client_byte(s32 client);
extern s32 dme_send_control(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern ServerApi *dme_server_api;
extern PeerApi *dme_peer_api;
extern void *dme_peer_handle;
extern s32 dme_map_transport_error(s32 result, s32 fallback);
extern StatusCallback dme_status_callback;
extern void *dme_status_user;
extern const char dme_allocation_error_message[];
extern const char dme_octet_separator[];
extern const char dme_ipv4_format[];
extern s32 dme_heap_calloc(void *out, unsigned long size);
extern s32 dme_heap_free(void *slot);
extern char *func_00120D28(char *dst, const char *src, u32 size);
extern u32 func_00120884(const char *text);
extern char *func_00120EE8(char *text, const char *separator);
extern s32 func_00118F88(const char *value);
extern s32 func_00120048(char *dst, const char *format, ...);
extern s32 dme_heap_set_hooks(DmeAllocate allocate, DmeFree release);
extern StreamApi *dme_stream_api;
extern s32 dme_ensure_client(DmeConnection *connection, s32 index, DmeClient **out);
extern void dme_send_client_status(DmeConnection *connection, s32 target);
extern void dme_print_ipv4(char *dst, u32 address);
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 dme_get_key(s32 index, u8 *key);
extern s32 dme_timer_reset(DmeTime *timer);
extern DmeConnection *dme_connections[4];
extern s32 dme_get_milliseconds(u32 *time);
extern s32 dme_peer_started;
extern DmeMessage dme_address_message;
extern DmeMessage dme_peer_message;
extern DmeMessage dme_server_message;
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern s32 dme_start_peer_transport(void);
extern s32 dme_peer_flags(s8 kind, u8 *flags);
extern u32 dme_get_target_address(DmeConnection *connection);
extern s32 dme_server_send_raw(s8 kind, DmeConnection *connection, s32 target, s32 size, void *data);
extern s32 dme_random_word(void);
extern s32 dme_dispatch_results[4];
extern s32 dme_dispatch(void *, s32, s32, u8 *, u32, NextClient);
extern void *dme_alloc_zeroed(u32 size);
extern void dme_free_slot(void *slot);
extern ServerAddress dme_resolver_address;
extern AddressResult dme_resolved_endpoints;
extern AddressCallback dme_address_callback;
extern u32 dme_pack_ipv4(const char *text);
extern s32 dme_on_address_resolved(u32 address, s32 port, s32 status);
extern PingSlot dme_pending_pings[127];
extern u32 dme_room_milliseconds(void);
extern s32 dme_clock_delay_limit(u32 *out, s32 client);
extern void dme_set_room_time(u32 time);
extern s32 dme_send_message(s8 kind, void *connection, s32 target, s32 group, s32 id, s32 size, void *payload);
extern u32 dme_local_milliseconds(void);
extern DmePoll dme_poll_report;
extern void (*dme_close_callback)(DisconnectEvent *);
extern void *dme_close_user;
extern u8 dme_close_pending;
extern DmeTime dme_close_timer;
extern u32 dme_previous_tick;
extern s32 dme_timer_start(DmeTime *timer);
extern s32 dme_timer_elapsed(DmeTime *timer, u32 *elapsed);
extern s32 dme_poll_transports(s32 mode);
extern void dme_ping_client(s32 client);
extern s32 dme_expire_pings(void);
extern s32 dme_poll_probes(s32 notify);
extern s32 dme_expire_assemblies(void);
extern s32 dme_finish_delayed_close(void);
extern void dme_destroy_connection(DmeConnection *connection);
extern s32 dme_stop_probes(void);
extern void dme_clear_all_clients(void);
extern void dme_destroy_client_table(void);
extern s32 dme_dispatch_destroy(void);
extern DmeConnection *dme_connection_at(u32 slot);
extern s32 dme_free_timing(void);
extern DmeTiming *dme_timing_records[256];
extern void *dme_alloc_connection(void);
extern void dme_free_client(DmeConnection *connection, s32 client);
extern ClientApi *dme_client_api;
extern KeyStore *dme_key_store;
extern void (*dme_ready_callback)(ConnectEvent *);
extern void *dme_ready_user;
extern MessageCallback dme_message_callback;
extern void *dme_message_user;
extern s32 dme_peer_broadcast_enabled;
extern s32 dme_has_identity;
extern u8 dme_identity_buffer[128];
extern Probe dme_discovery_probes[256];
extern s32 dme_discovery_active;
extern const char dme_server_init_error_format[];
extern s32 dme_peer_disconnected(DmeConnection *connection, s32 client);
extern s32 dme_format_version(char *version);
extern void dme_seed_random(u32 seed);
extern void dme_set_lan_responder(LanResponder callback);
extern s32 dme_dispatch_init(u32 capacity, u32 channels, u32 kinds, ObserveMessage observe);
extern void dme_register_control_handlers(void);
extern void *dme_init_client_info(void);
extern s32 dme_clear_assemblies(void);
extern s32 dme_default_voice_config(VoiceConfig *config);
extern void dme_on_peer_close(s32 status);
extern void dme_on_peer_status(s32 status);
extern void dme_on_peer_event(s32 client, s32 connected);
extern void dme_on_peer_message(s32 client, void *data, s32 size);
extern void dme_inject_packet(u32 address, s32 port, void *data, s32 size);
extern void dme_on_peer_update(s32 client, s32 connected);
extern void dme_on_transport_event(void *source, u8 kind, s32 first, s32 second, s32 flags, s32 size, void *data);
extern s32 dme_session_slot(void);
extern void dme_on_peer_ready(s32 client, s32 event, s32 error);
extern s32 dme_set_target_address(DmeConnection *connection, const char *address);
extern void dme_peer_connected(DmeConnection *connection, s32 client, u32 address, s32 port);
extern void dme_receive(s32 index, DmeConnection *connection, s32 client, void *data, s32 size);
extern s32 dme_set_status_callback(StatusCallback first, void *second);
extern u32 dme_default_address(void);
extern s32 dme_server_slot(s32 value);
extern s32 dme_save_resolver(ServerAddress *address);
extern s32 dme_set_transport_value(DmeConnection *connection, s32 value);
extern s32 dme_install_connection(s32 slot, DmeConnection *connection);
extern s32 dme_ensure_connection(u32 slot, DmeConnection **out);
extern void dme_free_unlinked_connection(void *connection);
extern void dme_on_client_event(DmeConnection *connection, s32 client, u32 address, s32 connected);
extern void dme_on_server_message(DmeConnection *connection, s32 client, void *data, s32 size);
extern s32 dme_decode_reason(DmeReason *reason, s32 code);
extern void dme_on_server_ready(DmeConnection *connection, s32 connected, s32 client, s32 count, s32 code);
extern void dme_on_disconnect(DmeConnection *connection);
extern s32 dme_open_server(ConnectInfo *info, ConnectTarget *target, ConnectResult *result);
extern s32 dme_open_peer(ConnectInfo *info, const ConnectTarget *target, ConnectResult *result);


/* localdecomp:start dme_send_client_status */
/* dme_send_client_status: Send local state and join order on connection as record 22 to target.
 * A target of -1 selects all connected peers except the sender. */
void dme_send_client_status(DmeConnection *connection, s32 target) {
    ClientStatus message;
    s32 result = 0;
    s32 index = connection->index;
    DmeClient *client;

    if (index == 256) {
        return;
    }
    client = connection->local;
    if (!client) {
        return;
    }
    message.client = dme_client_byte(index);
    message.state = client->state;
    message.field02 = client->field0c;
    message.field03 = client->field10;
    message.joinOrder = client->joinOrder;
    message.field0c = connection->field440;
    if (dme_session_api) {
        result = dme_session_api->getStatus(&message.status);
    } else {
        message.status = 0;
    }
    if (result) {
        return;
    }
    if (target == -1) {
        for (target = 0; (u32)target < 256; target++) {
            client = dme_client_at(connection, target);
            if (client && client->connected && target != index) {
                dme_send_control(connection, target, 22, sizeof(message), &message);
            }
        }
    } else {
        dme_send_control(connection, target, 22, sizeof(message), &message);
    }
}
/* localdecomp:end dme_send_client_status */

/* localdecomp:start dme_server_slot */
/* dme_server_slot: Return handle plus one for server handles 0 through 4, reserving slot zero
 * for peers. Pass other values through. */
s32 dme_server_slot(s32 handle) {
    if ((u32)handle < 5) {
        handle++;
    }
    return handle;
}
/* localdecomp:end dme_server_slot */

/* localdecomp:start dme_set_buffer_sizes */
/* dme_set_buffer_sizes: Save sendSize and receiveSize for new transports. Return zero. */
s32 dme_set_buffer_sizes(s32 sendSize, s32 receiveSize) {
    dme_send_buffer_size = sendSize;
    dme_receive_buffer_size = receiveSize;
    return 0;
}
/* localdecomp:end dme_set_buffer_sizes */

/* localdecomp:start dme_median_delay */
/* dme_median_delay: Sort all 100 delay samples for client, including unused slots. Store
 * element 50 in out and return zero or an argument or allocation error. */
s32 dme_median_delay(u32 *out, s32 client) {
    DmeTiming *timing;
    u32 values[100];
    s32 i, j;

    if (!out) {
        return 23;
    }
    timing = dme_client_timing(client);
    if (!timing) {
        return 22;
    }
    for (i = 0; i < 100; i++) {
        values[i] = timing->samples[i];
    }
    for (i = 99; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (values[j] > values[j + 1]) {
                u32 temp = values[j];

                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }
    *out = values[50];
    return 0;
}
/* localdecomp:end dme_median_delay */

/* localdecomp:start dme_clock_delay_limit */
/* dme_clock_delay_limit: Sort the recorded delays for client. Write the sample at index count /
 * 20 to out, using index 1 if the quotient is zero. Return zero or an error. */
s32 dme_clock_delay_limit(u32 *out, s32 client) {
    DmeTiming *timing;
    u32 values[100];
    s32 i, j;
    s32 rank;

    if (!out) {
        return 23;
    }
    timing = dme_client_timing(client);
    if (!timing) {
        return 22;
    }
    for (i = 0; i < 100; i++) {
        values[i] = timing->samples[i];
    }
    for (i = timing->count - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (values[j] > values[j + 1]) {
                u32 temp = values[j];

                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }
    rank = timing->count / 20;
    if (rank <= 0) {
        rank = 1;
    }
    *out = values[rank];
    return 0;
}
/* localdecomp:end dme_clock_delay_limit */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C0C8);

/* localdecomp:start dme_apply_timeouts */
/* dme_apply_timeouts: Apply sendTimeout and receiveTimeout to the server connection. Peer mode
 * uses only sendTimeout. Return the mapped transport status. */
s32 dme_apply_timeouts(DmeConnection *connection, s32 sendTimeout, s32 receiveTimeout) {
    s32 result;

    if (!connection || !connection->transport) {
        if (dme_peer_api->configure(dme_peer_handle, sendTimeout)) {
            return 37;
        }
    } else {
        result = dme_map_transport_error(dme_server_api->setFirst(connection->handle, sendTimeout), 24);
        if (result) {
            return result;
        }
        result = dme_map_transport_error(dme_server_api->setSecond(connection->handle, receiveTimeout), 24);
        if (result) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end dme_apply_timeouts */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C190);

/* localdecomp:start dme_read_local_index */
/* dme_read_local_index: Store the client index from connection in out. Return 23 on invalid
 * input, leaving 256 for a missing connection, or zero. */
s32 dme_read_local_index(s32 *out, DmeConnection *connection) {
    if (!out) {
        return 23;
    }
    *out = 256;
    if (!connection) {
        return 23;
    }
    *out = connection->index;
    return 0;
}
/* localdecomp:end dme_read_local_index */

/* localdecomp:start dme_set_status_callback */
/* dme_set_status_callback: Save callback and user data for peer status events. Return zero. */
s32 dme_set_status_callback(StatusCallback callback, void *user) {
    dme_status_callback = callback;
    dme_status_user = user;
    return 0;
}
/* localdecomp:end dme_set_status_callback */

/* localdecomp:start dme_set_room_time */
/* dme_set_room_time: Replace the room clock with time after initialization or a host timing
 * sample. */
void dme_set_room_time(u32 time) {
    dme_runtime->time = time;
}
/* localdecomp:end dme_set_room_time */

/* localdecomp:start dme_alloc_zeroed */
/* dme_alloc_zeroed: Request size cleared bytes. Log allocation failure and return the block
 * pointer. */
void *dme_alloc_zeroed(u32 size) {
    void *block = 0;

    if (dme_heap_calloc(&block, size)) {
        func_0011E718(dme_allocation_error_message);
    }
    return block;
}
/* localdecomp:end dme_alloc_zeroed */

/* localdecomp:start dme_free_slot */
/* dme_free_slot: Release the block referenced by slotAddress if the slot is populated. */
void dme_free_slot(void *slotAddress) {
    void **slot = slotAddress;

    if (*slot) {
        dme_heap_free(slot);
    }
}
/* localdecomp:end dme_free_slot */

/* localdecomp:start dme_install_allocator */
/* dme_install_allocator: Register allocate and release with the shared heap. Return zero or 22
 * on failure. */
s32 dme_install_allocator(DmeAllocate allocate, DmeFree release) {
    if (dme_heap_set_hooks(allocate, release)) {
        return 22;
    }
    return 0;
}
/* localdecomp:end dme_install_allocator */

/* localdecomp:start dme_parse_ipv4 */
/* dme_parse_ipv4: Split text at three dots and convert the four parts into address bytes.
 * Return zero, 23 for empty text or 10 for missing inputs or separators. */
s32 dme_parse_ipv4(u8 *address, const char *text) {
    char buffer[16];
    char *part = buffer;
    char *dot;
    s32 i;

    if (text && address) {
        func_00120D28(buffer, text, sizeof(buffer));
        if (!func_00120884(buffer)) {
            return 23;
        }
        for (i = 0; i < 3; i++) {
            dot = func_00120EE8(part, dme_octet_separator);
            if (!dot) {
                return 10;
            }
            *dot = 0;
            address[i] = func_00118F88(part);
            part = dot + 1;
        }
        address[3] = func_00118F88(part);
        return 0;
    }
    return 10;
}
/* localdecomp:end dme_parse_ipv4 */

/* localdecomp:start dme_format_ipv4 */
/* dme_format_ipv4: Format four address bytes into dst. Return zero or 10 for a missing
 * argument. */
s32 dme_format_ipv4(char *dst, const u8 *address) {
    if (dst && address) {
        func_00120048(dst, dme_ipv4_format, address[0], address[1], address[2], address[3]);
        return 0;
    }
    return 10;
}
/* localdecomp:end dme_format_ipv4 */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C388);

/* localdecomp:start dme_peer_connected */
/* dme_peer_connected: Record address and port for client on connection. Open voice if active,
 * then notify the game or exchange hello and status records. */
void dme_peer_connected(DmeConnection *connection, s32 client, u32 address, s32 port) {
    PeerHello hello;
    char text[16];
    DmeClientEvent event;
    DmeClient *peer = 0;
    s32 host = 256;
    DmeTiming *timing;
    s32 result;

    if ((u32)client >= 256 || !connection) {
        return;
    }
    result = dme_ensure_client(connection, client, &peer);
    if (result || !peer) {
        return;
    }
    if (peer->connected) {
        if (connection->state != 4) {
            dme_send_client_status(connection, client);
        }
        return;
    }
    if (connection->pending) {
        connection->pending--;
    }
    peer->address = address;
    peer->port = port;
    peer->connected = 1;

    peer = connection->local;
    if (!peer) {
        return;
    }
    if (peer->connected) {
        if (dme_stream_api && dme_stream_api->isActive(connection)) {
            result = dme_stream_api->openClient(connection, client);
            if (result) {
                return;
            }
        }
        if (connection->state == 4) {
            peer = dme_client_at(connection, client);
            if (result || !peer) {
                return;
            }
            peer->state = 2;
            peer->field0c = 0;
            peer->field10 = 0;
            peer->joinOrder = 0;
            dme_print_ipv4(text, peer->address);
            func_0011D534(&event, 0, sizeof(event));
            event.connection = connection;
            event.address = text;
            event.state = peer->state;
            event.client = client;
            event.field10 = 0;
            event.user = connection->connectUser;
            connection->onConnect(&event);
            peer->notified = 1;
        }
    }

    if (connection->active == 1 && connection->state != 4) {
        hello.index = dme_client_byte(connection->index);
        peer = dme_client_at(connection, hello.index);
        if (!peer) {
            return;
        }
        /* The four address bytes start at offset two in the hello. */
        __builtin_memcpy(&hello.address, &peer->address, sizeof(hello.address));
        hello.transport = connection->transport;
        dme_get_key(0, hello.key);
        dme_send_control(connection, client, 16, sizeof(hello), &hello);
        dme_send_client_status(connection, client);
        if (dme_session_api) {
            dme_session_api->getHost(&host, connection);
        }
        if (!connection->transport && connection->index == host) {
            timing = dme_client_timing(client);
            if (timing) {
                dme_timer_reset(&timing->timer);
            }
        }
    }
}
/* localdecomp:end dme_peer_connected */

/* localdecomp:start dme_reset_client */
/* dme_reset_client: Clear the record of client on connection. Return that record or null if
 * absent. */
DmeClient *dme_reset_client(DmeConnection *connection, s32 client) {
    DmeClient *peer = dme_client_at(connection, client);

    if (peer) {
        peer = func_0011D534(peer, 0, sizeof(*peer));
    }
    return peer;
}
/* localdecomp:end dme_reset_client */

/* localdecomp:start dme_local_milliseconds */
/* dme_local_milliseconds: Read and return the local millisecond clock used for transport
 * deadlines. */
u32 dme_local_milliseconds(void) {
    u32 time;

    dme_get_milliseconds(&time);
    return time;
}
/* localdecomp:end dme_local_milliseconds */

/* localdecomp:start dme_room_milliseconds */
/* dme_room_milliseconds: Return the current room clock advanced by updates and adjusted from
 * host pings. */
u32 dme_room_milliseconds(void) {
    return dme_runtime->time;
}
/* localdecomp:end dme_room_milliseconds */

/* localdecomp:start dme_read_link_state */
/* dme_read_link_state: Find connection in the four slots and set out to its link state. Return
 * zero or 23 on invalid input. */
s32 dme_read_link_state(s32 *out, DmeConnection *connection) {
    u32 i;

    if (!out) {
        return 23;
    }
    if (connection) {
        for (i = 0; i < 4; i++) {
            if (connection == dme_connections[i]) {
                *out = connection->active;
                return 0;
            }
        }
    }
    *out = 0;
    return 23;
}
/* localdecomp:end dme_read_link_state */

/* localdecomp:start dme_count_clients */
/* dme_count_clients: Count connected client slots on connection into out. Return zero or 23 on
 * invalid input. */
s32 dme_count_clients(s32 *out, DmeConnection *connection) {
    u32 i = 0;

    if (!out) {
        return 23;
    }
    *out = 0;
    if (!connection) {
        return 23;
    }
    for (; i < 256; i++) {
        if (connection->clients[i] && connection->clients[i]->connected) {
            (*out)++;
        }
    }
    return 0;
}
/* localdecomp:end dme_count_clients */

LINKER_REMNANT("asm/mp_core/remnants", func_0014C780);

/* localdecomp:start dme_include_recipient */
/* dme_include_recipient: Set the bit for client in targets and extend the first and last
 * recipient indices if needed. */
void dme_include_recipient(DmeRecipients *targets, s32 client) {
    if ((u32)client < 256) {
        if (client < targets->first) {
            targets->first = client;
        }
        if (client > targets->last) {
            targets->last = client;
        }
        targets->bits[client >> 3] |= 1 << (client & 7);
    }
}
/* localdecomp:end dme_include_recipient */

/* localdecomp:start dme_server_send_raw */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 25 diffs: retail copies target and data to other registers and tests
 * target against -1 held in a register (addiu -1; xor; movz); this C gives nor + movn into a
 * 0xFFFE register, a shorter sequence. Ternaries, a switch, u16/u32 forms and local copies
 * give the same.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (25 diffs) */
typedef struct {
    u8 pad00[0x30];
    s32 (*send)(void *, s32, s32, void *, u16);
} ServerSendApi;
extern const char dme_server_send_error_format[];
/* dme_server_send_raw: Send size bytes of data with delivery kind through connection. Map
 * target -1 to 0xFFFE for broadcast. Return zero or 13 on failure. */
s32 dme_server_send_raw(s8 kind, DmeConnection *connection, s32 target, s32 size, void *data) {
    s32 result;

    if (target == -1) {
        target = 0xFFFE;
    }
    result = ((ServerSendApi *)dme_server_api)->send(connection->handle, target, kind, data, (u16)size);
    if (result) {
        func_0011E718(dme_server_send_error_format, result);
        return 13;
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_server_send_raw\n"
    ".ent dme_server_send_raw\n"
    "dme_server_send_raw:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x10\n"
    "	lui $2, %hi(dme_server_api_short)\n"
    "	sd $31, 0x0($sp)\n"
    "	daddu $9, $6, $0\n"
    "	lw $10, %lo(dme_server_api_short)($2)\n"
    "	ori $2, $0, 0xFFFE\n"
    "	addiu $3, $0, -0x1\n"
    "	sll $6, $4, 24\n"
    "	xor $3, $9, $3\n"
    "	lw $4, 0x44C($5)\n"
    "	movz $9, $2, $3\n"
    "	daddu $3, $8, $0\n"
    "	lw $2, 0x30($10)\n"
    "	daddu $5, $9, $0\n"
    "	andi $8, $7, 0xFFFF\n"
    "	daddu $7, $3, $0\n"
    "	jalr $2\n"
    "	sra $6, $6, 24\n"
    "	daddu $5, $2, $0\n"
    "	beqz $5, .L0014C840\n"
    "	ld $31, 0x0($sp)\n"
    "	lui $4, %hi(dme_server_send_error_format)\n"
    "	jal func_0011E718\n"
    "	addiu $4, $4, %lo(dme_server_send_error_format)\n"
    "	addiu $2, $0, 0xD\n"
    "	ld $31, 0x0($sp)\n"
    ".L0014C840:\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x10\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_server_send_raw\n"
);
#endif
/* localdecomp:end dme_server_send_raw */

/* localdecomp:start dme_send_address_record */
/* dme_send_address_record: Send size bytes of data as one datagram with group and id to address
 * at the configured port. The kind is unused. Return zero or a validation or transport error. */
s32 dme_send_address_record(s8 unusedKind, u32 address, s32 group, s32 id, s32 size, void *data) {
    s32 result;

    if (!dme_peer_started) {
        result = dme_start_peer_transport();
        if (result) {
            return result;
        }
    }
    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (size >= 511) {
        return 31;
    }
    if (!data) {
        return 23;
    }
    if (!address) {
        return 23;
    }
    dme_address_message.group = group;
    dme_address_message.id = id;
    func_0011D380(dme_address_message.payload, data, size);
    result = dme_peer_api->sendAddress(dme_peer_handle, address, dme_runtime->port,
                                     &dme_address_message, size + 2);
    if (result) {
        return 37;
    }
    return 0;
}
/* localdecomp:end dme_send_address_record */

/* localdecomp:start dme_send_peer */
/* dme_send_peer: Wrap size bytes of data with group and id for target on connection. Map kind
 * to peer flags and suppress self sends. Return send status. */
s32 dme_send_peer(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data) {
    u8 flags = 0;
    s32 status;
    s32 result;

    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (size >= 511) {
        return 31;
    }
    if (!data) {
        return 23;
    }

    status = dme_peer_flags(kind, &flags);
    if (status) {
        return status;
    }
    dme_peer_message.group = group;
    dme_peer_message.id = id;
    func_0011D380(dme_peer_message.payload, data, size);
    /* This target uses the stored address instead of a peer slot. */
    if (target == 0xffff) {
        u32 address = dme_get_target_address(connection);

        result = dme_peer_api->sendAddress(dme_peer_handle, address, (u16)dme_runtime->port,
                                         &dme_peer_message, (u16)(size + 2));
        if (result) {
            return 37;
        }
    } else if (target != connection->index) {
        result = dme_peer_api->send(dme_peer_handle, target, flags, &dme_peer_message, size + 2);
        if (result) {
            return 37;
        }
    }
    return status;
}
/* localdecomp:end dme_send_peer */

/* localdecomp:start dme_send_server */
/* dme_send_server: Relay size bytes of data with group and id through the server on connection
 * using kind. Target one client or the rest of the room. Return zero for a self send or the
 * send status. */
s32 dme_send_server(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data) {
    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (size >= 511) {
        return 31;
    }
    if (!data) {
        return 23;
    }
    if (target == connection->index) {
        return 0;
    }

    dme_server_message.group = group;
    dme_server_message.id = id;
    func_0011D380(dme_server_message.payload, data, size);
    return dme_server_send_raw(kind, connection, target, size + 2, &dme_server_message);
}
/* localdecomp:end dme_send_server */

/* localdecomp:start dme_route_message */
/* dme_route_message: Route size bytes of data by connection transport and target using kind,
 * group and id. Each fragment has a 20-byte header and up to 490 payload bytes. Return the
 * first error or zero. */
s32 dme_route_message(s8 kind, DmeConnection *connection, s32 target, s32 group, s32 id, s32 size, void *data) {
    Fragment fragment;
    u8 buffer[512];
    s32 offset = 0;
    s32 length = 0;
    s32 sendGroup, sendId;
    s8 sendKind;
    s32 count;
    s32 i;
    s32 result;

    if ((u32)group >= 6) {
        return 23;
    }
    if ((u32)id >= 256) {
        return 23;
    }
    if (size <= 0) {
        return 23;
    }
    if (!data) {
        return 23;
    }
    if (!connection) {
        return 23;
    }
    if (connection->state == 4) {
        return 15;
    }

    /* A 512-byte record has two header bytes. Fragments carry up to 490 data bytes. */
    if (size >= 511) {
        if (target == 0xffff) {
            return 31;
        }
        count = (size + 489u) / 490u;
        sendKind = kind | 0x50;
        sendGroup = 0;
        /* Class zero, ID 2 carries the original class, ID and fragment position. */
        sendId = 2;
        fragment.tag = dme_random_word();
    } else {
        length = size;
        offset = size;
        sendKind = kind;
        sendGroup = group;
        sendId = id;
        count = 1;
        func_0011D380(buffer, data, size);
    }

    for (i = 0; i < count; i++) {
        if (length != size) {
            s32 bytes = size - offset;

            if (bytes > 490) {
                bytes = 490;
            }
            fragment.group = group;
            fragment.id = id;
            fragment.total = size;
            fragment.count = count;
            fragment.index = i;
            fragment.length = bytes;
            fragment.offset = offset;
            length = sizeof(Fragment) + bytes;
            __builtin_memcpy(buffer, &fragment, sizeof(fragment));
            func_0011D380(buffer + sizeof(Fragment), (u8 *)data + offset, bytes);
            offset += bytes;
        }
        if (!connection || !connection->transport) {
            result = dme_send_peer(sendKind, connection, target, sendGroup, sendId, length, buffer);
            if (result) {
                return result;
            }
        } else {
            result = dme_send_server(sendKind, connection, target, sendGroup, sendId, length, buffer);
            if (result) {
                return result;
            }
        }
    }
    return 0;
}
/* localdecomp:end dme_route_message */

/* localdecomp:start dme_send_app_record */
/* dme_send_app_record: Send size bytes of data as application class 2 with id and kind to
 * target on connection. Return routing status. */
s32 dme_send_app_record(s8 kind, DmeConnection *connection, s32 target, s32 id, s32 size, void *data) {
    return dme_route_message(kind, connection, target, 2, id, size, data);
}
/* localdecomp:end dme_send_app_record */

/* localdecomp:start dme_send_control */
/* dme_send_control: Send size bytes of data as class zero with id and delivery flags 0x50 to
 * target on connection. Return routing status. */
s32 dme_send_control(DmeConnection *connection, s32 target, s32 id, s32 size, void *data) {
    return dme_route_message(0x50, connection, target, 0, id, size, data);
}
/* localdecomp:end dme_send_control */

/* localdecomp:start dme_receive */
/* dme_receive: Dispatch size bytes of data from client at index on connection. Save the
 * dispatcher result by transport for the next poll report. */
void dme_receive(s32 index, DmeConnection *connection, s32 client, void *data, s32 size) {
    s32 result = dme_dispatch(connection, index, client, data, size, 0);

    if (!connection) {
        dme_dispatch_results[0] = result;
    } else {
        dme_dispatch_results[connection->transport] = result;
    }
}
/* localdecomp:end dme_receive */

/* localdecomp:start dme_peer_disconnected */
/* dme_peer_disconnected: Retire client on connection, close voice and notify the game. Adjust
 * the pending count for incomplete joins. Return zero or 23 for invalid state. */
s32 dme_peer_disconnected(DmeConnection *connection, s32 client) {
    char address[16];
    DmeClientEvent event;
    DmeClient *peer;

    if ((u32)client >= 256) {
        return 23;
    }
    if (!connection) {
        return 23;
    }
    peer = dme_client_at(connection, client);
    if (!peer) {
        if (connection->pending) {
            connection->pending--;
        }
        peer = connection->local;
        if (!peer) {
            return 23;
        }
        if (peer->state == DME_CLIENT_STATE_3) {
            dme_session_api->update(connection, 0, 0, 0);
        }
        return 0;
    }
    if (peer->connected) {
        if (dme_session_api) {
            dme_session_api->removeClient(connection, client);
        }
        peer = connection->local;
        if (!peer) {
            return 23;
        }
        if (peer->connected) {
            if (dme_stream_api && dme_stream_api->isActive(connection)) {
                dme_stream_api->closeClient(connection, client);
            }
            if (connection->onDisconnect) {
                peer = dme_client_at(connection, client);
                if (!connection) {
                    return 23;
                }
                dme_print_ipv4(address, peer->address);
                func_0011D534(&event, 0, sizeof(event));
                event.connection = connection;
                event.client = client;
                event.address = address;
                event.state = peer->state;
                event.user = connection->disconnectUser;
                connection->onDisconnect(&event);
            }
        }
        dme_reset_client(connection, client);
        if (peer->state == DME_CLIENT_STATE_3) {
            dme_session_api->update(connection, 0, 0, 0);
            return 0;
        } else {
            return 0;
        }
    }
    if (connection->pending) {
        connection->pending--;
    }
    if (peer->state == DME_CLIENT_STATE_3) {
        dme_session_api->update(connection, 0, 0, 0);
    }
    return 0;
}
/* localdecomp:end dme_peer_disconnected */

/* localdecomp:start dme_on_client_event */
/* dme_on_client_event: Use connected to add or remove client on connection when address is
 * known. Prefer the source port over the configured port. */
void dme_on_client_event(DmeConnection *connection, s32 client, u32 address, s32 connected) {
    if (!address) {
        return;
    }
    if (connected) {
        connection->pending++;
        dme_peer_connected(connection, client, address,
                      dme_runtime->peerPort ? dme_runtime->peerPort : dme_runtime->port);
    } else {
        dme_peer_disconnected(connection, client);
    }
}
/* localdecomp:end dme_on_client_event */

/* localdecomp:start dme_start_runtime */
/* dme_start_runtime: Initialize handlers, transports, client records and address caches from
 * config. Fill result with version and startup state and return status. */
s32 dme_start_runtime(DmeConfig *config, DmeInitResult *result) {
    DmeTime timer;
    s32 status;
    s32 i;

    if (!result) {
        return 23;
    }
    if (config->address == -1) {
        return 23;
    }
    dme_timer_start(&timer);
    dme_seed_random(timer.seconds);
    status = INIT_FAILED;
    result->status = status;
    result->version = 1;
    dme_format_version(result->library);
    if (!config) {
        result->status = INIT_INVALID;
        return 23;
    }
    if (config->version != 1) {
        result->status = INIT_VERSION;
        return 23;
    }
    func_0011D534(dme_connections, 0, sizeof(dme_connections));
    func_0011D534(dme_timing_records, 0, sizeof(dme_timing_records));
    dme_runtime->application = config->address;
    dme_runtime->profile = config->profile;
    dme_set_lan_responder(config->responder);
    dme_set_room_time(0);
    /* Six message classes each have 256 handler slots. */
    if (dme_dispatch_init(1536, 256, 6, 0)) {
        return 30;
    }
    for (i = 126; i >= 0; i--) {
        dme_pending_pings[i].callback = 0;
    }
    if (dme_session_api) {
        dme_session_api->fieldd0 = 0;
        dme_session_api->fieldd4 = 1;
        dme_session_api->fieldcc = 0;
        dme_session_api->fieldd8 = 0;
        dme_session_api->fielddc = 0;
        func_0011D534(dme_session_api->objects, 0, sizeof(dme_session_api->objects));
        dme_session_api->objectState.field110 = 0;
        func_0011D534(dme_session_api->first, 0, sizeof(dme_session_api->first));
        func_0011D534(dme_session_api->second, 0, sizeof(dme_session_api->second));
        func_0011D534(dme_session_api->third, 0, sizeof(dme_session_api->third));
    }
    dme_register_control_handlers();
    dme_init_client_info();
    status = dme_clear_assemblies();
    if (status) {
        return status;
    }
    func_0011D534(dme_identity_buffer, 0, sizeof(dme_identity_buffer));
    func_0011D534(dme_key_store->key, 0, sizeof(dme_key_store->key));
    dme_has_identity = 0;
    if (config->name && *(u32 *)config->name) {
        if (dme_client_api && config->alias && *(u32 *)config->alias) {
            func_0011D380(dme_identity_buffer, config->name, sizeof(dme_identity_buffer));
            func_0011D380(dme_key_store->key, config->alias, sizeof(dme_key_store->key));
            dme_has_identity = 1;
        } else {
            result->status = INIT_FAILED;
            return 18;
        }
    }
    if (dme_server_api) {
        status = dme_server_api->initialize(config->name);
        if (status) {
            func_0011E718(dme_server_init_error_format, status);
            result->status = INIT_FAILED;
            return 18;
        }
    }
    func_0011D534(&dme_local_endpoints, 0, sizeof(dme_local_endpoints));
    dme_runtime->port = config->port;
    dme_local_endpoints[1].port = dme_runtime->port;
    result->status = INIT_SUCCESS;
    dme_local_endpoints[0].port = dme_runtime->port;
    dme_local_endpoints[1].type = ADDRESS_EXTERNAL;
    dme_local_endpoints[0].type = ADDRESS_LOCAL;
    func_0011D534(&dme_resolved_endpoints, 0, sizeof(dme_resolved_endpoints));
    func_0011D534(dme_discovery_probes, 0, sizeof(dme_discovery_probes));
    dme_discovery_active = 0;
    if (dme_stream_api) {
        status = dme_stream_api->initialize();
        if (status) {
            return status;
        }
    }
    dme_message_callback = config->callback;
    dme_message_user = config->user;
    dme_runtime->field60 = config->field60;
    dme_peer_broadcast_enabled = config->field64;
    return 0;
}
/* localdecomp:end dme_start_runtime */

LINKER_REMNANT("asm/mp_core/remnants", func_0014D570);

/* localdecomp:start dme_start_peer_transport */
/* dme_start_peer_transport: Start the shared eight-channel peer transport on first use.
 * Register event callbacks and return zero or 37 on failure. */
s32 dme_start_peer_transport(void) {
    PeerParams params;

    if (!dme_peer_started) {
        params.port = dme_runtime->port;
        params.channels = 8;
        params.packetSize = 512;
        params.first = dme_send_buffer_size;
        params.second = dme_receive_buffer_size;
        params.timeout = 30;
        params.field18 = dme_runtime->field60;
        params.field1c = dme_peer_broadcast_enabled;
        params.onClose = dme_on_peer_close;
        params.onStatus = dme_on_peer_status;
        params.onClient = dme_on_peer_event;
        params.onMessage = dme_on_peer_message;
        params.onAddress = dme_inject_packet;
        params.onUpdate = dme_on_peer_update;
        if (dme_has_identity) {
            params.key = dme_identity_buffer;
        } else {
            params.key = 0;
        }
        if (dme_peer_api->initialize(&params, &dme_peer_handle)) {
            dme_peer_api->shutdown(dme_peer_handle);
            dme_peer_handle = 0;
            return 37;
        }
        dme_peer_started = 1;
    }
    return 0;
}
/* localdecomp:end dme_start_peer_transport */

/* localdecomp:start dme_on_server_message */
/* dme_on_server_message: Clear direct sender information and dispatch size bytes of data from
 * client through the server connection. */
void dme_on_server_message(DmeConnection *connection, s32 client, void *data, s32 size) {
    if (size) {
        dme_runtime->address = 0;
        dme_runtime->peerPort = 0;
        dme_receive(dme_session_slot(), connection, client, data, size);
    }
}
/* localdecomp:end dme_on_server_message */

/* localdecomp:start dme_decode_reason */
/* dme_decode_reason: Translate server code into reason. Return 23 for null or unknown codes and
 * zero otherwise. */
s32 dme_decode_reason(DmeReason *reason, s32 code) {
    if (!reason) {
        return 23;
    }
    switch (code) {
    case 0: *reason = DME_REASON_SUCCESS; break;
    case 2: *reason = 2; break;
    case 3: *reason = 3; break;
    case 4: *reason = 4; break;
    case 5: *reason = 5; break;
    case 6: *reason = 6; break;
    case 7: *reason = 7; break;
    case 8: *reason = 8; break;
    case 9: *reason = 9; break;
    case 1: *reason = DME_REASON_UNKNOWN; break;
    default: return 23;
    }
    return 0;
}
/* localdecomp:end dme_decode_reason */

/* localdecomp:start dme_complete_peer_connect */
/* dme_complete_peer_connect: Apply connected and reason to connection. On success install local
 * client, address and clientCount minus one pending peers. Deliver the ready callback once. */
void dme_complete_peer_connect(DmeConnection *connection, s32 client, s32 connected, s32 clientCount, s32 reason) {
    ConnectEvent reply;
    DmeClient *peer = 0;
    DmeClient *local;
    s32 status;

    if (!connection || connection->active == DME_LINK_READY) {
        return;
    }
    if (connected) {
        if ((u32)client >= 256) {
            return;
        }
        status = dme_ensure_client(connection, client, &peer);
        if (status || !peer) {
            return;
        }
        local = peer;
        connection->pending = clientCount - 1;
        connection->index = client;
        connection->active = DME_LINK_READY;
        connection->local = local;
        local->state = DME_CLIENT_CONNECTED;
        local->field0c = 0;
        local->field10 = 0;
        local->connected = 1;
        if (dme_client_api) {
            dme_client_api->setClient(-1, client);
        }
        if (dme_stream_api && dme_stream_api->isActive(connection)) {
            status = dme_stream_api->connect(connection, client);
            if (status) {
                return;
            }
        }
        if (dme_peer_api->getAddress(dme_peer_handle, 1, &peer->address, &peer->port)) {
            return;
        }
    } else {
        status = 3;
        connection->index = 256;
        connection->local = 0;
        connection->active = DME_LINK_CLOSED;
        if (dme_stream_api && dme_stream_api->isActive(connection)) {
            dme_stream_api->disconnect(connection);
        }
    }
    if (dme_ready_callback) {
        func_0011D534(&reply, 0, sizeof(reply));
        reply.connection = connection;
        reply.state = connection->active;
        reply.reason = reason;
        reply.status = status;
        reply.user = dme_ready_user;
        dme_ready_callback(&reply);
        dme_ready_callback = 0;
        dme_ready_user = 0;
    }
}
/* localdecomp:end dme_complete_peer_connect */

/* localdecomp:start dme_on_server_ready */
/* dme_on_server_ready: Finish connection setup from connected, client, count and code. Set
 * local state or map the failure reason, then deliver the pending ready callback. */
void dme_on_server_ready(DmeConnection *connection, s32 connected, s32 client, s32 count, s32 code) {
    ConnectEvent reply;
    DmeReason reason = DME_REASON_SUCCESS;
    s32 status;

    if (connected) {
        if (connection && client < connection->capacity) {
            DmeClient *peer = 0;

            dme_ensure_client(connection, client, &peer);
            if (!peer) {
                return;
            }
            if (dme_stream_api && dme_stream_api->isActive(connection)) {
                if (dme_stream_api->connect(connection, client)) {
                    return;
                }
            }
            reason = DME_REASON_SUCCESS;
            connection->index = client;
            connection->pending = count - 1;
            connection->active = DME_LINK_READY;
            connection->local = peer;
            peer->state = DME_CLIENT_CONNECTED;
            peer->field0c = 0;
            peer->field10 = 0;
            status = 0;
            if (dme_default_address() == dme_local_address()) {
                dme_server_api->getAddress(connection->handle, &dme_local_endpoints[0].address);
            }
            peer->address = dme_default_address();
            peer->port = dme_runtime->port;
            peer->connected = 1;
            if (connection->state == DME_TARGET_SERVER_4) {
                dme_set_transport_value(connection, 1);
            }
        } else {
            if (dme_stream_api && dme_stream_api->isActive(connection)) {
                dme_stream_api->disconnect(connection);
            }
            if (connection) {
                connection->active = DME_LINK_CLOSED;
                connection->index = 256;
                connection->local = 0;
            }
            reason = DME_REASON_UNKNOWN;
            status = client >= connection->capacity ? 28 : 3;
        }
    } else {
        if (dme_stream_api && dme_stream_api->isActive(connection)) {
            dme_stream_api->disconnect(connection);
        }
        if (connection) {
            connection->active = DME_LINK_CLOSED;
        }
        status = 3;
        if (dme_decode_reason(&reason, code)) {
            reason = DME_REASON_UNKNOWN;
        }
    }
    if (dme_ready_callback) {
        func_0011D534(&reply, 0, sizeof(reply));
        reply.connection = connection;
        if (connection) {
            reply.state = connection->active;
        } else {
            reply.state = 3;
        }
        reply.reason = reason;
        reply.status = status;
        reply.user = dme_ready_user;
        dme_ready_callback(&reply);
        dme_ready_callback = 0;
        dme_ready_user = 0;
    }
}
/* localdecomp:end dme_on_server_ready */

/* localdecomp:start dme_on_disconnect */
/* dme_on_disconnect: Notify the registered close handler with the current state of connection,
 * reason 1 and saved user data. */
void dme_on_disconnect(DmeConnection *connection) {
    DisconnectEvent event;
    s32 reason = 1;

    if (dme_close_callback) {
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.field04 = connection->active;
        event.field08 = reason;
        event.field0c = 0;
        event.user = dme_close_user;
        dme_close_callback(&event);
    }
}
/* localdecomp:end dme_on_disconnect */

/* localdecomp:start dme_default_connect_info */
/* dme_default_connect_info: Initialize info for 256 clients, the next port and default voice
 * settings. Return zero or 23 for null. */
s32 dme_default_connect_info(ConnectInfo *info) {
    if (!info) {
        return 23;
    }
    func_0011D534(info, 0, sizeof(*info));
    info->capacity = 256;
    info->target.type = 0;
    info->port = dme_runtime->port + 1;
    info->onReady = 0;
    info->onClose = 0;
    info->onConnect = 0;
    info->onDisconnect = 0;
    info->onStatus = 0;
    info->statusUser = 0;
    dme_default_voice_config(&info->voice);
    info->version = 1;
    return 0;
}
/* localdecomp:end dme_default_connect_info */

/* localdecomp:start dme_begin_connect */
/* dme_begin_connect: Validate request and select peer or server setup by target type. Fill
 * response and return connection status. */
s32 dme_begin_connect(void *request, void *response) {
    ConnectInfo *info = request;
    ConnectResult *result = response;
    ConnectTarget *target;

    if (!result) {
        return 23;
    }
    result->status = 3;
    result->version = 1;
    if (!info) {
        result->status = 23;
        return 23;
    }
    if (!info->version) {
        result->status = 38;
        return 38;
    }
    target = &info->target;
    if (target->type == 1 || target->type == 3 || target->type == 4) {
        result->status = dme_open_server(info, target, result);
    } else if (target->type == 2) {
        result->status = dme_open_peer(info, target, result);
    } else {
        result->status = 23;
    }
    return result->status;
}
/* localdecomp:end dme_begin_connect */

/* localdecomp:start dme_open_server */
/* dme_open_server: Open target using info, reserve the server slot and configure callbacks and
 * optional voice. Set result and return status. Without a ready callback, poll for up to 30
 * seconds. */
s32 dme_open_server(ConnectInfo *info, ConnectTarget *target, ConnectResult *result) {
    ServerParams params;
    DmeTime timer;
    u8 payload[256];
    void *handle;
    u32 elapsed = 0;
    u16 size = 0;
    u8 *data = 0;
    DmeConnection *connection;
    s32 slot;
    s32 saved;
    s32 openStatus = 1;

    if (!result) {
        return 23;
    }
    result->version = 1;
    result->status = 3;
    result->connection = 0;
    if (!info) {
        result->status = 23;
        return 23;
    }
    if (!target) {
        result->status = 23;
        return 23;
    }
    if (!info->version) {
        result->status = 38;
        return 38;
    }
    if (info->capacity <= 0 ||
        (target->type != DME_TARGET_SERVER && target->type != DME_TARGET_HOST && target->type != DME_TARGET_SERVER_4)) {
        result->status = 23;
        return 23;
    }
    if (target->addresses.server[1].type == 3) {
        dme_save_resolver(&target->addresses.server[1]);
    }
    dme_ready_callback = info->onReady;
    dme_ready_user = info->readyUser;
    dme_close_callback = info->onClose;
    dme_close_user = info->closeUser;
    if (target->text[0].bytes[0] && target->text[1].bytes[0]) {
        func_0011D534(payload, 0, sizeof(payload));
        data = payload;
        __builtin_memcpy(data, &target->text[0], sizeof(SessionText));
        data += sizeof(SessionText);
        __builtin_memcpy(data, &target->text[1], sizeof(SessionText));
        data += sizeof(SessionText);
        size = data - payload;
        data = payload;
    }
    dme_server_api->defaults(&params);
    if (target->type == DME_TARGET_SERVER || target->type == DME_TARGET_SERVER_4) {
        params.mode = 0;
    } else if (target->type == DME_TARGET_HOST) {
        params.mode = 1;
        params.localPort = info->port;
    } else {
        result->status = 23;
        return 23;
    }
    params.address = dme_pack_ipv4(target->addresses.server[0].address);
    params.port = target->addresses.server[0].port;
    params.slot = (u16)target->slot;
    params.key = &target->key;
    params.timeout = 15000;
    params.first = dme_send_buffer_size;
    params.second = dme_receive_buffer_size;
    params.payload = data;
    params.size = size;
    params.onReady = dme_on_server_ready;
    params.onClose = dme_on_disconnect;
    params.onClient = dme_on_client_event;
    params.onMessage = dme_on_server_message;
    params.onEvent = dme_on_transport_event;

    connection = dme_alloc_connection();
    if (!connection) {
        return 22;
    }
    params.connection = connection;
    openStatus = dme_server_api->open(&handle, &params);
    if (openStatus) {
        dme_server_api->disconnect(handle);
        if (dme_ready_callback) {
            ConnectEvent event;

            func_0011D534(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = 3;
            event.reason = 1;
            event.status = 3;
            event.user = dme_ready_user;
            dme_ready_callback(&event);
        }
        result->status = dme_map_transport_error(openStatus, 3);
        if (result->status) {
            return result->status;
        }
    }
    slot = dme_server_slot((s32)(unsigned long)handle);
    result->connection = connection;
    connection->transport = slot;
    connection->handle = handle;
    result->status = dme_install_connection(slot, connection);
    if (result->status) {
        dme_free_unlinked_connection(connection);
    } else if (info->voice.enabled) {
        result->status = dme_stream_api->open(slot, info->capacity, &info->voice);
    }
    if (result->status || !connection) {
        dme_server_api->disconnect(handle);
        if (dme_ready_callback) {
            ConnectEvent event;

            func_0011D534(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = 3;
            event.reason = 1;
            event.status = 3;
            event.user = dme_ready_user;
            dme_ready_callback(&event);
        }
        return result->status;
    }
    if (dme_session_api) {
        dme_session_api->setClient(connection, 256);
    }
    /* No client index has been assigned while the link is pending. */
    connection->index = 256;
    connection->slot = target->slot;
    connection->onConnect = info->onConnect;
    connection->connectUser = info->connectUser;
    connection->capacity = info->capacity;
    connection->onDisconnect = info->onDisconnect;
    connection->disconnectUser = info->disconnectUser;
    connection->field440 = info->field120;
    connection->state = target->type;
    connection->local = 0;
    connection->active = DME_LINK_PENDING;
    saved = dme_set_target_address(connection, target->addresses.server[0].address);
    result->status = saved;
    if (saved) {
        connection->active = DME_LINK_CLOSED;
        return saved;
    }
    if (!dme_ready_callback) {
        dme_timer_start(&timer);
        while (connection->active == DME_LINK_PENDING) {
            s32 poll = dme_server_api->poll(handle, 1);
            if (poll) {
                connection->active = DME_LINK_CLOSED;
                result->status = dme_map_transport_error(poll, 3);
                if (result->status) {
                    return result->status;
                }
            }
            dme_timer_elapsed(&timer, &elapsed);
            if (elapsed > 30000) {
                connection->active = DME_LINK_CLOSED;
                result->status = 3;
                return 3;
            }
        }
        if (connection->active != DME_LINK_READY) {
            connection->active = DME_LINK_CLOSED;
            result->status = 3;
            return 3;
        }
    }
    result->status = 0;
    return 0;
}
/* localdecomp:end dme_open_server */

/* localdecomp:start dme_open_peer */
/* dme_open_peer: Configure slot zero from info and target and start the peer connection. Set
 * result and return status. Wait up to 30 seconds when no ready callback is supplied. */
s32 dme_open_peer(ConnectInfo *info, const ConnectTarget *target, ConnectResult *result) {
    PeerRequest request;
    DmeConnection *connection = 0;
    s32 status;
    u32 i;
    const PeerAddress *entry;
    u32 deadline;

    if (!result) {
        return 23;
    }
    result->status = 3;
    result->version = 1;
    if (!info || !target) {
        result->status = 23;
        return 23;
    }
    if (!info->version) {
        result->status = 38;
        return 38;
    }
    if (info->capacity <= 0 || target->type != DME_TARGET_PEER) {
        result->status = 23;
        return 23;
    }
    result->status = dme_ensure_connection(0, &connection);
    if (result->status || !connection) {
        return result->status;
    }
    if (dme_session_api) {
        dme_session_api->setClient(connection, 256);
    }
    connection->slot = 1;
    connection->capacity = info->capacity;
    connection->index = 256;
    connection->local = 0;
    connection->field440 = info->field120;
    connection->state = target->type;
    dme_ready_callback = info->onReady;
    dme_ready_user = info->readyUser;
    dme_close_callback = info->onClose;
    dme_close_user = info->closeUser;
    result->connection = connection;
    connection->onConnect = info->onConnect;
    connection->connectUser = info->connectUser;
    connection->onDisconnect = info->onDisconnect;
    connection->disconnectUser = info->disconnectUser;

    status = dme_set_status_callback(info->onStatus, info->statusUser);
    if (!status && !dme_peer_started) {
        status = dme_start_peer_transport();
    }
    if (dme_peer_api->setCapacity(dme_peer_handle, connection->capacity)) {
        return 37;
    }
    if (!status && info->voice.enabled == 1) {
        status = dme_stream_api->open(0, info->capacity, &info->voice);
    }
    if (status) {
        if (dme_stream_api) {
            dme_stream_api->disconnect(connection);
        }
        connection->active = DME_LINK_CLOSED;
        if (dme_ready_callback) {
            ConnectEvent event;

            func_0011D534(&event, 0, sizeof(event));
            event.connection = 0;
            event.state = 3;
            event.reason = 1;
            event.status = 3;
            event.user = dme_ready_user;
            dme_ready_callback(&event);
        }
        result->status = status;
        if (status) {
            return status;
        }
    }
    connection->active = DME_LINK_PENDING;
    func_0011D534(&request, 0, sizeof(request));
    request.key = info->target.key;
    for (i = 0, entry = target->addresses.peer; i < 2; i++, entry++) {
        u32 address = dme_pack_ipv4(entry->address);

        /* Type 2 supplies the remote endpoint and type 1 the local endpoint. */
        if (entry->type == 2) {
            request.address = address;
            request.port = entry->port;
        }
        if (entry->type == 1) {
            request.localAddress = address;
            request.localPort = entry->port;
        }
    }
    if (!request.port) {
        request.port = dme_runtime->port;
    }
    if (!request.localPort) {
        request.localPort = dme_runtime->port;
    }
    if (dme_peer_api->connect(dme_peer_handle, &request, dme_on_peer_ready)) {
        return 37;
    }
    if (!info->onReady) {
        deadline = dme_local_milliseconds() + 30000;
        while (connection->active == DME_LINK_PENDING) {
            if (dme_local_milliseconds() > deadline) {
                result->status = 14;
                connection->active = DME_LINK_IDLE;
                return 14;
            }
            dme_update_runtime();
        }
        if (connection->index == 256 || connection->active == DME_LINK_CLOSED) {
            result->status = 3;
            return 3;
        }
    }
    result->status = 0;
    return 0;
}
/* localdecomp:end dme_open_peer */

LINKER_REMNANT("asm/mp_core/remnants", func_0014E8D8);

/* localdecomp:start dme_save_resolver */
/* dme_save_resolver: Cache the server address for endpoint resolution. Return zero or 23 for
 * null. */
s32 dme_save_resolver(ServerAddress *address) {
    if (!address) {
        return 23;
    }
    func_0011D380(&dme_resolver_address, address, sizeof(*address));
    return 0;
}
/* localdecomp:end dme_save_resolver */

/* localdecomp:start dme_init_address_options */
/* dme_init_address_options: Clear the address lookup request and set version 1. Return zero or
 * 23 for null. */
s32 dme_init_address_options(void *request) {
    AddressOptions *options = request;

    if (!options) {
        return 23;
    }
    func_0011D534(options, 0, sizeof(*options));
    options->version = 1;
    return 0;
}
/* localdecomp:end dme_init_address_options */

/* localdecomp:start dme_begin_address_lookup */
/* dme_begin_address_lookup: Use the cached endpoint result or start resolution with the
 * callback in request. Store startup status in out and return it. */
s32 dme_begin_address_lookup(void *request, void *out) {
    AddressOptions *options = request;
    AddressResult *result = out;
    PeerEndpoint endpoint;
    s32 status;

    if (!result) {
        return 23;
    }
    result->status = 30;
    result->version = 1;
    if (!options) {
        result->status = 23;
        return 23;
    }
    if (!options->version) {
        result->status = 38;
        return 38;
    }
    if (!options->callback) {
        result->status = 23;
        return 23;
    }
    if (dme_peer_started && dme_resolved_endpoints.version && !dme_resolved_endpoints.status) {
        options->callback(&dme_resolved_endpoints);
        goto done;
    }
    if (!dme_peer_started) {
        status = dme_start_peer_transport();
        result->status = status;
        if (status) {
            return status;
        }
    }
    if (options->address.type == 3) {
        dme_save_resolver(&options->address);
    }
    if (dme_resolver_address.type != 3) {
        result->status = 23;
        return 23;
    }
    dme_address_callback = options->callback;
    endpoint.address = dme_pack_ipv4(dme_resolver_address.address);
    endpoint.port = dme_resolver_address.port;
    if (dme_peer_api->resolve(dme_peer_handle, &endpoint, dme_on_address_resolved)) {
        result->status = 37;
        return 37;
    }
done:
    result->status = 0;
    return 0;
}
/* localdecomp:end dme_begin_address_lookup */

LINKER_REMNANT("asm/mp_core/remnants", func_0014EAC8);

/* localdecomp:start dme_set_transport_value */
/* dme_set_transport_value: Pass value to the server handle on connection or to the shared peer
 * service. Return zero or the mapped transport error. */
s32 dme_set_transport_value(DmeConnection *connection, s32 value) {
    s32 status;

    if (connection && connection->transport) {
        status = dme_map_transport_error(dme_server_api->configure(connection->handle, value), 24);
        if (status) {
            return status;
        }
    } else {
        if (dme_peer_api->setValue(dme_peer_handle, value)) {
            return 37;
        }
    }
    return 0;
}
/* localdecomp:end dme_set_transport_value */

/* localdecomp:start dme_free_ping_slot */
/* dme_free_ping_slot: Return the first ping slot with no callback or 127 if all slots are
 * occupied. */
s32 dme_free_ping_slot(void) {
    s32 i;

    for (i = 0; i < 127; i++) {
        if (!dme_pending_pings[i].callback) {
            return i;
        }
    }
    return 127;
}
/* localdecomp:end dme_free_ping_slot */

/* localdecomp:start dme_record_ping */
/* dme_record_ping: On successful status record half of roundTrip for client on the session
 * connection. Adjust the clock from hostTime only for low delay samples. */
void dme_record_ping(s32 status, char *unusedAddress, u32 roundTrip, u32 hostTime,
                   DmeConnection *connection, s32 client) {
    u32 delay;
    s32 index;
    DmeTiming *timing;
    s32 host;
    u32 threshold;

    if (!dme_session_api || connection != dme_session_api->connection ||
        client >= connection->capacity || status != 0) {
        return;
    }

    host = 256;
    timing = dme_client_timing(client);
    if (!timing) {
        return;
    }
    delay = roundTrip / 2;
    index = timing->next;
    timing->samples[index++] = delay;
    if (timing->count < 100) {
        timing->count++;
    }
    dme_session_api->getHost(&host, connection);
    if (client == host && hostTime) {
        /* The original samples the clock even though it discards the value. */
        dme_room_milliseconds();
        dme_clock_delay_limit(&threshold, client);
        if ((s32)delay <= (s32)threshold) {
            dme_set_room_time(hostTime + delay);
        }
    }
    /* Wrap the history independently of its saturated sample count. */
    if (index >= 100) {
        index = 0;
    }
    timing->next = index;
    dme_timer_reset(&timing->timer);
}
/* localdecomp:end dme_record_ping */

/* localdecomp:start dme_ping_client */
/* dme_ping_client: Send a timed class zero ping to client and save the endpoint and callback in
 * a free slot. */
void dme_ping_client(s32 client) {
    PingMessage ping;
    DmeConnection *connection;
    DmeClient *peer;
    PingSlot *slot;

    if ((u32)client >= 256) {
        return;
    }
    ping.request = 1;
    ping.id = dme_free_ping_slot();
    if (ping.id == 127 || !dme_session_api) {
        return;
    }
    connection = dme_session_api->connection;
    slot = &dme_pending_pings[(u8)ping.id];
    if (!connection) {
        return;
    }
    ping.time = dme_runtime->time;
    dme_send_message(-128, connection, client, 0, 1, sizeof(ping), &ping);
    peer = dme_client_at(connection, client);
    if (!peer) {
        return;
    }
    slot->sent = dme_local_milliseconds();
    slot->callback = dme_record_ping;
    slot->address = peer->address;
    slot->port = peer->port;
    slot->internal = 1;
    slot->connection = dme_session_api->connection;
    slot->client = client;
}
/* localdecomp:end dme_ping_client */

LINKER_REMNANT("asm/mp_core/remnants", func_0014EDF8);

/* localdecomp:start dme_poll_transports */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 28 diffs: D_001A1BBC is tested with beqz from $a0 (retail: beql from
 * $v0, the return of result in the annulled slot), and retail sets `move $v0, $s4` plus
 * `movz $v0, $s4, $s4` before the null test of func_0014F738(0)'s result, a word this C does
 * not give, which shifts the tail.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (28 diffs) */
/* SocketApi (structs/mp_socket.h) as far as its update slot at 0x5C (see 166FD8.c). */
typedef struct {
    u8 pad00[0x5C];
    s32 (*update)(void);
} SocketUpdateApi;

extern SocketUpdateApi *dme_socket_api_0014BDB0;
extern ServerApi *dme_server_api;
extern StreamApi *dme_stream_api;
extern PeerApi *dme_peer_api;
extern void *dme_peer_handle;
extern s32 dme_peer_started;
extern s32 dme_dispatch_results[4];
extern DmePoll dme_poll_report;
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 dme_map_transport_error(s32 result, s32 fallback);
extern DmeConnection *dme_connection_at(u32 slot);

/* dme_poll_transports: Poll server and voice slots in mode, update sockets and service peers.
 * Record per-slot results. Return zero or the last transport or dispatch error. */
s32 dme_poll_transports(s32 mode) {
    DmeConnection *connection;
    s32 result = 0;
    s32 status;
    u8 slot;
    s32 size = sizeof(dme_poll_report);

    func_0011D534(dme_dispatch_results, 0, sizeof(dme_dispatch_results));
    func_0011D534(&dme_poll_report, 0, size);
    dme_poll_report.size = size;
    for (slot = 0; slot < 4; slot++) {
        connection = dme_connection_at(slot);
        dme_poll_report.slots[slot].connection = connection;
        dme_poll_report.slots[slot].status = 0;
        if (connection == 0) {
            continue;
        }
        if (slot != 0 && connection->active - 1 < 2U) {
            status = dme_map_transport_error(dme_server_api->poll(connection->handle, mode), 24);
            if (status != 0) {
                dme_poll_report.slots[slot].status = status;
                result = status;
                continue;
            }
            if (dme_dispatch_results[slot] != 0) {
                dme_poll_report.slots[slot].status = 12;
                result = 12;
                continue;
            }
        }
        if (dme_stream_api != 0 && dme_stream_api->isActive(connection) != 0) {
            status = dme_stream_api->poll(connection, mode);
            if (status != 0) {
                dme_poll_report.slots[slot].status = status;
                result = status;
            }
        }
    }
    dme_socket_api_0014BDB0->update();
    if (dme_peer_started == 0) {
        return result;
    }
    if (mode != 0) {
        status = dme_peer_api->update(dme_peer_handle) != 0 ? 37 : 0;
    } else {
        status = dme_peer_api->poll(dme_peer_handle) != 0 ? 37 : 0;
    }
    if (status != 0) {
        dme_poll_report.peerStatus = status;
        return status;
    }
    /* A peer dispatch failure is reported in both slot zero and the peer status. */
    if (dme_dispatch_results[0] != 0) {
        dme_poll_report.slots[0].status = 12;
        dme_poll_report.peerStatus = 12;
        return 12;
    }
    connection = dme_connection_at(0);
    if (connection == 0) {
        if (result == 0) {
            result = status;
        }
        return result;
    }
    if (connection->active - 1 < 2U) {
        dme_poll_report.slots[0].status = dme_poll_report.peerStatus;
    }
    return result;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_poll_transports\n"
    ".ent dme_poll_transports\n"
    "dme_poll_transports:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x50\n"
    "	lui $2, %hi(dme_dispatch_results_short)\n"
    "	sd $16, 0x0($sp)\n"
    "	addiu $16, $2, %lo(dme_dispatch_results_short)\n"
    "	sd $23, 0x38($sp)\n"
    "	lui $23, %hi(dme_poll_report_short)\n"
    "	sd $17, 0x8($sp)\n"
    "	addiu $17, $23, %lo(dme_poll_report_short)\n"
    "	sd $21, 0x28($sp)\n"
    "	daddu $21, $4, $0\n"
    "	daddu $5, $0, $0\n"
    "	addiu $6, $0, 0x10\n"
    "	daddu $4, $16, $0\n"
    "	sd $18, 0x10($sp)\n"
    "	sd $19, 0x18($sp)\n"
    "	daddu $19, $0, $0\n"
    "	sd $20, 0x20($sp)\n"
    "	daddu $20, $0, $0\n"
    "	sd $22, 0x30($sp)\n"
    "	addiu $22, $17, 0x8\n"
    "	sd $fp, 0x40($sp)\n"
    "	sd $31, 0x48($sp)\n"
    "	jal func_0011D534\n"
    "	lui $fp, %hi(dme_server_api_short)\n"
    "	addiu $18, $0, 0x28\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x28\n"
    "	sw $18, 0x0($17)\n"
    "	daddu $4, $19, $0\n"
    "	nop\n"
    ".L0014EE88:\n"
    "	jal dme_connection_at\n"
    "	sll $17, $19, 3\n"
    "	lui $3, %hi(D_1CD934)\n"
    "	addiu $3, $3, %lo(D_1CD934)\n"
    "	daddu $18, $2, $0\n"
    "	addu $16, $17, $22\n"
    "	addu $2, $17, $3\n"
    "	sw $18, 0x0($2)\n"
    "	beqz $18, .L0014EF7C\n"
    "	sw $0, 0x0($16)\n"
    "	beqz $19, .L0014EF34\n"
    "	lui $2, %hi(dme_stream_api_short)\n"
    "	lw $2, 0x430($18)\n"
    "	addiu $2, $2, -0x1\n"
    "	sltiu $2, $2, 0x2\n"
    "	beqz $2, .L0014EF34\n"
    "	lui $2, %hi(dme_stream_api_short)\n"
    "	lw $3, %lo(dme_server_api_short)($fp)\n"
    "	daddu $5, $21, $0\n"
    "	lw $2, 0x24($3)\n"
    "	jalr $2\n"
    "	lw $4, 0x44C($18)\n"
    "	addiu $5, $0, 0x18\n"
    "	jal dme_map_transport_error\n"
    "	daddu $4, $2, $0\n"
    "	daddu $5, $2, $0\n"
    "	beqz $5, .L0014EF08\n"
    "	lui $3, %hi(dme_dispatch_results_short)\n"
    "	sw $5, 0x0($16)\n"
    "	b .L0014EF7C\n"
    "	daddu $20, $5, $0\n"
    "	nop\n"
    ".L0014EF08:\n"
    "	sll $2, $19, 2\n"
    "	addiu $3, $3, %lo(dme_dispatch_results_short)\n"
    "	addu $2, $2, $3\n"
    "	lw $3, 0x0($2)\n"
    "	beqz $3, .L0014EF30\n"
    "	addiu $2, $0, 0xC\n"
    "	addiu $20, $0, 0xC\n"
    "	b .L0014EF7C\n"
    "	sw $2, 0x0($16)\n"
    "	nop\n"
    ".L0014EF30:\n"
    "	lui $2, %hi(dme_stream_api_short)\n"
    ".L0014EF34:\n"
    "	addiu $16, $2, %lo(dme_stream_api_short)\n"
    "	lw $2, 0x0($16)\n"
    "	beql $2, $0, .L0014EF80\n"
    "	addiu $2, $19, 0x1\n"
    "	lw $2, 0x18($2)\n"
    "	jalr $2\n"
    "	daddu $4, $18, $0\n"
    "	beqz $2, .L0014EF7C\n"
    "	daddu $5, $21, $0\n"
    "	lw $3, 0x0($16)\n"
    "	lw $2, 0x8($3)\n"
    "	jalr $2\n"
    "	daddu $4, $18, $0\n"
    "	daddu $5, $2, $0\n"
    "	beqz $5, .L0014EF7C\n"
    "	addu $2, $17, $22\n"
    "	daddu $20, $5, $0\n"
    "	sw $5, 0x0($2)\n"
    ".L0014EF7C:\n"
    "	addiu $2, $19, 0x1\n"
    ".L0014EF80:\n"
    "	andi $19, $2, 0xFF\n"
    "	sltiu $3, $19, 0x4\n"
    "	bnel $3, $0, .L0014EE88\n"
    "	daddu $4, $19, $0\n"
    "	lui $2, %hi(dme_socket_api_short)\n"
    "	lw $3, %lo(dme_socket_api_short)($2)\n"
    "	lw $2, 0x5C($3)\n"
    "	jalr $2\n"
    "	nop\n"
    "	lui $3, %hi(dme_peer_started_short)\n"
    "	lw $2, %lo(dme_peer_started_short)($3)\n"
    "	beql $2, $0, .L0014F06C\n"
    "	daddu $2, $20, $0\n"
    "	beqz $21, .L0014EFD0\n"
    "	lui $2, %hi(dme_peer_api_short)\n"
    "	lui $3, %hi(dme_peer_handle_short)\n"
    "	lw $5, %lo(dme_peer_api_short)($2)\n"
    "	lw $4, %lo(dme_peer_handle_short)($3)\n"
    "	b .L0014EFE0\n"
    "	lw $2, 0x3C($5)\n"
    ".L0014EFD0:\n"
    "	lui $3, %hi(dme_peer_handle_short)\n"
    "	lw $5, %lo(dme_peer_api_short)($2)\n"
    "	lw $4, %lo(dme_peer_handle_short)($3)\n"
    "	lw $2, 0x38($5)\n"
    ".L0014EFE0:\n"
    "	jalr $2\n"
    "	nop\n"
    "	addiu $3, $0, 0x25\n"
    "	daddu $5, $0, $0\n"
    "	movn $5, $3, $2\n"
    "	beqz $5, .L0014F008\n"
    "	addiu $3, $23, %lo(dme_poll_report_short)\n"
    "	daddu $2, $5, $0\n"
    "	b .L0014F06C\n"
    "	sw $5, 0x24($3)\n"
    ".L0014F008:\n"
    "	lui $3, %hi(dme_dispatch_results_short)\n"
    "	lw $2, %lo(dme_dispatch_results_short)($3)\n"
    "	beqz $2, .L0014F030\n"
    "	addiu $3, $0, 0xC\n"
    "	addiu $4, $23, %lo(dme_poll_report_short)\n"
    "	sw $3, 0x24($4)\n"
    "	addiu $2, $0, 0xC\n"
    "	b .L0014F06C\n"
    "	sw $3, 0x8($4)\n"
    "	nop\n"
    ".L0014F030:\n"
    "	jal dme_connection_at\n"
    "	daddu $4, $0, $0\n"
    "	daddu $18, $2, $0\n"
    "	daddu $2, $20, $0\n"
    "	beqz $18, .L0014F06C\n"
    "	movz $2, $20, $20\n"
    "	lw $2, 0x430($18)\n"
    "	addiu $2, $2, -0x1\n"
    "	sltiu $2, $2, 0x2\n"
    "	beqz $2, .L0014F06C\n"
    "	daddu $2, $20, $0\n"
    "	addiu $3, $23, %lo(dme_poll_report_short)\n"
    "	lw $2, 0x24($3)\n"
    "	sw $2, 0x8($3)\n"
    "	daddu $2, $20, $0\n"
    ".L0014F06C:\n"
    "	ld $16, 0x0($sp)\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $20, 0x20($sp)\n"
    "	ld $21, 0x28($sp)\n"
    "	ld $22, 0x30($sp)\n"
    "	ld $23, 0x38($sp)\n"
    "	ld $fp, 0x40($sp)\n"
    "	ld $31, 0x48($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x50\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_poll_transports\n"
);
#endif
/* localdecomp:end dme_poll_transports */

LINKER_REMNANT("asm/mp_core/remnants", func_0014F0A0);

/* localdecomp:start dme_update_runtime */
/* dme_update_runtime: Advance the room clock, ping peers every three seconds and update
 * objects, streams, probes and session state. Return the first error or zero. */
s32 dme_update_runtime(void) {
    u32 start;
    u32 now;
    s32 result;
    s32 poll;
    u32 previous;
    DmeConnection *connection;
    s32 i;

    dme_get_milliseconds(&start);
    poll = dme_poll_transports(1);
    if (poll) {
        return poll;
    }
    dme_get_milliseconds(&now);
    previous = dme_previous_tick;
    dme_previous_tick = now;
    dme_runtime->time += now - previous;

    if (dme_session_api && dme_session_api->connection) {
        connection = dme_session_api->connection;
        if (dme_runtime->time > dme_session_api->lastPing + 3000 &&
            connection->active == 1 && connection->index < connection->capacity) {
            for (i = 0; i < connection->capacity; i++) {
                DmeClient *peer = dme_client_at(connection, i);

                if (peer && i != connection->index && peer->connected) {
                    dme_ping_client(i);
                }
            }
            if (dme_session_api) {
                dme_session_api->lastPing = dme_runtime->time;
            }
        }
        if (dme_session_api && connection->active == 1 &&
            connection->index < connection->capacity && dme_session_api->running) {
            dme_session_api->updateObjects();
            dme_session_api->updateStreams();
        }
    }
    result = dme_expire_pings();
    if (result) {
        return result;
    }
    result = dme_poll_probes(1);
    if (result) {
        return result;
    }
    if (dme_session_api) {
        result = dme_session_api->updateSession();
        if (result) {
            return result;
        }
    }
    result = dme_expire_assemblies();
    if (result) {
        return result;
    }
    result = dme_finish_delayed_close();
    if (result) {
        return result;
    }
    return 0;
}
/* localdecomp:end dme_update_runtime */

/* localdecomp:start dme_copy_poll_status */
/* dme_copy_poll_status: Copy the most recent transport poll report to out. Return zero or 10
 * for null. */
s32 dme_copy_poll_status(void *out) {
    if (!out) {
        return 10;
    }
    func_0011D380(out, &dme_poll_report, sizeof(dme_poll_report));
    return 0;
}
/* localdecomp:end dme_copy_poll_status */

/* localdecomp:start dme_close_connection */
/* dme_close_connection: Close voice and transport on handle, clear clients and free the slot.
 * Return zero or 23 for null. */
s32 dme_close_connection(void *handle) {
    DmeConnection *connection = handle;
    DisconnectEvent event;
    u32 elapsed;
    u32 i;

    if (!connection) {
        return 23;
    }
    func_0011D534(&event, 0, sizeof(event));
    event.connection = connection;
    event.field04 = 0;
    event.field08 = 0;
    event.field0c = 0;
    event.user = dme_close_user;

    if (dme_stream_api && dme_stream_api->isActive(connection)) {
        dme_stream_api->disconnect(connection);
    }
    if (connection->active >= 1 && connection->active <= 3) {
        if (dme_peer_started && !connection->transport) {
            dme_peer_api->disconnect(dme_peer_handle);
            if (!dme_close_callback) {
                dme_timer_start(&dme_close_timer);
                do {
                    dme_peer_api->poll(dme_peer_handle);
                    dme_timer_elapsed(&dme_close_timer, &elapsed);
                /* Without a close callback, pump peer traffic for half a second. */
                } while (elapsed < 500);
            } else {
                dme_timer_start(&dme_close_timer);
                dme_close_pending = 1;
            }
        }
        if (connection->transport) {
            dme_server_api->disconnect(connection->handle);
            if (dme_close_callback) {
                dme_close_callback(&event);
            }
        }
    }

    for (i = 0; i < 256; i++) {
        DmeClient *peer = dme_client_at(connection, i);

        if (peer) {
            func_0011D534(peer, 0, sizeof(*peer));
        }
    }
    connection->active = 0;
    connection->slot = -1;
    connection->index = 256;
    connection->host = 256;
    connection->local = 0;
    connection->onConnect = 0;
    connection->connectUser = 0;
    connection->onDisconnect = 0;
    connection->disconnectUser = 0;
    connection->pending = 0;
    dme_destroy_connection(connection);
    return 0;
}
/* localdecomp:end dme_close_connection */

/* localdecomp:start dme_stop_runtime */
/* dme_stop_runtime: Stop discovery and the session, close all four slots and release timing
 * records and transports. Return zero. */
s32 dme_stop_runtime(void) {
    s32 i;

    dme_stop_probes();
    if (dme_session_api) {
        dme_session_api->shutdown();
    }
    dme_clear_all_clients();
    dme_destroy_client_table();
    dme_dispatch_destroy();
    if (dme_session_api && dme_session_api->sessionData) {
        dme_free_slot(&dme_session_api->sessionData);
    }
    for (i = 0; i < 4; i++) {
        dme_close_connection(dme_connection_at(i));
    }
    dme_free_timing();
    if (dme_peer_started) {
        dme_peer_api->shutdown(dme_peer_handle);
        dme_peer_started = 0;
    }
    if (dme_server_api) {
        dme_server_api->shutdown();
    }
    if (dme_stream_api) {
        dme_stream_api->shutdown();
    }
    return 0;
}
/* localdecomp:end dme_stop_runtime */

/* localdecomp:start dme_map_transport_error */
/* dme_map_transport_error: Translate result to a DME error. Return fallback for an unrecognized
 * result. */
s32 dme_map_transport_error(s32 result, s32 fallback) {
    switch (result) {
    case 0: fallback = 0; break;
    case 2: fallback = 23; break;
    case 8: fallback = 22; break;
    case 25: fallback = 2; break;
    case 3: fallback = 33; break;
    case 5: fallback = 18; break;
    case 6: fallback = 35; break;
    case 9: fallback = 10; break;
    case 11: fallback = 15; break;
    case 12: fallback = 3; break;
    case 13: fallback = 14; break;
    case 14:
    case 15:
    case 19: fallback = 13; break;
    case 16: fallback = 34; break;
    case 17: fallback = 26; break;
    case 20:
    case 21: fallback = 36; break;
    case 18:
    case 22: fallback = 37; break;
    case 23: fallback = 16; break;
    case 27:
    case 28: fallback = 32; break;
    }
    return fallback;
}
/* localdecomp:end dme_map_transport_error */

/* localdecomp:start dme_client_timing */
/* dme_client_timing: Return the timing history for client, allocating on first use. Return null
 * for an invalid index or allocation failure. */
DmeTiming *dme_client_timing(s32 client) {
    if ((u32)client < 256) {
        if (!dme_timing_records[client]) {
            dme_timing_records[client] = dme_alloc_zeroed(sizeof(DmeTiming));
        }
        return dme_timing_records[client];
    }
    return 0;
}
/* localdecomp:end dme_client_timing */

/* localdecomp:start dme_free_timing */
/* dme_free_timing: Release all 256 client timing slots and return zero. */
s32 dme_free_timing(void) {
    s32 i;

    for (i = 0; i < 256; i++) {
        dme_free_slot(&dme_timing_records[i]);
    }
    return 0;
}
/* localdecomp:end dme_free_timing */

/* localdecomp:start dme_connection_at */
/* dme_connection_at: Return the connection at slot or null for an index outside the four
 * transports. */
DmeConnection *dme_connection_at(u32 slot) {
    if (slot < 4) {
        return dme_connections[slot];
    }
    return 0;
}
/* localdecomp:end dme_connection_at */

/* localdecomp:start dme_alloc_connection */
/* dme_alloc_connection: Allocate and return a cleared 0x460-byte connection record. */
void * dme_alloc_connection(void) {
    return dme_alloc_zeroed(0x460);
}
/* localdecomp:end dme_alloc_connection */

/* localdecomp:start dme_install_connection */
/* dme_install_connection: Store connection in an empty slot. Return 23 if occupied or zero on
 * success. */
s32 dme_install_connection(s32 slot, DmeConnection *connection) {
    if (!dme_connections[slot]) {
        dme_connections[slot] = connection;
        return 0;
    }
    return 23;
}
/* localdecomp:end dme_install_connection */

/* localdecomp:start dme_ensure_connection */
/* dme_ensure_connection: Get or allocate the connection for slot into out. Return 23 on invalid
 * input, 22 on allocation failure or zero. */
s32 dme_ensure_connection(u32 slot, DmeConnection **out) {
    if (!out) {
        return 23;
    }
    *out = 0;
    if (slot >= 4) {
        return 23;
    }
    if (!dme_connections[slot]) {
        dme_connections[slot] = dme_alloc_connection();
        if (!dme_connections[slot]) {
            return 22;
        }
        dme_connections[slot]->transport = slot;
    }
    *out = dme_connections[slot];
    return 0;
}
/* localdecomp:end dme_ensure_connection */

/* localdecomp:start dme_free_unlinked_connection */
/* dme_free_unlinked_connection: Release connection after failure to install it in a transport
 * slot. */
void dme_free_unlinked_connection(void *connection) {
    dme_free_slot(&connection);
}
/* localdecomp:end dme_free_unlinked_connection */

/* localdecomp:start dme_destroy_connection */
/* dme_destroy_connection: Free all client records on connection and release its transport slot. */
void dme_destroy_connection(DmeConnection *connection) {
    s32 i;

    if (connection) {
        for (i = 0; i < 256; i++) {
            dme_free_client(connection, i);
        }
        dme_free_slot(&dme_connections[connection->transport]);
    }
}
/* localdecomp:end dme_destroy_connection */

/* localdecomp:start dme_client_at */
/* dme_client_at: Return the client record on connection or null for a missing connection or
 * invalid client index. */
DmeClient *dme_client_at(DmeConnection *connection, s32 client) {
    if (connection && (u32)client < 256) {
        return connection->clients[client];
    }
    return 0;
}
/* localdecomp:end dme_client_at */

/* localdecomp:start dme_ensure_client */
/* dme_ensure_client: Look up or allocate client on connection and set out. Return zero or an
 * argument or allocation error. */
s32 dme_ensure_client(DmeConnection *connection, s32 client, DmeClient **out) {
    if (!out) {
        return 23;
    }
    *out = 0;
    if ((u32)client >= 256) {
        return 23;
    }
    if (!connection) {
        return 10;
    }
    if (!connection->clients[client]) {
        connection->clients[client] = dme_alloc_zeroed(sizeof(DmeClient));
        if (!connection->clients[client]) {
            return 22;
        }
    }
    *out = connection->clients[client];
    return 0;
}
/* localdecomp:end dme_ensure_client */

/* localdecomp:start dme_free_client */
/* dme_free_client: Free the client slot on connection when a connection is present. */
void dme_free_client(DmeConnection *connection, s32 client) {
    if (connection) {
        dme_free_slot(&connection->clients[client]);
    }
}
/* localdecomp:end dme_free_client */

/* localdecomp:start dme_get_target_address */
/* dme_get_target_address: Return the special send address on record, or zero for null. */
u32 dme_get_target_address(DmeConnection *record) {
    return record ? record->field40c : 0;
}
/* localdecomp:end dme_get_target_address */

/* localdecomp:start dme_set_target_address */
/* dme_set_target_address: Parse address into the connection's special send destination. Return
 * zero or 23 for a missing argument. */
s32 dme_set_target_address(DmeConnection *connection, const char *address) {
    if (!address) {
        return 23;
    }
    if (!connection) {
        return 23;
    }
    connection->field40c = dme_pack_ipv4(address);
    return 0;
}
/* localdecomp:end dme_set_target_address */

/* localdecomp:start dme_expire_pings */
/* dme_expire_pings: Notify internal and external callbacks with error 14 after 30 seconds and
 * release the expired slots. Return zero. */
s32 dme_expire_pings(void) {
    char text[16];
    u32 now;
    u32 i;

    dme_get_milliseconds(&now);
    for (i = 0; i < 127; i++) {
        PingSlot *slot = &dme_pending_pings[i];

        if (slot->callback && (s32)(now - slot->sent - 30000) > 0) {
            dme_format_ipv4(text, (u8 *)&slot->address);
            dme_runtime->address = slot->address;
            dme_runtime->peerPort = slot->port;
            if (slot->internal == 1) {
                slot->callback(14, text, 0, 0, slot->connection, slot->client);
            } else {
                ((ExternalPingCallback)slot->callback)(14, text, 0, 0);
            }
            slot->callback = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_expire_pings */

/* localdecomp:start dme_check_lan_responder */
/* dme_check_lan_responder: Set enabled if the peer service reports the local client index of
 * slot zero. Return zero or an argument or peer error. */
s32 dme_check_lan_responder(s32 *enabled) {
    s32 client = -2;
    DmeConnection *connection;

    if (!enabled) {
        return 23;
    }
    *enabled = 0;
    connection = dme_connection_at(0);
    if (!connection) {
        return 0;
    }
    if (dme_peer_api->getClient(dme_peer_handle, &client)) {
        return 37;
    }
    if (connection->index != 256 && client == connection->index) {
        *enabled = 1;
    }
    return 0;
}
/* localdecomp:end dme_check_lan_responder */

/* localdecomp:start dme_poll_probes */
/* dme_poll_probes: Poll discovery and start queued probes. If notify is set, deliver successes
 * and ten-second timeouts. Return poll status. */
s32 dme_poll_probes(s32 notify) {
    char address[16];
    s32 accepted;
    u32 elapsed;
    u32 i;
    Probe *probe;
    s32 status;

    if (!dme_discovery_active) {
        return 0;
    }
    status = dme_map_transport_error(dme_server_api->pollDiscovery(), 24);
    if (status) {
        return status;
    }
    for (i = 0, probe = dme_discovery_probes; i < 256; i++, probe++) {
        s32 complete = 0;
        s32 error = 0;

        dme_print_ipv4(address, probe->address);
        switch (probe->state) {
        case 0:
            break;
        case 1:
            accepted = 0;
            if (!dme_server_api->probe(&accepted, probe->address, probe->port) && accepted == 1) {
                dme_timer_reset(&probe->timer);
                probe->state = 2;
            }
            break;
        case 2:
            dme_timer_elapsed(&probe->timer, &elapsed);
            if (elapsed <= 10000) {
                break;
            }
            probe->state = 4;
            /* Fall through to report the timeout. */
        /* A timed out probe waits here until notifications are enabled. */
        case 4:
            if (notify) {
                error = 14;
                complete = 1;
            }
            break;
        case 3:
            if (notify) {
                error = 0;
                complete = 1;
            }
            break;
        default:
            probe->state = 0;
            break;
        }
        if (complete) {
            if (probe->callback) {
                probe->callback(error, address, 0);
                probe->callback = 0;
            }
            probe->state = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_poll_probes */

/* localdecomp:start dme_stop_probes */
/* dme_stop_probes: Fail outstanding discovery probes with error 14, stop discovery and clear
 * the table. Return zero or the mapped shutdown error. */
s32 dme_stop_probes(void) {
    char address[16];
    u32 i;
    s32 result;

    for (i = 0; i < 256; i++) {
        Probe *probe = &dme_discovery_probes[i];

        if (probe->state == 1 || probe->state == 2) {
            probe->state = 4;
        }
        if (probe->state == 4) {
            dme_print_ipv4(address, probe->address);
            if (probe->callback) {
                probe->callback(14, address, 0);
                probe->callback = 0;
            }
            probe->state = 0;
        }
    }
    if (dme_discovery_active) {
        result = dme_map_transport_error(dme_server_api->stopDiscovery(), 24);
        if (result) {
            return result;
        }
        dme_discovery_active = 0;
    }
    func_0011D534(dme_discovery_probes, 0, sizeof(dme_discovery_probes));
    return 0;
}
/* localdecomp:end dme_stop_probes */

/* localdecomp:start dme_finish_delayed_close */
/* dme_finish_delayed_close: Fire the deferred peer close event after half a second and clear
 * the pending flag. Return zero. */
s32 dme_finish_delayed_close(void) {
    DisconnectEvent event;
    u32 elapsed;

    if (dme_close_pending) {
        dme_timer_elapsed(&dme_close_timer, &elapsed);
        if (elapsed > 500) {
            func_0011D534(&event, 0, sizeof(event));
            event.connection = dme_connection_at(0);
            event.field04 = 0;
            event.field08 = 0;
            event.field0c = 0;
            event.user = dme_close_user;
            dme_close_callback(&event);
            dme_close_pending = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_finish_delayed_close */

/* localdecomp:start dme_client_byte */
/* dme_client_byte: Return the low eight bits of client for the wire record. */
s32 dme_client_byte(s32 client) {
    return client & 0xFF;
}
/* localdecomp:end dme_client_byte */

/* localdecomp:start dme_get_resolver */
/* dme_get_resolver: Set out to the cached resolver address and return zero or 23 for null. */
s32 dme_get_resolver(void **out) {
    if (!out) {
        return 23;
    }
    *out = &dme_resolver_address;
    return 0;
}
/* localdecomp:end dme_get_resolver */

/* localdecomp:start dme_peer_flags */
/* dme_peer_flags: Map kind bits 0x10, 0x40 and 0x80 to peer flags 2, 4 and 1. Return zero or 23
 * for null. */
s32 dme_peer_flags(s8 kind, u8 *flags) {
    if (!flags) {
        return 23;
    }
    *flags = 0;
    if (kind & 0x10) {
        *flags |= 2;
    }
    if (kind & 0x40) {
        *flags |= 4;
    }
    if (kind & 0x80) {
        *flags |= 1;
    }
    return 0;
}
/* localdecomp:end dme_peer_flags */

/* localdecomp:start dme_on_peer_ready */
/* dme_on_peer_ready: Complete the slot zero connection using client and clientCount. Treat an
 * error or client -2 as failure. */
void dme_on_peer_ready(s32 client, s32 clientCount, s32 error) {
    DmeConnection *connection = dme_connection_at(0);

    if (!connection) {
        return;
    }
    if (!error && client != -2) {
        dme_complete_peer_connect(connection, client, 1, clientCount, 0);
    } else {
        dme_complete_peer_connect(connection, 256, 0, 0, 1);
    }
}
/* localdecomp:end dme_on_peer_ready */

/* localdecomp:start dme_on_peer_close */
/* dme_on_peer_close: Report a slot zero disconnect. Translate status 11 to timeout 14 and all
 * other values to error 37. */
void dme_on_peer_close(s32 status) {
    DmeConnection *connection = dme_connection_at(0);
    DisconnectEvent event;

    if (connection && dme_close_callback) {
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.field04 = connection->active;
        event.field08 = 1;
        if (status == 11) {
            event.field0c = 14;
        } else {
            event.field0c = 37;
        }
        event.user = dme_close_user;
        dme_close_callback(&event);
    }
}
/* localdecomp:end dme_on_peer_close */

/* localdecomp:start dme_on_peer_status */
/* dme_on_peer_status: Forward status with the slot zero connection and saved user data to the
 * status callback. */
void dme_on_peer_status(s32 status) {
    DmeConnection *connection = dme_connection_at(0);
    StatusEvent event;

    if (connection && dme_status_callback) {
        func_0011D534(&event, 0, sizeof(event));
        event.connection = connection;
        event.status = status;
        event.user = dme_status_user;
        dme_status_callback(&event);
    }
}
/* localdecomp:end dme_on_peer_status */

/* localdecomp:start dme_on_address_resolved */
/* dme_on_address_resolved: On successful status cache address and port on the local peer.
 * Format both endpoints and return the address callback result. */
s32 dme_on_address_resolved(u32 address, s32 port, s32 status) {
    DmeConnection *connection;
    u32 i;
    Endpoint *src;
    TextEndpoint *dst;

    if (!status) {
        dme_local_endpoints[0].port = port;
        dme_local_endpoints[0].address = address;
        connection = dme_connection_at(0);
        if (connection && connection->local) {
            connection->local->address = address;
            connection->local->port = port;
        }
    }
    dme_resolved_endpoints.status = status ? 37 : 0;
    dme_resolved_endpoints.version = 1;
    dst = dme_resolved_endpoints.addresses;
    src = dme_local_endpoints;
    for (i = 0; i < 2; i++, dst++, src++) {
        dst->type = src->type;
        dst->port = src->port;
        dme_print_ipv4(dst->address, src->address);
    }
    return dme_address_callback(&dme_resolved_endpoints);
}
/* localdecomp:end dme_on_address_resolved */

/* localdecomp:start dme_on_peer_event */
/* dme_on_peer_event: Resolve the route and connect client for state zero. Remove it for states
 * 1 and 2. */
void dme_on_peer_event(s32 client, s32 state) {
    DmeConnection *connection = dme_connection_at(0);
    s32 route;

    if (!connection) {
        return;
    }
    switch ((u32)state) {
    case 0:
        route = -1;
        if (dme_peer_api->getRoute(dme_peer_handle, client, &route)) {
            return;
        }
        if (dme_peer_api->getEndpoint(dme_peer_handle, client, route,
                                    &dme_runtime->address, &dme_runtime->peerPort)) {
            return;
        }
        connection->pending++;
        dme_peer_connected(connection, client, dme_runtime->address, dme_runtime->peerPort);
        break;
    case 1:
    case 2:
        dme_peer_disconnected(connection, client);
        break;
    }
}
/* localdecomp:end dme_on_peer_event */

/* localdecomp:start dme_on_peer_message */
/* dme_on_peer_message: Look up the source endpoint of client before dispatching size bytes of
 * data on slot zero. */
void dme_on_peer_message(s32 client, void *data, s32 size) {
    DmeConnection *connection;
    s32 route = -1;

    if (dme_peer_api->getRoute(dme_peer_handle, client, &route)) {
        return;
    }
    if (dme_peer_api->getEndpoint(dme_peer_handle, client, route,
                                &dme_runtime->address, &dme_runtime->peerPort)) {
        return;
    }
    connection = dme_connection_at(0);
    dme_receive(dme_session_slot(), connection, client, data, size);
}
/* localdecomp:end dme_on_peer_message */
