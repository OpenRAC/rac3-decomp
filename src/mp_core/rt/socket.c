#include "common.h"
#include "structs/mp_socket.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start rt_register_sockets */
extern void *rt_init_socket_api(void);
/* rt_register_sockets: Register the platform socket services and return their operation table.
 * The startup argument is unused. */
void *rt_register_sockets(void *unusedContext)
{
    return rt_init_socket_api();
}
/* localdecomp:end rt_register_sockets */

/* The jump at 0015F82C targets 0015F840. */
LINKER_REMNANT("asm/mp_core/remnants", func_0015F838);

/* localdecomp:start rt_init_socket_api */
/* SocketApi (structs/mp_socket.h) with every slot named. The slots hold functions of several
   types, so they are plain pointers; the functions keep the prototypes of their own files. */
typedef struct {
    void *getCode;
    void *getData;
    void *init;
    void *shutdown;
    void *defaultOptions;
    void *connect;
    void *close;
    void *send;
    void *sendTo;
    void *queryEndpoint;
    void *receive;
    void *receiveFrom;
    void *readEndpoint;
    void *peek;
    void *getAddress;
    void *getInterfaceAddress;
    void *resolve;
    void *getSocketAddress;
    void *statistics;
    void *reset;
    void *getHandle;
    void *getPort;
    void *isReady;
    void *poll;
    void *startDns;
} SocketDispatch;

extern SocketDispatch rt_socket_operations;
extern SocketDispatch *dme_socket_api;
extern s32 rt_socket_get_code();
extern u8 *rt_socket_get_data();
extern s32 rt_net_init();
extern void rt_net_shutdown();
extern s32 rt_net_poll();
extern void rt_socket_default_options();
extern s32 rt_socket_create();
extern void rt_socket_close();
extern s32 rt_socket_send();
extern s32 rt_socket_send_to();
extern s32 rt_socket_query_endpoint();
extern s32 rt_socket_receive();
extern s32 rt_socket_receive_from();
extern s32 rt_socket_read_endpoint();
extern s32 rt_socket_peek();
extern s32 rt_socket_get_address();
extern void rt_socket_statistics();
extern s32 rt_socket_handle();
extern s32 rt_socket_port();
extern s32 rt_socket_ready();
extern s32 rt_dns_start();
extern s32 rt_get_local_ipv4();
extern s32 rt_get_interface_ipv4();
extern s32 rt_resolve();
extern s32 rt_network_idle();

/* rt_init_socket_api: Fill the platform socket, statistics and DNS slots. Publish the table in
 * D_001A1B6C for the network libraries and return its address. */
void *rt_init_socket_api(void) {
    SocketDispatch *api = &rt_socket_operations;

    api->getCode = rt_socket_get_code;
    api->getData = rt_socket_get_data;
    api->init = rt_net_init;
    api->shutdown = rt_net_shutdown;
    api->defaultOptions = rt_socket_default_options;
    api->connect = rt_socket_create;
    api->close = rt_socket_close;
    api->send = rt_socket_send;
    api->sendTo = rt_socket_send_to;
    api->queryEndpoint = rt_socket_query_endpoint;
    api->receive = rt_socket_receive;
    api->receiveFrom = rt_socket_receive_from;
    api->readEndpoint = rt_socket_read_endpoint;
    api->peek = rt_socket_peek;
    api->getAddress = rt_get_local_ipv4;
    api->getInterfaceAddress = rt_get_interface_ipv4;
    api->resolve = rt_resolve;
    api->getSocketAddress = rt_socket_get_address;
    api->statistics = rt_socket_statistics;
    api->reset = rt_network_idle;
    api->getHandle = rt_socket_handle;
    api->getPort = rt_socket_port;
    api->isReady = rt_socket_ready;
    api->poll = rt_net_poll;
    api->startDns = rt_dns_start;
    dme_socket_api = api;
    return api;
}
/* localdecomp:end rt_init_socket_api */

extern s32 rt_socket_code;
extern u8 rt_socket_data[];

/* localdecomp:start rt_socket_get_code */
/* rt_socket_get_code: Return the integer property in the first socket service slot. */
s32 rt_socket_get_code(void) {
    return rt_socket_code;
}
/* localdecomp:end rt_socket_get_code */

/* localdecomp:start rt_socket_get_data */
/* rt_socket_get_data: Return the static byte array advertised by the second socket service
 * slot. */
u8 * rt_socket_get_data(void) {
    return rt_socket_data;
}
/* localdecomp:end rt_socket_get_data */

