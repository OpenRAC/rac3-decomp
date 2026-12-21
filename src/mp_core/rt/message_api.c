#include "common.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start rt_init_message_api */
/* ServerApi (structs/mp_dme_transport.h) with every slot named. The slots hold functions of several
   types, so they are plain pointers; the functions keep the prototypes of their own files. */
typedef struct {
    void *open;
    void *getCode;
    void *getData;
    void *initialize;
    void *shutdown;
    void *stopDiscovery;
    void *startDiscovery;
    void *disconnect;
    void *disconnectAll;
    void *poll;
    void *pollDiscovery;
    void *pollAll;
    void *sendApp;
    void *unsupported;
    void *probe;
    void *queueUsage;
    void *getLocalAddress;
    void *getInterfaceAddress;
    void *resolve;
    void *getAddress;
    void *configure;
    void *statistics;
    void *setFlushInterval;
    void *setAggregationTime;
    void *defaults;
    void *clearOption;
    void *idle;
    void *getSocketHandle;
} MessageClientDispatch;

extern MessageClientDispatch rt_message_operations;
extern MessageClientDispatch *dme_server_api;
extern s32 rt_message_get_code();
extern u8 *rt_message_get_data();
extern s32 rt_msg_startup();
extern s32 rt_msg_shutdown();
extern s32 rt_stop_discovery();
extern s32 rt_start_discovery();
extern s32 rt_msg_open();
extern s32 rt_msg_disconnect();
extern s32 rt_msg_disconnect_all();
extern s32 rt_msg_poll();
extern s32 rt_poll_discovery();
extern s32 rt_msg_poll_all();
extern s32 rt_send_app();
extern s32 rt_msg_unsupported();
extern s32 rt_probe_address();
extern s32 rt_msg_queue_usage();
extern s32 rt_msg_get_local_address();
extern s32 rt_msg_get_interface_address();
extern s32 rt_msg_resolve();
extern s32 rt_msg_get_address();
extern s32 rt_msg_set_receive_flag();
extern s32 rt_msg_statistics();
extern s32 rt_msg_set_flush_interval();
extern s32 rt_msg_set_aggregation_time();
extern void rt_msg_default_params();
extern void rt_msg_clear_option();
extern s32 rt_msg_idle();
extern s32 rt_msg_socket_handle();

/* rt_init_message_api: Fill the message client table for server connections, address queries
 * and RT message delivery. Publish it in D_001A1B64. */
void rt_init_message_api(void) {
    MessageClientDispatch *api = &rt_message_operations;

    api->open = rt_msg_open;
    api->getCode = rt_message_get_code;
    api->getData = rt_message_get_data;
    api->initialize = rt_msg_startup;
    api->shutdown = rt_msg_shutdown;
    api->stopDiscovery = rt_stop_discovery;
    api->startDiscovery = rt_start_discovery;
    api->disconnect = rt_msg_disconnect;
    api->disconnectAll = rt_msg_disconnect_all;
    api->poll = rt_msg_poll;
    api->pollDiscovery = rt_poll_discovery;
    api->pollAll = rt_msg_poll_all;
    api->sendApp = rt_send_app;
    api->unsupported = rt_msg_unsupported;
    api->probe = rt_probe_address;
    api->queueUsage = rt_msg_queue_usage;
    api->getLocalAddress = rt_msg_get_local_address;
    api->getInterfaceAddress = rt_msg_get_interface_address;
    api->resolve = rt_msg_resolve;
    api->getAddress = rt_msg_get_address;
    api->configure = rt_msg_set_receive_flag;
    api->statistics = rt_msg_statistics;
    api->setFlushInterval = rt_msg_set_flush_interval;
    api->setAggregationTime = rt_msg_set_aggregation_time;
    api->defaults = rt_msg_default_params;
    api->clearOption = rt_msg_clear_option;
    api->idle = rt_msg_idle;
    api->getSocketHandle = rt_msg_socket_handle;
    dme_server_api = api;
}
/* localdecomp:end rt_init_message_api */