extern s32 rt_socket_users;
extern u8 rt_pending_dns_query[0x220];
extern s32 rt_start_network(void);
extern void rt_reset_traffic_stats(void);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start rt_net_init */
/* rt_net_init: Acquire the socket library. Start the network, statistics clock and DNS state on
 * first use. Return zero or the startup error. */
s32 rt_net_init(void) {
    s32 result;

    if (rt_socket_users == 0) {
        result = rt_start_network();
        if (result != 0) {
            return result;
        }
        rt_reset_traffic_stats();
        func_0011D534(rt_pending_dns_query, 0, sizeof(rt_pending_dns_query));
    }
    rt_socket_users++;
    return 0;
}
/* localdecomp:end rt_net_init */

extern s32 rt_socket_users;
extern void rt_stop_network(void);

/* localdecomp:start rt_net_shutdown */
/* rt_net_shutdown: Release a socket library reference. Stop the platform network when the last
 * user leaves. */
void rt_net_shutdown(void) {
    if (rt_socket_users > 0 && --rt_socket_users == 0) {
        rt_stop_network();
    }
}
/* localdecomp:end rt_net_shutdown */

extern s32 rt_socket_users;
extern u8 rt_pending_dns_query[0x220];
extern s32 rt_dns_retry(void *);
extern s32 rt_poll_network(void);
extern s32 rt_dns_poll_reply(void *);

/* localdecomp:start rt_net_poll */
/* rt_net_poll: Service DNS retries, pump network traffic and check for a reply while
 * initialized. Return the first error or zero. */
s32 rt_net_poll(void) {
    s32 result;

    if (rt_socket_users) {
        result = rt_dns_retry(rt_pending_dns_query);
        if (result) {
            return result;
        }
        result = rt_poll_network();
        if (result) {
            return result;
        }
        result = rt_dns_poll_reply(rt_pending_dns_query);
        if (result) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end rt_net_poll */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start rt_socket_default_options */
/* rt_socket_default_options: Clear the socket options and select the default outgoing stream
 * mode. */
void rt_socket_default_options(SocketOptions *options) {
    func_0011D534(options, 0, 12);
    options->flags = 0;
}
/* localdecomp:end rt_socket_default_options */

extern DmeItem *rt_socket_allocate(void);
extern void rt_socket_default_options(SocketOptions *);
extern s32 rt_open_platform_socket(s32 *, u32, u32 *, SocketOptions *, s32 *);
extern void rt_socket_free(void *);

/* localdecomp:start rt_socket_create */
/* rt_socket_create: Open a socket for the address and port using optional settings. Write its
 * handle on success and return zero or an allocation or platform error. */
s32 rt_socket_create(DmeItem **socketOut, u32 address, s32 port, SocketOptions *options) {
    DmeItem *entry;
    SocketOptions *settings;
    s32 result;

    *socketOut = 0;
    entry = rt_socket_allocate();
    if (!entry) {
        return 10;
    }

    settings = &entry->options;
    if (options)
        *settings = *options;
    else
        rt_socket_default_options(settings);

    entry->flags = port;
    result = rt_open_platform_socket(&entry->index, address, &entry->flags, settings, &entry->cached);
    if (result) {
        rt_socket_free(entry);
        return result;
    }

    *socketOut = entry;
    entry->field04 = 1;
    return 0;
}
/* localdecomp:end rt_socket_create */

extern s32 rt_socket_is_valid(DmeItem *);
extern void rt_close_platform_socket(s32);
extern void rt_socket_free(void *);

/* localdecomp:start rt_socket_close */
/* rt_socket_close: Close a live platform socket, clear the two validity flags and release its
 * handle. */
void rt_socket_close(DmeItem *socket) {
    if (rt_socket_is_valid(socket)) {
        rt_close_platform_socket(socket->index);
        socket->field04 = 0;
        socket->field00 = 0;
        rt_socket_free(socket);
    }
}
/* localdecomp:end rt_socket_close */

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_socket_ready(DmeItem *, s32 *);
extern s32 rt_send_platform_stream(s32, const void *, u32, u32 *);
extern void rt_count_traffic(u32, u32, u32);

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_send_platform_datagram(s32, u32, u32, const void *, u32, u32 *);
extern void rt_count_traffic(u32, u32, u32);

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_query_platform_endpoint(s32, s32 *, u32, s32);
extern void rt_count_traffic(u32, u32, u32);

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_socket_ready(DmeItem *, s32 *);
extern s32 rt_read_platform_stream(s32, void *, u32, u32 *);
extern void rt_count_traffic(u32, u32, u32);

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_read_platform_datagram(s32, u32 *, s32 *, void *, u32, u32 *);
extern void rt_count_traffic(u32, u32, u32);

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_read_platform_endpoint(s32, s32 *, s32 *, s32 *);
extern void rt_count_traffic(u32, u32, u32);

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_socket_ready(DmeItem *, s32 *);
extern s32 rt_peek_platform_socket(s32, s32 *);

/* localdecomp:start rt_socket_send */
/* rt_socket_send: Send up to size bytes of data on a stream. Write the byte count and return a
 * status. A pending connection succeeds with zero sent. */
s32 rt_socket_send(DmeItem *socket, const void *data, u32 size, u32 *sent) {
    s32 result;
    s32 ready;

    *sent = 0;
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    if (socket->options.flags != 0 && socket->options.flags != 2) {
        return 12;
    }
    if (!socket->cached && !socket->options.flags) {
        ready = 0;
        result = rt_socket_ready(socket, &ready);
        if (result != 0) {
            return result;
        }
        if (!ready) {
            *sent = 0;
            return 0;
        }
        socket->cached = 1;
    }
    result = rt_send_platform_stream(socket->index, data, size, sent);
    if (result != 0) {
        return result;
    }
    /* Include 40 bytes of stream and IP headers in the traffic counters. */
    rt_count_traffic(*sent, 0, 0x28);
    return 0;
}
/* localdecomp:end rt_socket_send */

/* localdecomp:start rt_socket_send_to */
/* rt_socket_send_to: Send a datagram of the given length to the address and port. Write the
 * byte count and return zero or a socket error. */
s32 rt_socket_send_to(DmeItem *socket, u32 address, s32 port, const void *data, u32 length, u32 *sent) {
    s32 result;
    if (!address) {
        return 2;
    }
    *sent = 0;
    if (!data) {
        return 2;
    }
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    if (socket->options.flags != 1) {
        return 12;
    }
    result = rt_send_platform_datagram(socket->index, address, port, data, length, sent);
    if (result) {
        return result;
    }
    /* Count 28 bytes of UDP and IP headers. */
    rt_count_traffic(*sent, 0, 0x1C);
    return 0;
}
/* localdecomp:end rt_socket_send_to */

/* localdecomp:start rt_socket_query_endpoint */
/* rt_socket_query_endpoint: Submit the address and port on a mode 3 socket. Set the match flag
 * on a positive result and return the submission status. */
s32 rt_socket_query_endpoint(DmeItem *socket, s32 *matched, u32 address, s32 port) {
    s32 result;

    if (!matched) {
        return 2;
    }
    *matched = 0;
    if (!address) {
        return 2;
    }
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    if (socket->options.flags != 3) {
        return 12;
    }
    result = rt_query_platform_endpoint(socket->index, matched, address, port);
    if (result) {
        return result;
    }
    rt_count_traffic(28, 0, 0);
    return 0;
}
/* localdecomp:end rt_socket_query_endpoint */

/* localdecomp:start rt_socket_receive */
/* rt_socket_receive: Read up to size bytes into the stream buffer. Write the count and return
 * the status. Leave the count at zero while connecting. */
s32 rt_socket_receive(DmeItem *stream, void *buffer, u32 size, u32 *count) {
    s32 result;
    s32 ready;

    *count = 0;
    if (!buffer) {
        return 2;
    }
    if (!rt_socket_is_valid(stream)) {
        return 2;
    }
    if (stream->options.flags != 0 && stream->options.flags != 2) {
        return 12;
    }
    if (!stream->cached && !stream->options.flags) {
        ready = 0;
        result = rt_socket_ready(stream, &ready);
        if (result) {
            return result;
        }
        if (!ready) {
            *count = 0;
            return 0;
        }
        stream->cached = 1;
    }
    result = rt_read_platform_stream(stream->index, buffer, size, count);
    if (result) {
        return result;
    }
    rt_count_traffic(0, *count, 40);
    return 0;
}
/* localdecomp:end rt_socket_receive */

/* localdecomp:start rt_socket_receive_from */
/* rt_socket_receive_from: Read a datagram up to the buffer length. Report its source address,
 * port and byte count. Return the socket status. */
s32 rt_socket_receive_from(DmeItem *socket, u32 *address, s32 *port, void *buffer, u32 length, u32 *received) {
    s32 result;

    if (received == 0) {
        return 2;
    }
    *received = 0;
    if (buffer == 0) {
        return 2;
    }
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    if (socket->options.flags != 1) {
        return 12;
    }

    result = rt_read_platform_datagram(socket->index, address, port, buffer, length, received);
    if (result != 0) {
        return result;
    }

    rt_count_traffic(0, *received, 28);
    return 0;
}
/* localdecomp:end rt_socket_receive_from */

/* localdecomp:start rt_socket_read_endpoint */
/* rt_socket_read_endpoint: Poll a mode 3 socket for a result. Write the address and port if
 * found and return the poll status. */
s32 rt_socket_read_endpoint(DmeItem *socket, s32 *found, s32 *address, s32 *port) {
    s32 result;

    *found = 0;
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    if (socket->options.flags != 3) {
        return 12;
    }

    result = rt_read_platform_endpoint(socket->index, found, address, port);
    if (result != 0) {
        return result;
    }
    if (*found != 0) {
        rt_count_traffic(0, 28, 0);
    }
    return 0;
}
/* localdecomp:end rt_socket_read_endpoint */

/* localdecomp:start rt_socket_peek */
/* rt_socket_peek: Check for a pending socket result without consuming it. Write zero while
 * connecting. Return the status. */
s32 rt_socket_peek(DmeItem *socket, s32 *pending) {
    s32 ready;
    s32 result;

    *pending = 0;
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }

    if (!socket->cached && !socket->options.flags) {
        ready = 0;
        result = rt_socket_ready(socket, &ready);
        if (result != 0) {
            return result;
        }
        if (!ready) {
            *pending = 0;
            return 0;
        }
        socket->cached = 1;
    }
    return rt_peek_platform_socket(socket->index, pending);
}
/* localdecomp:end rt_socket_peek */

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_read_socket_address(s32, s32 *);

/* localdecomp:start rt_socket_get_address */
/* rt_socket_get_address: Read an address from a stream socket into the output word. Return zero
 * or a handle, mode or control error. */
s32 rt_socket_get_address(DmeItem *socket, s32 *address) {
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    if (socket->options.flags != 0 && socket->options.flags != 2) {
        return 12;
    }
    return rt_read_socket_address(socket->index, address);
}
/* localdecomp:end rt_socket_get_address */

extern void *func_0011D380(void *, const void *, u32);
extern DmeStatistics rt_traffic_stats;
extern void rt_update_traffic_rates(void);

/* localdecomp:start rt_socket_statistics */
/* rt_socket_statistics: Update transfer rates and copy the four traffic counters and timer to
 * the caller's snapshot. */
void rt_socket_statistics(void *snapshot) {
    rt_update_traffic_rates();
    func_0011D380(snapshot, &rt_traffic_stats, sizeof(rt_traffic_stats));
}
/* localdecomp:end rt_socket_statistics */

extern s32 rt_socket_is_valid(DmeItem *);

/* localdecomp:start rt_socket_handle */
/* rt_socket_handle: Write a pointer to the platform handle for a live socket. Return zero on
 * success or 2 for an invalid socket. */
s32 rt_socket_handle(DmeItem *socket, s32 **handle) {
    *handle = 0;
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    *handle = &socket->index;
    return 0;
}
/* localdecomp:end rt_socket_handle */

/* localdecomp:start rt_socket_port */
/* rt_socket_port: Copy the socket's saved port to the output word. Return zero on success or 2
 * for an invalid socket. */
s32 rt_socket_port(DmeItem *socket, u32 *port) {
    *port = 0;
    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    *port = socket->flags;
    return 0;
}
/* localdecomp:end rt_socket_port */

extern s32 rt_socket_is_valid(DmeItem *);
extern s32 rt_check_platform_ready(s32, s32 *);

/* localdecomp:start rt_socket_ready */
/* rt_socket_ready: Poll an outgoing stream until it connects, then reuse the cached ready flag.
 * Write that flag and return the poll status. */
s32 rt_socket_ready(DmeItem *socket, s32 *ready) {
    s32 result;

    if (!rt_socket_is_valid(socket)) {
        return 2;
    }
    if (socket->options.flags) {
        return 12;
    }
    if (!socket->cached) {
        result = rt_check_platform_ready(socket->index, &socket->cached);
        if (result) {
            return result;
        }
    }
    *ready = socket->cached;
    return 0;
}
/* localdecomp:end rt_socket_ready */