extern void rt_init_message_api(void);

/* localdecomp:start rt_register_message_client */
/* rt_register_message_client: Register the RT message client at startup. Both calls populate
 * the same operation table. */
void rt_register_message_client(void) {
    rt_init_message_api();
    rt_init_message_api();
}
/* localdecomp:end rt_register_message_client */

extern s32 dme_get_key(s32, u8 *);

/* localdecomp:start rt_message_key_mode */
/* rt_message_key_mode: Check key slot zero for a server connection. Return mode 1 with a key or
 * 2 without one. */
s32 rt_message_key_mode(void) {
    if (!dme_get_key(0, 0)) {
        return 1;
    }
    return 2;
}
/* localdecomp:end rt_message_key_mode */

extern s32 rt_message_lock_ready;
extern s32 dme_lock_enter(DmeLock *, u32 *);
extern DmeLock rt_message_mutex;

/* localdecomp:start rt_message_lock */
/* rt_message_lock: Enter the message client's shared lock. Return 26 if it is unavailable or
 * acquisition fails, otherwise zero. */
s32 rt_message_lock(void) {
    if (!rt_message_lock_ready) {
        return 26;
    }
    return dme_lock_enter(&rt_message_mutex, 0) ? 26 : 0;
}
/* localdecomp:end rt_message_lock */

extern DmeLock rt_message_mutex;
extern s32 dme_lock_leave(DmeLock *, u32 *);
extern s32 rt_message_code;
extern u8 rt_message_data[];

/* localdecomp:start rt_message_unlock */
/* rt_message_unlock: Leave the message client lock after accessing connection or discovery
 * state. */
void rt_message_unlock(void) {
    dme_lock_leave(&rt_message_mutex, 0);
}
/* localdecomp:end rt_message_unlock */

/* localdecomp:start rt_message_get_code */
/* rt_message_get_code: Return the integer property exposed in slot 4 of the message client
 * table. */
s32 rt_message_get_code(void) {
    return rt_message_code;
}
/* localdecomp:end rt_message_get_code */

/* localdecomp:start rt_message_get_data */
/* rt_message_get_data: Return the static byte array exposed in slot 8 of the message client
 * table. */
u8 * rt_message_get_data(void) {
    return rt_message_data;
}
/* localdecomp:end rt_message_get_data */

extern AddressOps *dme_socket_api;
extern u32 rt_message_users;
extern u32 rt_connection_slots;
extern s32 rt_connections;
extern s32 rt_message_lock_ready;
extern ClientApi *dme_client_api;
extern AddressState rt_address_discovery;
extern DmeLock rt_message_mutex;
extern s32 rt_socket_status(s32);
extern s32 dme_lock_init(DmeLock *);
extern void *func_0011D534(void *, s32, u32);
extern void dme_store_key(s32, const void *);

/* localdecomp:start rt_msg_startup */
/* rt_msg_startup: Acquire the RT message client. On first use start networking, set up the
 * shared lock and connection list and install the supplied key. Return zero or an
 * initialization error. */
s32 rt_msg_startup(const void *key) {
    s32 result;

    if (rt_message_users == 0) {
        result = rt_socket_status(dme_socket_api->getValue());
        if (result != 0) {
            return result;
        }

        if (dme_lock_init(&rt_message_mutex) != 0) {
            return 26;
        }

        rt_message_lock_ready = 1;
        rt_connections = 0;
        rt_connection_slots = 0;
        func_0011D534(&rt_address_discovery, 0, 12);

        if (dme_client_api != 0) {
            dme_store_key(0, key);
        }
    }

    rt_message_users++;
    return 0;
}
/* localdecomp:end rt_msg_startup */

/* The shutdown entry at 0xC of the address operations. */
typedef struct {
    u8 pad00[0xC];
    void (*shutdown)(void);
} AddressShutdownOps;

extern AddressOps *dme_socket_api;
extern u32 rt_message_users;
extern u32 rt_connection_slots;
extern void *rt_connections_0016A848;
extern void *rt_message_scratch;
extern u32 rt_message_scratch_size;
extern s32 rt_message_lock_ready;
extern ClientApi *dme_client_api;
extern DmeLock rt_message_mutex;
extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern void rt_free_connection(s32);
extern s32 rt_close_discovery(void);
extern s32 dme_heap_free(void *);
extern s32 dme_lock_destroy(DmeLock *lock);

/* localdecomp:start rt_msg_shutdown */
/* rt_msg_shutdown: Release the message client. On the last reference close all connections and
 * discovery, release buffers and destroy the lock. Return zero or a lock error. */
s32 rt_msg_shutdown(void)
{
    u32 index = 0;
    s32 result;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }
    if (rt_message_users == 1) {
        for (; index < rt_connection_slots; index++) {
            rt_free_connection(index);
        }
        rt_close_discovery();
        ((AddressShutdownOps *)dme_socket_api)->shutdown();
        if (rt_connections_0016A848 != 0) {
            dme_heap_free(&rt_connections_0016A848);
        }
        rt_connections_0016A848 = 0;
        rt_connection_slots = 0;
        if (rt_message_scratch != 0) {
            dme_heap_free(&rt_message_scratch);
            rt_message_scratch_size = 0;
        }
        if (dme_client_api != 0) {
            dme_client_api->stopSecond(0);
        }
    }
    rt_message_users--;
    rt_message_unlock();
    if (rt_message_users == 0) {
        rt_message_lock_ready = 0;
        if (dme_lock_destroy(&rt_message_mutex) != 0) {
            return 0x1A;
        }
    }
    return 0;
}
/* localdecomp:end rt_msg_shutdown */

extern s32 rt_message_lock(void);
extern s32 rt_close_discovery(void);
extern void rt_message_unlock(void);

/* localdecomp:start rt_stop_discovery */
/* rt_stop_discovery: Stop the message client's endpoint discovery under the shared lock. Return
 * the lock or close status. */
s32 rt_stop_discovery(void) {
    s32 result = rt_message_lock();

    if (result) {
        return result;
    }
    result = rt_close_discovery();
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_stop_discovery */

extern AddressState rt_address_discovery;
extern AddressOps *dme_socket_api;
extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_socket_status(s32);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start rt_start_discovery */
/* rt_start_discovery: Open a mode 3 discovery socket and retain the supplied callback. Return
 * one if already active or the lock or socket status. */
s32 rt_start_discovery(void (*const *callback)(void *, s32)) {
    SocketOptions params;
    AddressState *state;
    s32 result = 0;
    s32 error;

    error = rt_message_lock();
    if (error) {
        return error;
    }

    state = &rt_address_discovery;
    if (state->active) {
        result = 1;
        goto done;
    }

    func_0011D534(&params, 0, sizeof(params));
    params.flags = 3;
    error = dme_socket_api->create(&state->handle, 0, 0, &params);
    if (!error) {
        state->callback = *callback;
        state->active = 1;
        goto done;
    }
    result = rt_socket_status(error);

done:
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_start_discovery */

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_open_connection(void *, s32);

/* localdecomp:start rt_msg_open */
/* rt_msg_open: Open a server connection from the supplied parameters address under the message
 * lock. Write the connection ID and return the operation status. */
s32 rt_msg_open(void *connectionOut, s32 paramsAddress) {
    s32 status = rt_message_lock();
    s32 result;

    if (status) {
        return status;
    }
    result = rt_open_connection(connectionOut, paramsAddress);
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_open */

extern s32 rt_message_lock(void);
extern void rt_free_connection(s32);
extern void rt_message_unlock(void);

/* localdecomp:start rt_msg_disconnect */
/* rt_msg_disconnect: Close the indexed connection while holding the message lock. Return zero
 * or a lock error. */
s32 rt_msg_disconnect(s32 connectionId) {
    s32 result = rt_message_lock();

    if (result) {
        return result;
    }
    rt_free_connection(connectionId);
    rt_message_unlock();
    return 0;
}
/* localdecomp:end rt_msg_disconnect */

extern u32 rt_connection_slots;
extern s32 rt_message_lock(void);
extern void rt_free_connection(s32);
extern void rt_message_unlock(void);

/* localdecomp:start rt_msg_disconnect_all */
/* rt_msg_disconnect_all: Close every indexed connection while holding the message lock. Return
 * zero or a lock error. */
s32 rt_msg_disconnect_all(void) {
    s32 result;
    u32 index;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }

    for (index = 0; index < rt_connection_slots; index++)
        rt_free_connection(index);

    rt_message_unlock();
    return 0;
}
/* localdecomp:end rt_msg_disconnect_all */

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_poll_connection(u32, s32);

/* localdecomp:start rt_msg_poll */
/* rt_msg_poll: Poll the connection ID with the requested event check under the message lock.
 * Return zero or the lock or poll error. */
s32 rt_msg_poll(u32 connectionId, s32 checkEvents) {
    s32 status = rt_message_lock();
    s32 result;

    if (status) {
        return status;
    }
    result = rt_poll_connection(connectionId, checkEvents);
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_poll */

extern s32 rt_message_lock(void);
extern s32 rt_drain_discovery(void);
extern void rt_message_unlock(void);

/* localdecomp:start rt_poll_discovery */
/* rt_poll_discovery: Poll the discovery socket and deliver address results under the message
 * lock. Return the operation status. */
s32 rt_poll_discovery(void) {
    s32 result = rt_message_lock();

    if (result) {
        return result;
    }
    result = rt_drain_discovery();
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_poll_discovery */

extern u32 rt_connection_slots;
extern AddressState rt_address_discovery;
extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_connection_slot_active(u32);
extern s32 rt_poll_connection(u32, s32);
extern s32 rt_drain_discovery(void);
extern void *rt_live_connection(u32);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start rt_msg_poll_all */
/* rt_msg_poll_all: Poll each live connection until one fails. If event checking is enabled,
 * also poll active discovery. Return zero or the first error. */
s32 rt_msg_poll_all(s32 checkEvents) {
    u32 index;
    s32 result = 0;
    s32 status;

    status = rt_message_lock();
    if (status != 0) {
        return status;
    }

    for (index = 0; index < rt_connection_slots && result == 0; index++) {
        if (rt_connection_slot_active(index))
            result = rt_poll_connection(index, checkEvents);
    }

    if (rt_address_discovery.active && checkEvents && !result)
        result = rt_drain_discovery();

    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_poll_all */

/* localdecomp:start rt_send_app */
/* rt_send_app: Send up to 512 bytes of application data from a connected session to the
 * destination. Flags select the route and frame option. Return the lock, validation or send
 * status. */
s32 rt_send_app(s32 connectionId, s32 destination, s32 flags, const void *data, u32 size) {
    s32 result;
    TransportConnection *connection;
    void *endpoint;
    TransportPeer *alternate;
    s32 frameType;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }

    if (data == 0 || size > 0x200) {
        result = 2;
        goto done;
    }

    connection = rt_live_connection(connectionId);
    result = 2;
    if (connection == 0)
        goto done;

    result = 0x17;
    if (connection->state != 8)
        goto done;

    endpoint = connection->session;
    alternate = connection->peers[1];
    /* Use active auxiliary UDP unless the flags select the stream. */
    if (connection->mode == 1 && alternate != 0 && alternate->active != 0 && !(flags & 0x50))
        endpoint = alternate;

    /* 0xFFFE broadcasts to the world. 0xFFFF addresses the server. Other values select a client. */
    if (destination == 0xFFFE)
        frameType = 2;
    else if (destination == 0xFFFF)
        frameType = 11;
    else
        frameType = 3;

    result = rt_queue_frame(endpoint, frameType, destination, data, size, (flags >> 7) & 1);

done:
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_send_app */

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);

/* localdecomp:start rt_msg_unsupported */
/* rt_msg_unsupported: Check that the message lock is available, then return unsupported status
 * 3 or the lock error. */
s32 rt_msg_unsupported(void) {
    s32 status = rt_message_lock();

    if (!status) {
        rt_message_unlock();
        return 3;
    }
    return status;
}
/* localdecomp:end rt_msg_unsupported */

extern AddressState rt_address_discovery;
extern AddressOps *dme_socket_api;
extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_socket_status(s32);

/* localdecomp:start rt_probe_address */
/* rt_probe_address: Probe the supplied address and port on the active discovery socket. Write
 * the match result and return the translated status or 5 if inactive. */
s32 rt_probe_address(s32 *matched, u32 address, s32 port) {
    s32 result;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }

    *matched = 0;
    if (rt_address_discovery.active != 0) {
        result = rt_socket_status(dme_socket_api->invoke(rt_address_discovery.handle, matched, address, port));
    } else {
        result = 5;
    }

    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_probe_address */

/* localdecomp:start rt_msg_queue_usage */
/* One of the two channels of an object: two rings and their capacities. */
typedef struct {
    u8 pad00[0x48];
    u32 capacityIn;
    u32 capacityOut;
    DmeRing out;
    DmeRing in;
} MessageChannelBuffers;

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern void *rt_live_connection(u32);
extern s32 dme_ring_used(DmeRing *, u32 *);

/* rt_msg_queue_usage: Sum ring usage for both transports of the connection ID. Write incoming
 * and outgoing byte counts and percentages capped at 100. Return zero or a lock, ID or capacity
 * error. */
s32 rt_msg_queue_usage(u32 id, u32 *usedIn, u32 *usedOut, u32 *loadIn, u32 *loadOut) {
    u32 inputBytes;
    u32 outputBytes;
    s32 result = 0;
    s32 status;
    u8 *connection;
    MessageChannelBuffers **channels;
    MessageChannelBuffers *channel;
    u32 index;
    u32 totalIn;
    u32 totalOut;
    u32 sizeIn;
    u32 sizeOut;
    u32 load;

    status = rt_message_lock();
    if (status != 0) {
        return status;
    }
    connection = rt_live_connection(id);
    sizeIn = 0;
    totalIn = 0;
    sizeOut = 0;
    totalOut = 0;
    if (!connection) {
        result = 2;
    } else {
        index = 0;
        channels = (MessageChannelBuffers **)(connection + 0x70);
        for (; index < 2; index++) {
            channel = *channels++;
            if (channel) {
                inputBytes = 0;
                outputBytes = 0;
                dme_ring_used(&channel->in, &inputBytes);
                totalIn += inputBytes;
                sizeIn += channel->capacityIn;
                dme_ring_used(&channel->out, &outputBytes);
                totalOut += outputBytes;
                sizeOut += channel->capacityOut;
            }
        }
        *usedIn = totalIn;
        *usedOut = totalOut;
        if (sizeIn) {
            load = totalIn * 100 / sizeIn;
            *loadIn = load;
            if (load > 100) {
                *loadIn = 100;
            }
        } else {
            *loadIn = 0;
            result = 1;
        }
        if (sizeOut) {
            load = totalOut * 100 / sizeOut;
            *loadOut = load;
            if (load > 100) {
                *loadOut = 100;
            }
        } else {
            *loadOut = 0;
            result = 1;
        }
    }
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_queue_usage */

extern SocketApi *dme_socket_api_0016B078;

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_socket_status(s32 status);

/* localdecomp:start rt_msg_get_local_address */
/* rt_msg_get_local_address: Write the platform's local address under the message lock and
 * return the translated status. */
s32 rt_msg_get_local_address(u32 *address) {
    s32 status = rt_message_lock();
    s32 result;

    if (status) {
        return status;
    }
    result = rt_socket_status(dme_socket_api_0016B078->getAddress(address));
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_get_local_address */

/* localdecomp:start rt_msg_get_interface_address */
/* rt_msg_get_interface_address: Write the interface address under the message lock and return
 * the translated status. */
s32 rt_msg_get_interface_address(u32 *address) {
    s32 status = rt_message_lock();
    s32 result;

    if (status) {
        return status;
    }
    result = rt_socket_status(dme_socket_api_0016B078->query(address));
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_get_interface_address */

extern SocketApi *dme_socket_api_0016B078;
extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_socket_status(s32);

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern void *rt_live_connection(u32);

/* localdecomp:start rt_msg_resolve */
/* rt_msg_resolve: Resolve the supplied host name into the address output under the lock. Return
 * the translated status. */
s32 rt_msg_resolve(void *hostName, s32 addressOut) {
    s32 status;
    s32 result;

    status = rt_message_lock();
    if (status != 0) {
        return status;
    }

    result = 2;
    if (hostName != 0)
        result = rt_socket_status(dme_socket_api_0016B078->operation(hostName, addressOut));

    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_resolve */

/* localdecomp:start rt_msg_get_address */
/* rt_msg_get_address: Write the address received in the server acceptance for this connection
 * ID. Return zero or a lock, ID or connection state error. */
s32 rt_msg_get_address(s32 id, s32 *address) {
    s32 result;
    TransportLink *connection;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }

    result = 2;
    connection = rt_live_connection(id);
    if (connection != 0) {
        if (connection->type == 8) {
            *address = connection->value;
            result = 0;
        } else {
            result = 23;
        }
    }
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_get_address */

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern void *rt_live_connection(u32);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start rt_msg_set_receive_flag */
/* rt_msg_set_receive_flag: Send a type 13 receive option for the connection ID with flag
 * selector 2 and the requested enable bit. Return the lock, lookup or send status. */
s32 rt_msg_set_receive_flag(u32 id, s32 enable)
{
    TransportConnection *connection;
    u8 message[2];
    s32 result;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }
    connection = rt_live_connection(id);
    if (connection == 0) {
        result = 2;
    } else {
        message[0] = 2;
        message[1] = enable != 0;
        result = rt_queue_frame(connection->session, 0xD, 0xFFFF, message, sizeof(message), 0);
    }
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_set_receive_flag */

extern AddressOps *dme_socket_api;
extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);

/* localdecomp:start rt_msg_statistics */
/* rt_msg_statistics: Copy the network timer and four traffic counters into the output for index
 * zero. Return 3 for another index or the lock status. */
s32 rt_msg_statistics(s32 index, AddressInfo *snapshot) {
    AddressInfo stats;
    s32 status;
    s32 result;

    status = rt_message_lock();
    if (status != 0) {
        return status;
    }

    if (index == 0) {
        result = 0;
        dme_socket_api->read(&stats);
        __builtin_memcpy(&snapshot->header, &stats.header, sizeof(AddressHeader));
        snapshot->points[0].id = stats.points[0].id;
        snapshot->points[0].x = stats.points[0].x;
        snapshot->points[0].y = stats.points[0].y;
        snapshot->points[1].id = stats.points[1].id;
        snapshot->points[1].x = stats.points[1].x;
        snapshot->points[1].y = stats.points[1].y;
        snapshot->points[2].id = stats.points[2].id;
        snapshot->points[2].x = stats.points[2].x;
        snapshot->points[2].y = stats.points[2].y;
        snapshot->points[3].id = stats.points[3].id;
        snapshot->points[3].x = stats.points[3].x;
        snapshot->points[3].y = stats.points[3].y;
    } else {
        result = 3;
    }

    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_statistics */

/* A transport peer seen through its word at 0x3C. */
typedef struct {
    u8 pad00[0x3C];
    s32 flushPeriod;
} TransportFlushSetting;

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern void *rt_live_connection(u32);

/* localdecomp:start rt_msg_set_flush_interval */
/* rt_msg_set_flush_interval: Set the local flush interval in milliseconds on both transports
 * for the connection ID. Return zero or a lock or ID error. */
s32 rt_msg_set_flush_interval(u32 id, s32 milliseconds)
{
    TransportConnection *connection;
    s32 result;
    u32 index;
    TransportPeer **peers;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }
    result = 2;
    connection = rt_live_connection(id);
    peers = connection->peers;
    if (connection != 0) {
        for (index = 0; index < 2; index++) {
            if (*peers != 0) {
                ((TransportFlushSetting *)*peers)->flushPeriod = milliseconds;
            }
            peers++;
        }
        result = 0;
    }
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_set_flush_interval */

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern void *rt_live_connection(u32);
extern s32 dme_write_le16(u8 *, u16);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start rt_msg_set_aggregation_time */
/* rt_msg_set_aggregation_time: Send the aggregation interval in milliseconds as a 16-bit type
 * 14 message on the connection ID. Return the operation status. */
s32 rt_msg_set_aggregation_time(s32 id, s32 milliseconds) {
    TransportLink *connection;
    s32 result;
    u16 encodedTime;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }

    result = 2;
    connection = rt_live_connection(id);
    if (connection != 0) {
        dme_write_le16((u8 *)&encodedTime, (u16)milliseconds);
        result = rt_queue_frame(connection->endpoint, 14, 0xFFFF, &encodedTime, 2, 0);
    }
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_set_aggregation_time */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start rt_msg_default_params */
/* rt_msg_default_params: Clear the connection parameters and set stream mode, port 10075, timer
 * defaults and two 32 KiB buffers. */
void rt_msg_default_params(ServerParams *params) {
    func_0011D534(params, 0, sizeof(*params));
    params->localPort = 10075;
    params->timeout = 15000;
    params->field1c = 30;
    params->mode = 0;
    params->second = 0x8000;
    params->first = 0x8000;
}
/* localdecomp:end rt_msg_default_params */

/* localdecomp:start rt_msg_clear_option */
/* rt_msg_clear_option: Initialize the caller's message option word to zero. */
void rt_msg_clear_option(void *option) {
    *(s32 *)option = 0;
}
/* localdecomp:end rt_msg_clear_option */

extern SocketApi *dme_socket_api_0016B078;

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern s32 rt_socket_status(s32 status);

/* localdecomp:start rt_msg_idle */
/* rt_msg_idle: Run the platform socket idle hook under the message lock and return the
 * translated status. */
s32 rt_msg_idle(void) {
    s32 status = rt_message_lock();
    s32 result;

    if (status) {
        return status;
    }
    result = rt_socket_status(dme_socket_api_0016B078->reset());
    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_idle */

extern s32 rt_message_lock(void);
extern void rt_message_unlock(void);
extern void *rt_live_connection(u32);
extern SocketApi *dme_socket_api_0016B078;
extern s32 rt_socket_status(s32);

/* localdecomp:start rt_msg_socket_handle */
/* rt_msg_socket_handle: Write the underlying socket handle pointer for a connection ID. Return
 * the lock, lookup or socket status. */
s32 rt_msg_socket_handle(s32 id, void *handleOut) {
    s32 result;
    TransportLink *connection;
    TransportEndpoint *endpoint;

    result = rt_message_lock();
    if (result != 0) {
        return result;
    }

    connection = rt_live_connection(id);
    if (connection == 0 || handleOut == 0 || (endpoint = connection->endpoint) == 0) {
        result = 2;
    } else {
        result = rt_socket_status(dme_socket_api_0016B078->operate(endpoint->handle, handleOut));
    }

    rt_message_unlock();
    return result;
}
/* localdecomp:end rt_msg_socket_handle */

extern SocketApi *dme_socket_api_0016B078;

extern AddressState rt_address_discovery;

/* localdecomp:start rt_close_discovery */
/* rt_close_discovery: Close the discovery socket and clear its active flag. Return zero on
 * success or 5 if already inactive. */
s32 rt_close_discovery(void) {
    if (rt_address_discovery.active) {
        dme_socket_api_0016B078->close(rt_address_discovery.handle);
        rt_address_discovery.active = 0;
        return 0;
    }
    return 5;
}
/* localdecomp:end rt_close_discovery */
