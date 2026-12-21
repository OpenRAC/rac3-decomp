#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"
#include "structs/mp_socket.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void dme_register_peer_transport(void);
extern s32 dme_endpoint_accept(DmeEndpointState *ctx, DmeRemote *conn);
/* --- end of declarations from other files --- */

/* localdecomp:start dme_register_peer_transport */
extern void dme_init_transport_api(void);
/* dme_register_peer_transport: Install the endpoint operations used by peer services at network
 * startup. */
void dme_register_peer_transport(void)
{
    dme_init_transport_api();
}
/* localdecomp:end dme_register_peer_transport */

/* localdecomp:start dme_init_transport_api */
/* PeerTransportApi (structs/mp_dme_item.h) with every slot named; 0x58 is never set here.
   The slots hold functions of several types, so they are plain pointers; the functions
   keep the prototypes of their own files (unprototyped here where that is compatible). */
typedef struct {
    void *getData;
    void *create;
    void *release;
    void *resizeQueue;
    void *setXmlBudget;
    void *getQueueSize;
    void *getXmlBudget;
    void *getQueueUsage;
    void *discover;
    void *getPublicAddress;
    void *getLocalAddress;
    void *getAddress;
    void *markConnected;
    void *connect;
    void *close;
    void *setPeerIndex;
    void *sendPeer;
    void *send;
    void *broadcast;
    void *receive;
    void *peek;
    void *setAutoAccept;
    void *unused;
    void *reject;
    void *addPeer;
    void *poll;
    void *refresh;
} PeerTransportDispatch;

extern PeerTransportDispatch dme_transport_operations;
extern PeerTransportDispatch *dme_transport_api;
extern u8 *dme_transport_get_data();
extern s32 dme_endpoint_create();
extern void dme_endpoint_destroy();
extern s32 dme_endpoint_resize_queue();
extern s32 dme_endpoint_set_xml_budget();
extern s32 dme_endpoint_queue_capacity();
extern s32 dme_endpoint_get_xml_budget();
extern s32 dme_endpoint_queue_usage();
extern s32 dme_endpoint_discover();
extern s32 dme_endpoint_public_address();
extern s32 dme_endpoint_local_address();
extern s32 dme_endpoint_remote_address();
extern s32 dme_endpoint_mark_connected();
extern s32 dme_endpoint_connect();
extern void dme_endpoint_close_remote();
extern void dme_remote_set_peer_index();
extern s32 dme_endpoint_send(DmeEndpointState *, DmeRemote *, u8, s32, s32);
extern s32 dme_endpoint_send_to();
extern s32 dme_endpoint_broadcast(DmeEndpointState *ctx, u8 flags, const void *data, u32 size);
extern s32 dme_endpoint_receive();
extern s32 dme_endpoint_peek();
extern s32 dme_endpoint_set_auto_accept();
extern s32 dme_endpoint_reject();
extern s32 dme_endpoint_add_peer();
extern s32 dme_endpoint_poll();
extern s32 dme_endpoint_update();

/* dme_init_transport_api: Publish the endpoint, packet and discovery handlers for peer
 * transport in D_001A1B78. Leave slot 0x58 unassigned. */
void dme_init_transport_api(void) {
    PeerTransportDispatch *api = &dme_transport_operations;

    api->getData = dme_transport_get_data;
    api->create = dme_endpoint_create;
    api->release = dme_endpoint_destroy;
    api->resizeQueue = dme_endpoint_resize_queue;
    api->setXmlBudget = dme_endpoint_set_xml_budget;
    api->getQueueSize = dme_endpoint_queue_capacity;
    api->getXmlBudget = dme_endpoint_get_xml_budget;
    api->getQueueUsage = dme_endpoint_queue_usage;
    api->discover = dme_endpoint_discover;
    api->getPublicAddress = dme_endpoint_public_address;
    api->getLocalAddress = dme_endpoint_local_address;
    api->getAddress = dme_endpoint_remote_address;
    api->markConnected = dme_endpoint_mark_connected;
    api->connect = dme_endpoint_connect;
    api->close = dme_endpoint_close_remote;
    api->setPeerIndex = dme_remote_set_peer_index;
    api->sendPeer = dme_endpoint_send;
    api->send = dme_endpoint_send_to;
    api->broadcast = dme_endpoint_broadcast;
    api->receive = dme_endpoint_receive;
    api->peek = dme_endpoint_peek;
    api->setAutoAccept = dme_endpoint_set_auto_accept;
    api->reject = dme_endpoint_reject;
    api->addPeer = dme_endpoint_add_peer;
    api->poll = dme_endpoint_poll;
    api->refresh = dme_endpoint_update;
    dme_transport_api = api;
}
/* localdecomp:end dme_init_transport_api */

extern u8 dme_transport_data[];

/* localdecomp:start dme_transport_get_data */
/* dme_transport_get_data: Return the static byte array exposed by the transport's first slot. */
u8 * dme_transport_get_data(void) {
    return dme_transport_data;
}
/* localdecomp:end dme_transport_get_data */

/* localdecomp:start dme_endpoint_create */
/* The settings the transport is created from (func_00162B28 passes them). */
typedef struct {
    u32 port;
    void *slot;
    u32 count;
    u32 capacity;
    u32 queueSize;
    u32 collectionSize;
    u32 interval;
    u32 xmlBudget;
    s32 useQueue;
    void (*callback)(DmeEndpointState *, s32, s32, s32, void *);
    void *context;
} EndpointSettings;

/* DmeEndpointState as this function fills it. 0x7C keeps the caller's value as a pointer: its
   store need not wait for the loads of the u32 settings, as in retail. The other files read it
   as DmeEndpointState's slot (playerId, index). */
typedef struct {
    DmeItem *handle;
    DmeRemote *entries;
    DmeRequest *request;
    DmeWriteCursor collection;
    DmeWriteCursor queue;
    DmeTime timer;
    u8 *buffer;
    u8 *receiveBuffer;
    u32 count;
    u32 queueSize;
    u32 collectionSize;
    u32 capacity;
    u32 interval;
    u32 xmlBudget;
    u32 id;
    u32 sequence;
    u8 pad6c[4];
    s32 active;
    u32 address;
    u32 port;
    void *slot;
    void (*callback)(DmeEndpointState *, s32, s32, s32, void *);
    void *context;
} EndpointSetup;

extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_peer_random_id(void);
extern s32 dme_block_pool_create(DmeWriteCursor *, u32);
extern s32 dme_endpoint_open_socket();
extern s32 dme_timer_reset(DmeTime *);
extern void dme_endpoint_destroy(void *);

/* dme_endpoint_create: Build an endpoint from settings and write its handle to out. Return zero
 * on success, 1 for missing out or callback, 9 on allocation failure, 10 on buffer setup
 * failure or the socket error from func_001698A8. */
s32 dme_endpoint_create(EndpointSetup **out, EndpointSettings *settings) {
    EndpointSetup *endpoint = 0;
    s32 result;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    if (settings->callback == 0) {
        return 1;
    }
    do {
        dme_heap_calloc(&endpoint, sizeof(*endpoint));
        if (endpoint == 0) {
            result = 9;
            break;
        }
        endpoint->count = settings->count;
        endpoint->queueSize = settings->queueSize;
        endpoint->collectionSize = settings->collectionSize;
        endpoint->callback = settings->callback;
        endpoint->slot = settings->slot;
        endpoint->context = settings->context;
        endpoint->capacity = settings->capacity;
        endpoint->interval = settings->interval;
        endpoint->xmlBudget = settings->xmlBudget;
        endpoint->port = settings->port;
        /* Default to one remote, 4 KiB queues, 1438 payload bytes and a 30 ms interval. */
        if (endpoint->count == 0) {
            endpoint->count = 1;
        }
        if (endpoint->queueSize == 0) {
            endpoint->queueSize = 0x1000;
        }
        if (endpoint->collectionSize == 0) {
            endpoint->collectionSize = 0x1000;
        }
        if (endpoint->capacity == 0) {
            endpoint->capacity = 0x59E;
        }
        if (endpoint->interval == 0) {
            endpoint->interval = 30;
        }
        endpoint->id = dme_peer_random_id();
        endpoint->sequence = dme_peer_random_id();
        dme_heap_calloc(&endpoint->entries, endpoint->count * sizeof(DmeRemote));
        if (endpoint->entries == 0) {
            result = 9;
            break;
        }
        if (dme_block_pool_create(&endpoint->collection, endpoint->collectionSize)) {
            result = 10;
            break;
        }
        if (settings->useQueue) {
            if (dme_block_pool_create(&endpoint->queue, endpoint->queueSize)) {
                result = 10;
                break;
            }
        }
        result = dme_endpoint_open_socket(endpoint);
        if (result) {
            break;
        }
        *out = endpoint;
        dme_timer_reset(&endpoint->timer);
        return 0;
    } while (0);
    dme_endpoint_destroy(endpoint);
    return result;
}
/* localdecomp:end dme_endpoint_create */

extern s32 dme_endpoint_close_socket(DmeEndpointState *);
extern void dme_block_pool_destroy(DmeWriteCursor *);
extern s32 dme_heap_free(void *);

/* localdecomp:start dme_endpoint_destroy */
/* dme_endpoint_destroy: Close the endpoint socket and release all remote and shared queues,
 * including partial setup after an error. */
void dme_endpoint_destroy(void *context) {
    DmeEndpointState *endpoint = context;
    DmeRemote *remote;
    u32 index = 0;

    if (endpoint == 0) {
        return;
    }

    if (endpoint->handle) {
        dme_endpoint_close_socket(endpoint);
    }

    if (endpoint->entries) {
        remote = endpoint->entries;
        while (index < endpoint->count) {
            if (remote->state) {
                dme_block_pool_destroy(&remote->first);
                dme_block_pool_destroy(&remote->second);
                remote->state = 0;
            }
            index++;
            remote++;
        }
        dme_heap_free(&endpoint->entries);
    }

    if (endpoint->queue.data) {
        dme_block_pool_destroy(&endpoint->queue);
    }
    dme_block_pool_destroy(&endpoint->collection);
    dme_heap_free(&endpoint);
}
/* localdecomp:end dme_endpoint_destroy */

extern s32 dme_block_resize(DmeWriteCursor *, u32);

/* localdecomp:start dme_endpoint_resize_queue */
/* dme_endpoint_resize_queue: Resize a connected remote's send queue (0) or receive queue (1) to
 * the given capacity. Return zero or an endpoint, state or allocation error. */
s32 dme_endpoint_resize_queue(void *endpoint, DmeRemote *remote, s32 queue, u32 capacity) {
    if (endpoint == 0) {
        return 2;
    }
    if (remote == 0) {
        return 3;
    }
    if (remote->state != 12) {
        return 3;
    }
    if (capacity == 0) {
        return 1;
    }
    if (queue == 0) {
        return dme_block_resize(&remote->first, capacity);
    }
    if (queue == 1) {
        return dme_block_resize(&remote->second, capacity);
    }
    return 1;
}
/* localdecomp:end dme_endpoint_resize_queue */

/* localdecomp:start dme_endpoint_set_xml_budget */
/* dme_endpoint_set_xml_budget: Set the endpoint's XML budget in bytes for discovery. Return 2
 * for a missing endpoint or zero. */
s32 dme_endpoint_set_xml_budget(Field_165E40 *endpoint, u32 bytes) {
    if (!endpoint) {
        return 2;
    }
    endpoint->value = bytes;
    return 0;
}
/* localdecomp:end dme_endpoint_set_xml_budget */

/* localdecomp:start dme_endpoint_queue_capacity */
/* dme_endpoint_queue_capacity: Read a connected remote's send or receive buffer size on the
 * endpoint. Write the capacity and return zero or an argument or state error. */
s32 dme_endpoint_queue_capacity(void *endpoint, s32 *remoteWords, s32 queue, s32 *capacity)
{
    *capacity = 0;
    if (endpoint == 0) {
        return 2;
    }
    if (remoteWords == 0) {
        return 3;
    }
    if (remoteWords[0] != 12) {
        return 3;
    }
    if (queue == 0) {
        *capacity = remoteWords[6];
        return 0;
    }
    if (queue == 1) {
        *capacity = remoteWords[12];
        return 0;
    }
    return 1;
}
/* localdecomp:end dme_endpoint_queue_capacity */

typedef struct {
    u8 pad00[0x5C];
    u32 xmlBudget;
} EndpointDiscoverySettings;

/* localdecomp:start dme_endpoint_get_xml_budget */
/* dme_endpoint_get_xml_budget: Write the endpoint's discovery XML budget in bytes. Return 2 for
 * a missing endpoint or zero. */
s32 dme_endpoint_get_xml_budget(EndpointDiscoverySettings *endpoint, u32 *bytes) {
    *bytes = 0;
    if (!endpoint) {
        return 2;
    }
    *bytes = endpoint->xmlBudget;
    return 0;
}
/* localdecomp:end dme_endpoint_get_xml_budget */

extern DmeRequest *dme_shared_discovery_request;
extern s32 dme_shared_discovery_started;
extern s32 net_create_discovery(DmeRequest **, DmeItem *, u32);
extern s32 net_set_xml_budget(DmeRequest *, u32);
extern void dme_endpoint_discovery_complete(DmeRequest *, s32, s32, s32, s32, void *);
extern s32 net_start_endpoint_discovery(DmeRequest *, u32, u32, void (*)(DmeRequest *, s32, s32, s32, s32, void *), void *);

extern s32 net_get_external_endpoint(DmeRequest *, u32 *, u32 *);
extern s32 dme_endpoint_local_address(void *, u32 *, s32 *);

/* localdecomp:start dme_endpoint_queue_usage */
/* dme_endpoint_queue_usage: Report capacity, bytes used and percent full for queue 0 or 1 of a
 * connected remote. Outputs are optional. Return zero or an endpoint, remote or queue error. */
s32 dme_endpoint_queue_usage(void *endpoint, DmeRemote *remote, s32 queue, u32 *capacity, u32 *used, u32 *percent) {
    if (!endpoint) {
        return 2;
    }
    if (!remote) {
        return 3;
    }
    if (remote->state != 12) {
        return 3;
    }
    if (queue == 0) {
        if (capacity)
            *capacity = remote->first.size;
        if (used)
            *used = remote->first.used;
        if (percent) {
            *percent = remote->first.used * 100 / remote->first.size;
            if (*percent > 100)
                *percent = 100;
        }
        return 0;
    }
    if (queue != 1) {
        return 1;
    }
    if (capacity)
        *capacity = remote->second.size;
    if (used)
        *used = remote->second.used;
    if (percent) {
        *percent = remote->second.used * 100 / remote->second.size;
        if (*percent > 100)
            *percent = 100;
    }
    return 0;
}
/* localdecomp:end dme_endpoint_queue_usage */

/* localdecomp:start dme_endpoint_discover */
/* dme_endpoint_discover: Start UPnP discovery with the supplied options and mark the endpoint
 * active. Return zero, 2 for a missing endpoint or 15 if busy or setup fails. */
s32 dme_endpoint_discover(DmeEndpointState *endpoint, DmeEndpointOptions *options) {
    s32 shared = 0;

    if (endpoint == 0) {
        return 2;
    }
    if (endpoint->active != 0) {
        return 15;
    }

    /* The first eight channels share a discovery request. */
    if (endpoint->slot.index < 8) {
        endpoint->request = dme_shared_discovery_request;
        shared = 1;
    }

    if (endpoint->request == 0) {
        if (net_create_discovery(&endpoint->request, endpoint->handle, endpoint->port) != 0) {
            return 15;
        }
        if (net_set_xml_budget(endpoint->request, endpoint->config) != 0) {
            return 15;
        }
    }

    if (shared)
        dme_shared_discovery_request = endpoint->request;

    if (!dme_shared_discovery_started || !shared) {
        if (net_start_endpoint_discovery(endpoint->request, options->first, options->second, dme_endpoint_discovery_complete, endpoint) != 0) {
            return 15;
        }
        if (shared)
            dme_shared_discovery_started = 1;
    }

    endpoint->active = 1;
    return 0;
}
/* localdecomp:end dme_endpoint_discover */

/* localdecomp:start dme_endpoint_public_address */
/* dme_endpoint_public_address: Write the endpoint's discovered address and port, falling back
 * to the local pair. Return zero or a lookup error. */
s32 dme_endpoint_public_address(DmeEndpointState *endpoint, u32 *address, s32 *port) {
    if (endpoint == 0) {
        return 2;
    }
    if (endpoint->request != 0) {
        if (net_get_external_endpoint(endpoint->request, address, (u32 *)port) == 0) {
            return 0;
        }
        return dme_endpoint_local_address(endpoint, address, port);
    }
    return dme_endpoint_local_address(endpoint, address, port);
}
/* localdecomp:end dme_endpoint_public_address */

extern SocketApi *dme_socket_api;
typedef struct {
    u8 pad00[0x78];
    s32 port;
} EndpointPort;

/* localdecomp:start dme_endpoint_local_address */
/* dme_endpoint_local_address: Read the local socket address and the endpoint's bound port into
 * the supplied outputs. Return zero or an endpoint or socket error. */
s32 dme_endpoint_local_address(void *endpoint, u32 *address, s32 *port) {
    EndpointPort *socket = endpoint;

    if (!socket) {
        return 2;
    }
    if (dme_socket_api->getAddress(address)) {
        return 16;
    }
    *port = socket->port;
    return 0;
}
/* localdecomp:end dme_endpoint_local_address */

typedef struct {
    u32 address;
    u32 port;
} PacketSource;
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);

/* localdecomp:start dme_endpoint_remote_address */
/* dme_endpoint_remote_address: Write the remote's address and port or the source of the first
 * unassociated packet on the endpoint. Return zero or an endpoint or queue error. */
s32 dme_endpoint_remote_address(DmeEndpointState *endpoint, DmeRemote *remote, u32 *address, u32 *port) {
    DmeBlock *node;
    PacketSource *pair;

    if (!endpoint) {
        return 2;
    }

    if (remote) {
        *address = remote->destination;
        *port = remote->channel;
    } else {
        node = dme_block_head(&endpoint->collection);
        if (!node) {
            return 10;
        }
        pair = (PacketSource *)dme_block_payload((u8 *)node);
        *address = pair->address;
        *port = pair->port;
    }
    return 0;
}
/* localdecomp:end dme_endpoint_remote_address */

extern s32 net_mark_endpoint_connected(s32 *);

/* localdecomp:start dme_endpoint_mark_connected */
/* dme_endpoint_mark_connected: Mark the endpoint's discovery request connected. Return 2 for a
 * null endpoint or zero regardless of request status. */
s32 dme_endpoint_mark_connected(s32 **endpoint) {
    if (!endpoint) {
        return 2;
    }
    net_mark_endpoint_connected(endpoint[2]);
    return 0;
}
/* localdecomp:end dme_endpoint_mark_connected */

/* localdecomp:start dme_endpoint_connect */
/* The remote as this function fills it. */
typedef struct {
    s32 state;
    u8 pad04[4];
    u32 destination;
    u32 remotePort;
    DmeWriteCursor sendQueue;
    DmeWriteCursor receiveQueue;
    DmeTime timer;
    DmeTime sendTimer;
    u8 pad50[0x10];
    u32 elapsed;
    u32 interval;
    u32 connectionId;
    u32 remoteId;
    u32 sequence;
    u8 pad74[0xC];
    s32 peerIndex;
} ConnectingRemote;

typedef struct {
    u8 pad00[0x50];
    u32 sendSize;
    u32 receiveSize;
} EndpointQueueSizes;

typedef struct {
    u32 address;
    u32 port;
    s32 peerIndex;
} RemoteTarget;

extern DmeHandshakeApi *dme_client_api;
extern s32 dme_endpoint_public_address(DmeEndpointState *, u32 *, s32 *);
extern s32 dme_endpoint_local_address(void *, u32 *, s32 *);
extern PoolEntry *dme_find_free_remote(DmePool *);
extern s32 dme_block_pool_create(DmeWriteCursor *, u32);
extern s32 dme_peer_random_id(void);
extern s32 dme_timer_start(DmeTime *);
extern s32 dme_peer_key_mode(void);
extern s32 dme_queue_handshake(DmeEndpointState *, DmeRemote *, DmeHandshake *);
extern void dme_make_packet_header(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 dme_queue_packet(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

/* dme_endpoint_connect: Open a remote for the target address, port and peer index. Write the
 * new remote and begin the handshake. Return 21 for either local address pair or the setup
 * status. */
s32 dme_endpoint_connect(DmeEndpointState *endpoint, RemoteTarget *target, ConnectingRemote **out) {
    DmeHandshake handshake;
    DmePacketHeader header;
    u32 address;
    s32 port;
    ConnectingRemote *remote;
    s32 result;

    if (!out) {
        return 1;
    }
    *out = 0;
    if (!endpoint) {
        return 2;
    }
    address = 0;
    port = 0;
    dme_endpoint_public_address(endpoint, &address, &port);
    if (target->port == port && address == target->address) {
        return 21;
    }
    address = 0;
    port = 0;
    dme_endpoint_local_address(endpoint, &address, &port);
    if (target->port == port && address == target->address) {
        return 21;
    }
    remote = (ConnectingRemote *)dme_find_free_remote((DmePool *)endpoint);
    if (!remote) {
        return 7;
    }
    *out = remote;
    if (dme_block_pool_create(&remote->sendQueue, ((EndpointQueueSizes *)endpoint)->sendSize) != 0
        || dme_block_pool_create(&remote->receiveQueue, ((EndpointQueueSizes *)endpoint)->receiveSize) != 0) {
        remote->state = 6;
        return 7;
    }
    /* An outgoing request waits for the remote's answer. */
    remote->state = 9;
    remote->connectionId = dme_peer_random_id();
    remote->sequence = dme_peer_random_id();
    remote->remotePort = target->port;
    remote->destination = target->address;
    dme_timer_start(&remote->timer);
    dme_timer_start(&remote->sendTimer);
    remote->interval = 1000;
    remote->elapsed = 0;
    remote->peerIndex = target->peerIndex;
    if (dme_peer_key_mode() == 1) {
        dme_client_api->negative(-1, remote->peerIndex, &handshake);
        result = dme_queue_handshake(endpoint, (DmeRemote *)remote, &handshake);
    } else {
        dme_make_packet_header(endpoint, (DmeRemote *)remote, 4, &header);
        header.flags |= 0x40;
        result = dme_queue_packet(endpoint, (DmeRemote *)remote, &header, 0, 0);
    }
    if (result) {
        remote->state = 6;
        return 7;
    }
    return 0;
}
/* localdecomp:end dme_endpoint_connect */

extern void dme_make_packet_header(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 dme_queue_packet(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

/* localdecomp:start dme_endpoint_close_remote */
/* dme_endpoint_close_remote: Close a remote on the endpoint. Send a disconnect on a live route
 * and mark other states for cleanup. */
void dme_endpoint_close_remote(DmeEndpointState *endpoint, DmeRemote *remote) {
    DmePacketHeader header;

    if (!endpoint || !remote) {
        return;
    }

    if (remote->state == 12 || remote->state == 3) {
        remote->state = 5;
        dme_make_packet_header(endpoint, remote, 4, &header);
        /* Bit 0x10 marks a disconnect. */
        header.flags |= 0x10;
        dme_queue_packet(endpoint, remote, &header, 0, 0);
    } else {
        remote->state = 4;
    }
}
/* localdecomp:end dme_endpoint_close_remote */

typedef struct {
    u8 pad00[0x80];
    u32 peerIndex;
} RemotePeerIndex;

/* localdecomp:start dme_remote_set_peer_index */
/* dme_remote_set_peer_index: Associate the remote with the supplied service peer index if the
 * remote exists. */
void dme_remote_set_peer_index(RemotePeerIndex *remote, u32 peerIndex) {
    if (remote) {
        remote->peerIndex = peerIndex;
    }
}
/* localdecomp:end dme_remote_set_peer_index */

extern SocketApi *dme_socket_api;
extern void *func_0011D380(void *dst, const void *src, u32 size);
s32 dme_endpoint_send_to(DmeEndpointState *endpoint, u32 address, s32 port, const void *data, u32 size);

/* localdecomp:start dme_endpoint_send */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 132 diffs: control flow, checks and calls are retail's; register allocation
 * differs: this C hoists 0x50020 out of the loop and ranks it above data, where retail gives $s6
 * to data, $s7 to the 0xFFFF00FF mask and $fp to flags & 2. Retail's instructions, with symbol
 * names. */
#if 0 /* C version (132 diffs) */

typedef struct {
    u8 data[12];
} QueuedPacketState;

/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} QueuedPacketHeader;

typedef struct {
    u8 pad00[0x58];
    u32 waitSequence;
    u8 pad5c[0x7C - 0x5C];
    u32 orderedCount;
} RemoteSendState;

extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern s32 dme_read_retry_state(); /* QueuedPacketState * here. The declaration lets 167978.c use its own type. */
extern s32 dme_read_queued_header(u8 *, PacketAddress *);
extern s32 dme_extend_queued_packet(DmeEndpointState *, DmeRemote *, u8, DmeBlock *, s32, s32);
extern void dme_make_packet_header(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 dme_queue_packet(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

/* dme_endpoint_send: Queue the payload at the given address and length for a connected remote.
 * Merge compatible packets within the endpoint limit. Return zero or a queue, argument or state
 * error. */
s32 dme_endpoint_send(DmeEndpointState *endpoint, DmeRemote *remote, u8 flags, s32 dataAddress, s32 length)
{
    QueuedPacketHeader entry;
    QueuedPacketState sendState;
    DmeBlock *node;
    DmeBlock *compatible = 0;
    s32 result;

    if (!endpoint) {
        return 2;
    }
    if (!remote) {
        return 3;
    }
    if (remote->state != 12) {
        return 3;
    }
    if (!dataAddress || !length || endpoint->capacity < (u32)length) {
        return 1;
    }
    node = dme_block_head(&remote->first);
    if (!node) {
        return 10;
    }
    for (; node; node = node ? node->next : 0) {
        if (dme_read_retry_state(node, &sendState)) {
            continue;
        }
        if (dme_read_queued_header((u8 *)node, &entry.address)) {
            continue;
        }
        if (sendState.data[0]) {
            continue;
        }
        /* Skip queued packets marked for separate delivery or handshake processing. */
        if (entry.word & 0x81) {
            continue;
        }
        if (compatible && (flags & 2) && (entry.header.flags & 2)) {
            compatible = 0;
        }
        if (((flags ^ entry.header.flags) & 7) == 0 && !compatible) {
            if (entry.header.length + length <= endpoint->capacity) {
                compatible = node;
            }
        } else if ((entry.word & 0xFFFF00FF) == 0x50020) {
            compatible = node;
            break;
        }
    }
    if (compatible) {
        result = dme_extend_queued_packet(endpoint, remote, flags, compatible, dataAddress, length);
        if (result) {
            return result;
        }
    } else {
        dme_make_packet_header(endpoint, remote, flags, &entry.header);
        entry.header.flags |= 0x40;
        entry.header.length = length;
        result = dme_queue_packet(endpoint, remote, &entry.header, dataAddress, length);
        if (result) {
            return result;
        }
        if (((RemoteSendState *)remote)->waitSequence == 0 && (flags & 4)) {
            ((RemoteSendState *)remote)->waitSequence = entry.header.sequence;
        }
    }
    if (flags & 1) {
        ((RemoteSendState *)remote)->orderedCount++;
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_endpoint_send\n"
    ".ent dme_endpoint_send\n"
    "dme_endpoint_send:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x70\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $18, 0x30($sp)\n"
    "	daddu $18, $4, $0\n"
    "	sd $17, 0x28($sp)\n"
    "	daddu $17, $5, $0\n"
    "	sd $19, 0x38($sp)\n"
    "	daddu $19, $0, $0\n"
    "	sd $20, 0x40($sp)\n"
    "	daddu $20, $8, $0\n"
    "	sd $21, 0x48($sp)\n"
    "	andi $21, $6, 0xFF\n"
    "	sd $22, 0x50($sp)\n"
    "	daddu $22, $7, $0\n"
    "	sd $16, 0x20($sp)\n"
    "	sd $23, 0x58($sp)\n"
    "	sd $fp, 0x60($sp)\n"
    "	beqz $18, .L00166744\n"
    "	sd $31, 0x68($sp)\n"
    "	beqz $17, .L00166744\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $4, 0x0($17)\n"
    "	addiu $3, $0, 0xC\n"
    "	bnel $4, $3, .L00166748\n"
    "	ld $16, 0x20($sp)\n"
    "	beqz $22, .L00166744\n"
    "	addiu $2, $0, 0x1\n"
    "	beql $20, $0, .L00166748\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $2, 0x58($18)\n"
    "	sltu $2, $2, $20\n"
    "	bnez $2, .L00166744\n"
    "	addiu $2, $0, 0x1\n"
    "	lui $23, (0xFFFF00FF >> 16)\n"
    "	jal dme_block_head\n"
    "	addiu $4, $17, 0x10\n"
    "	andi $fp, $21, 0x2\n"
    "	daddu $16, $2, $0\n"
    "	bnez $16, .L001665D8\n"
    "	ori $23, $23, (0xFFFF00FF & 0xFFFF)\n"
    "	b .L00166744\n"
    "	addiu $2, $0, 0xA\n"
    ".L001665D8:\n"
    "	addiu $2, $sp, 0x10\n"
    ".L001665DC:\n"
    "	daddu $4, $16, $0\n"
    "	jal dme_read_retry_state\n"
    "	daddu $5, $2, $0\n"
    "	bnel $2, $0, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	daddu $4, $16, $0\n"
    "	jal dme_read_queued_header\n"
    "	daddu $5, $sp, $0\n"
    "	bnez $2, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	lbu $2, 0x10($sp)\n"
    "	bnez $2, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	andi $2, $3, 0x81\n"
    "	bnel $2, $0, .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	beqz $19, .L00166634\n"
    "	lbu $4, 0x0($sp)\n"
    "	beqz $fp, .L00166634\n"
    "	andi $2, $4, 0x2\n"
    "	movn $19, $0, $2\n"
    ".L00166634:\n"
    "	xor $2, $21, $4\n"
    "	andi $2, $2, 0x7\n"
    "	bnez $2, .L00166670\n"
    "	lui $2, (0x50020 >> 16)\n"
    "	bnez $19, .L00166674\n"
    "	and $3, $3, $23\n"
    "	lhu $2, 0x2($sp)\n"
    "	lw $3, 0x58($18)\n"
    "	addu $2, $2, $20\n"
    "	sltu $3, $3, $2\n"
    "	beql $3, $0, .L00166680\n"
    "	daddu $19, $16, $0\n"
    "	b .L00166684\n"
    "	daddu $2, $0, $0\n"
    "	nop\n"
    ".L00166670:\n"
    "	and $3, $3, $23\n"
    ".L00166674:\n"
    "	ori $2, $2, (0x50020 & 0xFFFF)\n"
    "	beql $3, $2, .L00166698\n"
    "	daddu $19, $16, $0\n"
    ".L00166680:\n"
    "	daddu $2, $0, $0\n"
    ".L00166684:\n"
    "	bnel $16, $0, .L0016668C\n"
    "	lw $2, 0x4($16)\n"
    ".L0016668C:\n"
    "	daddu $16, $2, $0\n"
    "	bnel $16, $0, .L001665DC\n"
    "	addiu $2, $sp, 0x10\n"
    ".L00166698:\n"
    "	beqz $19, .L001666C8\n"
    "	daddu $4, $18, $0\n"
    "	daddu $7, $19, $0\n"
    "	daddu $8, $22, $0\n"
    "	daddu $9, $20, $0\n"
    "	daddu $5, $17, $0\n"
    "	jal dme_extend_queued_packet\n"
    "	daddu $6, $21, $0\n"
    "	beqz $2, .L00166724\n"
    "	ld $16, 0x20($sp)\n"
    "	b .L0016674C\n"
    "	ld $17, 0x28($sp)\n"
    ".L001666C8:\n"
    "	daddu $5, $17, $0\n"
    "	daddu $6, $21, $0\n"
    "	jal dme_make_packet_header\n"
    "	daddu $7, $sp, $0\n"
    "	daddu $4, $18, $0\n"
    "	lbu $2, 0x0($sp)\n"
    "	daddu $7, $22, $0\n"
    "	daddu $8, $20, $0\n"
    "	daddu $5, $17, $0\n"
    "	ori $2, $2, 0x40\n"
    "	daddu $6, $sp, $0\n"
    "	sb $2, 0x0($sp)\n"
    "	jal dme_queue_packet\n"
    "	sh $20, 0x2($sp)\n"
    "	bnez $2, .L00166748\n"
    "	ld $16, 0x20($sp)\n"
    "	lw $2, 0x58($17)\n"
    "	bnez $2, .L00166728\n"
    "	andi $2, $21, 0x1\n"
    "	andi $2, $21, 0x4\n"
    "	beqz $2, .L00166724\n"
    "	lw $2, 0x8($sp)\n"
    "	sw $2, 0x58($17)\n"
    ".L00166724:\n"
    "	andi $2, $21, 0x1\n"
    ".L00166728:\n"
    "	andi $2, $2, 0xFF\n"
    "	beqz $2, .L00166744\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x7C($17)\n"
    "	addiu $2, $2, 0x1\n"
    "	sw $2, 0x7C($17)\n"
    "	daddu $2, $0, $0\n"
    ".L00166744:\n"
    "	ld $16, 0x20($sp)\n"
    ".L00166748:\n"
    "	ld $17, 0x28($sp)\n"
    ".L0016674C:\n"
    "	ld $18, 0x30($sp)\n"
    "	ld $19, 0x38($sp)\n"
    "	ld $20, 0x40($sp)\n"
    "	ld $21, 0x48($sp)\n"
    "	ld $22, 0x50($sp)\n"
    "	ld $23, 0x58($sp)\n"
    "	ld $fp, 0x60($sp)\n"
    "	ld $31, 0x68($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x70\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_endpoint_send\n"
);
#endif
/* localdecomp:end dme_endpoint_send */
/* localdecomp:start dme_endpoint_send_to */
/* dme_endpoint_send_to: Send the supplied payload and size to an address and port with an
 * unsequenced header on the endpoint. Return zero or an argument or send error. */
s32 dme_endpoint_send_to(DmeEndpointState *endpoint, u32 address, s32 port, const void *data, u32 size)
{
    DmePacketHeader *header;
    u32 sent = 0;
    s32 result;

    if (endpoint == 0) {
        return 2;
    }
    if (address == 0) {
        return 1;
    }
    if (port == 0) {
        return 1;
    }
    if (data == 0) {
        return 1;
    }
    if (size == 0 || endpoint->capacity < size) {
        return 1;
    }
    header = (DmePacketHeader *)endpoint->buffer;
    header->flags = 0;
    header->length = size;
    header->channel = endpoint->slot.playerId;
    header->id = 0;
    header->sequence = 0;
    func_0011D380(endpoint->buffer + sizeof(DmePacketHeader), data, size);
    result = dme_socket_api->sendTo((DmeItem *)endpoint->handle, address, port, endpoint->buffer,
                                size + sizeof(DmePacketHeader), &sent);
    if (result != 0 || sent != size + sizeof(DmePacketHeader)) {
        return 0x10;
    }
    return 0;
}
/* localdecomp:end dme_endpoint_send_to */

extern s32 dme_peer_key_mode(void);
extern DmeBlock *dme_block_tail(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);
extern void *func_0011D380(void *, const void *, u32);
extern s32 dme_block_insert(DmeWriteCursor *, DmeBlock *, const void *, u32);
extern s32 dme_block_remove(DmeWriteCursor *, DmeBlock *);
extern void dme_make_packet_header(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);

/* localdecomp:start dme_endpoint_broadcast */
/* dme_endpoint_broadcast: Queue data of the specified size and flags for a shared send. Merge
 * into the endpoint's last packet when possible. Return zero if queued or disabled, otherwise
 * an error. */
s32 dme_endpoint_broadcast(DmeEndpointState *endpoint, u8 flags, const void *data, u32 size) {
    DmeBlock *entry;
    DmePacketHeader *header;
    DmePacketHeader *previous;

    if (!endpoint) {
        return 2;
    }
    if (!data || !size || size > endpoint->capacity) {
        return 1;
    }
    if (flags & 4) {
        return 1;
    }
    if (dme_peer_key_mode() != 2) {
        return 0;
    }
    if (!endpoint->queue.data) {
        return 0;
    }

    entry = dme_block_tail(&endpoint->queue);
    if (!entry) {
        return 10;
    }

    header = (DmePacketHeader *)endpoint->buffer;
    previous = (DmePacketHeader *)dme_block_payload((u8 *)entry);
    if (entry->size > 12 && previous->length + size <= endpoint->capacity) {
        func_0011D380(header, previous, entry->size);
        func_0011D380(endpoint->buffer + entry->size, data, size);
        header->length += size;
        header->flags |= flags | 0x40;
        if (dme_block_insert(&endpoint->queue, entry, endpoint->buffer, header->length + 12)) {
            return 10;
        }
        if (dme_block_remove(&endpoint->queue, entry)) {
            return 10;
        }
    } else {
        dme_make_packet_header(endpoint, 0, flags, header);
        func_0011D380(endpoint->buffer + 12, data, size);
        header->length = size;
        header->flags = flags | 0x40;
        if (dme_block_insert(&endpoint->queue, entry, endpoint->buffer, header->length + 12)) {
            return 10;
        }
    }
    return 0;
}
/* localdecomp:end dme_endpoint_broadcast */

/* localdecomp:start dme_endpoint_receive */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 19 diffs: only the registers of buffer and queue, which swap $s5/$s6 (pins on
 * either make it 47-147). The definition's parameter types differ from 164808.c's declaration,
 * which the extern above keeps. Retail's instructions, with symbol names. */
#if 0 /* C version (19 diffs) */

/* A record of the session's own queue: the length at 0xA and the data at 0x14. */
typedef struct {
    u8 pad00[0xA];
    u16 length;
    u8 pad0c[8];
    u8 data[1];
} UnassociatedPacket;

extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);
extern void *func_0011D380(void *, const void *, u32);
extern s32 dme_block_remove(DmeWriteCursor *, DmeBlock *);

/* dme_endpoint_receive: Copy up to the buffer size from a remote or the endpoint's unassociated
 * queue. Consume the packet and write the byte count. Return zero or an argument or state
 * error. */
s32 dme_endpoint_receive(DmeEndpointState *endpoint, DmeRemote *remote, void *buffer, u32 size, u32 *outSize) {
    DmeWriteCursor *queue;
    DmeBlock *node;
    DmePacketHeader *header;
    UnassociatedPacket *record;
    u32 length;
    u32 sequence;

    *outSize = 0;
    if (!endpoint) {
        return 1;
    }
    if (!buffer) {
        return 1;
    }
    if (!size) {
        return 1;
    }
    if (!remote) {
        queue = &endpoint->collection;
        node = dme_block_head(queue);
        if (node && node->size) {
            record = (UnassociatedPacket *)dme_block_payload((u8 *)node);
            length = record->length;
            if (length >= size) {
                length = size;
            }
            *outSize = length;
            func_0011D380(buffer, record->data, length);
        done:
            dme_block_remove(queue, node);
        }
        return 0;
    } else {
        queue = &remote->second;
        if (remote->state != 12) {
            return 4;
        }
        node = dme_block_head(queue);
        while (node) {
            if (node->size) {
                header = (DmePacketHeader *)dme_block_payload((u8 *)node);
                /* Reliable packets wait for the next sequence number. */
                if (header->flags & 4) {
                    if (header->sequence == remote->detail + 1 || remote->detail == 0) {
                        /* Skip the five-byte acknowledgement prefix before copying the payload. */
                        if (header->flags & 0x20) {
                            *outSize = header->length - 5 < size ? header->length - 5 : size;
                            func_0011D380(buffer, dme_block_payload((u8 *)node) + 0x11, *outSize);
                        } else {
                            *outSize = header->length < size ? header->length : size;
                            func_0011D380(buffer, dme_block_payload((u8 *)node) + 0xC, *outSize);
                        }
                        dme_block_remove(queue, node);
                        sequence = header->sequence;
                        remote->detail = sequence;
                        if (sequence == -1) {
                            remote->detail = 0;
                        }
                        goto done;
                    }
                } else {
                    if (header->flags & 0x20) {
                        *outSize = header->length - 5 < size ? header->length - 5 : size;
                        func_0011D380(buffer, dme_block_payload((u8 *)node) + 0x11, *outSize);
                    } else {
                        *outSize = header->length < size ? header->length : size;
                        func_0011D380(buffer, dme_block_payload((u8 *)node) + 0xC, *outSize);
                    }
                    dme_block_remove(queue, node);
                    goto done;
                }
            }
            node = node->next;
        }
        return 0;
    }
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_endpoint_receive\n"
    ".ent dme_endpoint_receive\n"
    "dme_endpoint_receive:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x40\n"
    "	addiu $2, $0, 0x1\n"
    "	sd $19, 0x18($sp)\n"
    "	daddu $19, $8, $0\n"
    "	sd $18, 0x10($sp)\n"
    "	daddu $18, $7, $0\n"
    "	sd $20, 0x20($sp)\n"
    "	daddu $20, $5, $0\n"
    "	sd $22, 0x30($sp)\n"
    "	daddu $22, $6, $0\n"
    "	sd $16, 0x0($sp)\n"
    "	sd $17, 0x8($sp)\n"
    "	sd $21, 0x28($sp)\n"
    "	sd $31, 0x38($sp)\n"
    "	beqz $4, .L00166C64\n"
    "	sw $0, 0x0($19)\n"
    "	beql $22, $0, .L00166C68\n"
    "	ld $16, 0x0($sp)\n"
    "	beql $18, $0, .L00166C68\n"
    "	ld $16, 0x0($sp)\n"
    "	bnel $20, $0, .L00166AF8\n"
    "	lw $4, 0x0($20)\n"
    "	addiu $21, $4, 0xC\n"
    "	jal dme_block_head\n"
    "	daddu $4, $21, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x0($16)\n"
    "	beql $2, $0, .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	jal dme_block_payload\n"
    "	daddu $4, $16, $0\n"
    "	daddu $4, $22, $0\n"
    "	lhu $6, 0xA($2)\n"
    "	addiu $5, $2, 0x14\n"
    "	sltu $2, $6, $18\n"
    "	movz $6, $18, $2\n"
    "	jal func_0011D380\n"
    "	sw $6, 0x0($19)\n"
    ".L00166AE0:\n"
    "	daddu $4, $21, $0\n"
    ".L00166AE4:\n"
    "	jal dme_block_remove\n"
    "	daddu $5, $16, $0\n"
    "	b .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	nop\n"
    ".L00166AF8:\n"
    "	addiu $3, $0, 0xC\n"
    "	addiu $21, $20, 0x28\n"
    "	bne $4, $3, .L00166C64\n"
    "	addiu $2, $0, 0x4\n"
    "	jal dme_block_head\n"
    "	daddu $4, $21, $0\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L00166C64\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x0($16)\n"
    ".L00166B20:\n"
    "	beql $2, $0, .L00166C58\n"
    "	lw $16, 0x4($16)\n"
    "	jal dme_block_payload\n"
    "	daddu $4, $16, $0\n"
    "	daddu $17, $2, $0\n"
    "	lbu $5, 0x0($17)\n"
    "	andi $2, $5, 0x4\n"
    "	beqz $2, .L00166BE8\n"
    "	andi $2, $5, 0x20\n"
    "	lw $4, 0x78($20)\n"
    "	lw $3, 0x8($17)\n"
    "	addiu $2, $4, 0x1\n"
    "	beq $3, $2, .L00166B64\n"
    "	andi $2, $5, 0x20\n"
    "	bnel $4, $0, .L00166C58\n"
    "	lw $16, 0x4($16)\n"
    "	andi $2, $5, 0x20\n"
    ".L00166B64:\n"
    "	beqz $2, .L00166BA0\n"
    "	daddu $4, $16, $0\n"
    "	lhu $2, 0x2($17)\n"
    "	addiu $2, $2, -0x5\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal dme_block_payload\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0x11\n"
    "	b .L00166BC8\n"
    "	daddu $4, $21, $0\n"
    "	nop\n"
    ".L00166BA0:\n"
    "	lhu $2, 0x2($17)\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal dme_block_payload\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0xC\n"
    "	daddu $4, $21, $0\n"
    ".L00166BC8:\n"
    "	jal dme_block_remove\n"
    "	daddu $5, $16, $0\n"
    "	lw $3, 0x8($17)\n"
    "	addiu $2, $0, -0x1\n"
    "	bne $3, $2, .L00166AE0\n"
    "	sw $3, 0x78($20)\n"
    "	b .L00166AE0\n"
    "	sw $0, 0x78($20)\n"
    ".L00166BE8:\n"
    "	beqz $2, .L00166C20\n"
    "	daddu $4, $16, $0\n"
    "	lhu $2, 0x2($17)\n"
    "	addiu $2, $2, -0x5\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal dme_block_payload\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0x11\n"
    "	b .L00166C48\n"
    "	daddu $4, $21, $0\n"
    ".L00166C20:\n"
    "	lhu $2, 0x2($17)\n"
    "	sltu $3, $2, $18\n"
    "	movz $2, $18, $3\n"
    "	jal dme_block_payload\n"
    "	sw $2, 0x0($19)\n"
    "	daddu $4, $22, $0\n"
    "	lw $6, 0x0($19)\n"
    "	jal func_0011D380\n"
    "	addiu $5, $2, 0xC\n"
    "	daddu $4, $21, $0\n"
    ".L00166C48:\n"
    "	jal dme_block_remove\n"
    "	daddu $5, $16, $0\n"
    "	b .L00166AE4\n"
    "	daddu $4, $21, $0\n"
    ".L00166C58:\n"
    "	bnel $16, $0, .L00166B20\n"
    "	lw $2, 0x0($16)\n"
    "	daddu $2, $0, $0\n"
    ".L00166C64:\n"
    "	ld $16, 0x0($sp)\n"
    ".L00166C68:\n"
    "	ld $17, 0x8($sp)\n"
    "	ld $18, 0x10($sp)\n"
    "	ld $19, 0x18($sp)\n"
    "	ld $20, 0x20($sp)\n"
    "	ld $21, 0x28($sp)\n"
    "	ld $22, 0x30($sp)\n"
    "	ld $31, 0x38($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x40\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_endpoint_receive\n"
);
#endif
/* localdecomp:end dme_endpoint_receive */
/* localdecomp:start dme_endpoint_peek */

typedef struct {
    u8 pad00[0xA];
    u16 length;
    u8 pad0C[8];
} DmeLongHeader;

extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);
extern void *func_0011D380(void *, const void *, u32);

/* dme_endpoint_peek: Copy up to capacity bytes into out and set outLength without removing the
 * packet. Read the endpoint queue for a null source or the next eligible packet from source.
 * Return zero even for an empty queue, 1 for invalid input or 4 for a disconnected source.
 * Retail uses ee-gcc 2.96 (@ee296 on 166A40.c's line). */
s32 dme_endpoint_peek(DmeEndpointState *endpoint, DmeRemote *source, u8 *out, u32 capacity, u32 *outLength)
{
    register DmeRemote *remote __asm__("$18") = source; /* FAKEMATCH: register pin */
    register u32 limit __asm__("$17") = capacity; /* FAKEMATCH: register pin */
    DmeBlock *block;
    DmePacketHeader *header;
    u8 *packet;
    u8 *data;
    u32 length;
    register u8 *destination __asm__("$4"); /* FAKEMATCH: register pin */

    *outLength = 0;
    if (endpoint == 0) {
        return 1;
    }
    if (out == 0) {
        return 1;
    }
    if (limit == 0) {
        return 1;
    }
    if (remote == 0) {
        block = dme_block_head(&endpoint->collection);
        if (block == 0 || block->size == 0) {
            return 0;
        }
        packet = dme_block_payload((u8 *)block);
        destination = out;
        data = packet + sizeof(DmeLongHeader);
        length = ((DmeLongHeader *)packet)->length;
        goto copy;
    } else {
        if (remote->state != 0xC) {
            return 4;
        }
        for (block = dme_block_head(&remote->second); block != 0; block = block->next) {
            if (block->size == 0) {
                continue;
            }
            header = (DmePacketHeader *)dme_block_payload((u8 *)block);
            if (!(header->flags & 4) || header->sequence == remote->detail + 1 || remote->detail == 0) {
                data = (u8 *)(header + 1);
                length = header->length;
                destination = out;
            copy:
                if (length >= limit) {
                    length = limit;
                }
                *outLength = length;
                func_0011D380(destination, data, length);
                return 0;
            }
        }
        return 0;
    }
}
/* localdecomp:end dme_endpoint_peek */

typedef struct {
    u8 pad00[0x6C];
    u32 autoAccept;
} EndpointAdmission;

/* localdecomp:start dme_endpoint_set_auto_accept */
/* dme_endpoint_set_auto_accept: Set the endpoint flag that accepts incoming connections without
 * waiting in state 7. Return one for a missing endpoint or zero. */
s32 dme_endpoint_set_auto_accept(EndpointAdmission *endpoint, u32 autoAccept) {
    if (!endpoint) {
        return 1;
    }
    endpoint->autoAccept = autoAccept;
    return 0;
}
/* localdecomp:end dme_endpoint_set_auto_accept */

extern DmeHandshakeApi *dme_client_api;
extern s32 dme_peer_key_mode(void);
extern s32 dme_queue_handshake(DmeEndpointState *, DmeRemote *, DmeHandshake *);
extern void dme_make_packet_header(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 dme_queue_packet(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

/* localdecomp:start dme_endpoint_accept */
/* dme_endpoint_accept: Accept an incoming remote in state 7 on the endpoint. Move to state 8
 * and queue the handshake reply. Return zero or a state or send error. */
s32 dme_endpoint_accept(DmeEndpointState *endpoint, DmeRemote *remote) {
    DmeHandshake handshake;
    DmePacketHeader packet;
    s32 status;

    if (endpoint == 0) {
        return 1;
    }
    if (remote == 0) {
        return 3;
    }
    if (remote->state != 7) {
        return 4;
    }

    remote->state = 8;
    if (dme_peer_key_mode() == 1) {
        dme_client_api->negative(-1, remote->handle, &handshake);
        status = dme_queue_handshake(endpoint, remote, &handshake);
    } else {
        dme_make_packet_header(endpoint, remote, 4, &packet);
        packet.flags |= 0x40;
        status = dme_queue_packet(endpoint, remote, &packet, 0, 0);
    }

    if (status != 0) {
        remote->state = 6;
        return 7;
    }
    return 0;
}
/* localdecomp:end dme_endpoint_accept */

extern s32 dme_send_remote_reset(DmeEndpointState *, DmeRemote *);

/* localdecomp:start dme_endpoint_reject */
/* dme_endpoint_reject: Reject a pending incoming remote on the endpoint. Enter state 4 and send
 * a close. Return zero or a state or argument error. */
s32 dme_endpoint_reject(DmeEndpointState *endpoint, DmeRemote *remote) {
    if (!endpoint) {
        return 1;
    }
    if (!remote) {
        return 3;
    }
    if (remote->state != 7) {
        return 4;
    }
    remote->state = 4;
    dme_send_remote_reset(endpoint, remote);
    return 0;
}
/* localdecomp:end dme_endpoint_reject */

extern s32 dme_endpoint_connect(DmeEndpointState *, RemoteTarget *, ConnectingRemote **);
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern s32 dme_read_queued_header(u8 *, PacketAddress *);
extern s32 dme_write_queued_header(u8 *, const PacketAddress *);

/* localdecomp:start dme_endpoint_add_peer */
/* dme_endpoint_add_peer: Connect the endpoint to the supplied target and clear the new remote
 * ID in both the output record and its first queued packet. Return zero or a transport error. */
s32 dme_endpoint_add_peer(void *endpoint, s32 target, DmeRemote **out) {
    DmeRemote *remote;
    DmeBlock *firstBlock;
    PacketAddress header;
    s32 result;

    *out = 0;
    if (!endpoint) {
        return 2;
    }

    result = dme_endpoint_connect(endpoint, target, out);
    if (result) {
        return result;
    }

    remote = *out;
    remote->value = 0;
    firstBlock = dme_block_head(&remote->first);
    if (!firstBlock) {
        remote->state = 6;
        return 10;
    }

    if (dme_read_queued_header((u8 *)firstBlock, &header)) {
        remote->state = 6;
        return 11;
    }

    header.id = 0;
    if (dme_write_queued_header((u8 *)firstBlock, &header)) {
        remote->state = 6;
        return 11;
    }

    return 0;
}
/* localdecomp:end dme_endpoint_add_peer */

/* localdecomp:start dme_endpoint_poll */
/* SocketApi (structs/mp_socket.h) as far as the slot at 0x5C, which 0015F840 fills with
   0015FAA8. Adding that slot to SocketApi changes the code gcc 2.96 gives 0014E418. */
typedef struct {
    u8 pad00[0x20];
    s32 (*sendTo)(DmeItem *socket, u32 address, s32 port, const void *data, u32 length, u32 *sent);
    u8 pad24[0x5C - 0x24];
    s32 (*update)(void);
} EndpointPollSockets;

extern EndpointPollSockets *dme_socket_api_00166FD8;
extern s32 dme_flush_remote(DmeEndpointState *, DmeRemote *);
extern s32 dme_timer_elapsed(DmeTime *timer, u32 *elapsed);
extern s32 dme_timer_reset(DmeTime *timer);
extern s32 dme_timer_start(DmeTime *timer);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_flush_broadcasts(DmeEndpointState *);
extern s32 dme_receive_datagrams(DmeEndpointState *);

/* dme_endpoint_poll: Send each remote's queued packets and a 12-byte keepalive after five idle
 * seconds in state 12. Flush the endpoint queue at its interval, update sockets and receive
 * datagrams. The time argument is unused. Return the first error or zero. */
s32 dme_endpoint_poll(DmeEndpointState *endpoint, u32 unusedTime) {
    DmePacketHeader header;
    u32 elapsed;
    u32 sent = 0;
    DmeRemote *remote;
    u32 index = 0;
    s32 result;

    if (endpoint == 0)
        return 2;
    remote = endpoint->entries;
    for (index = 0; index < endpoint->count; index++, remote++) {
        if (remote->state != 0) {
            result = dme_flush_remote(endpoint, remote);
            if (result != 0)
                return result;
        }
        if (remote->state == 12) {
            dme_timer_elapsed(&remote->timer, &elapsed);
            /* Send a header-only keep-alive after five idle seconds. */
            if (elapsed > 5000) {
                func_0011D534(&header, 0, sizeof(header));
                header.id = remote->value;
                header.channel = endpoint->slot.playerId;
                dme_socket_api_00166FD8->sendTo(endpoint->handle, remote->destination, remote->channel, &header,
                                   sizeof(header), &sent);
                dme_timer_reset(&remote->timer);
            }
        }
    }
    if (endpoint->queue.data != 0) {
        dme_timer_elapsed(&endpoint->timer, &elapsed);
        if (elapsed >= endpoint->interval) {
            result = dme_flush_broadcasts(endpoint);
            if (result != 0)
                return result;
            dme_timer_start(&endpoint->timer);
        }
    }
    dme_socket_api_00166FD8->update();
    return dme_receive_datagrams(endpoint);
}
/* localdecomp:end dme_endpoint_poll */
/* localdecomp:start dme_endpoint_update */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 86 diffs: cases 8 and 9 test the timeout the other way round (`beqz` to the
 * shared store where retail has `bnel` to the loop end) and case 12's shared store lacks retail's
 * reload of ctx->count, so everything after it is one word off. Retail's instructions, with symbol
 * names. */
#if 0 /* C version (86 diffs) */

extern s32 dme_timer_elapsed(DmeTime *timer, u32 *elapsed);
extern void *func_0011D534(void *, s32, u32);

/* What 00167150 calls of D_001A1DE0: the slot at 0x50, which lets a remote's handle go. */
typedef struct {
    u8 pad00[0x50];
    void (*release)(s32 handle, s32 client);
} EndpointClientRelease;

extern s32 dme_shared_discovery_started;
extern EndpointClientRelease *dme_client_api_00166FD8;
extern s32 net_update_discovery(DmeRequest *session);
extern void dme_block_pool_reset(DmeWriteCursor *);
extern void dme_block_pool_destroy(DmeWriteCursor *);
extern DmeBlock *dme_block_head(DmeWriteCursor *);
extern u8 *dme_block_payload(u8 *);

/* dme_endpoint_update: Advance discovery, pump the endpoint and turn remote state changes into
 * service callbacks. Return zero or a polling error. */
s32 dme_endpoint_update(void *context) {
    DmeEndpointState *endpoint = context;
    DmeRemote *remote;
    DmeBlock *node;
    DmePacketHeader *header;
    u32 elapsed;
    u32 index;
    u32 slot;
    s32 found;
    s32 result;
    s32 event;

    if (endpoint == 0) {
        return 2;
    }
    if (endpoint->request != 0) {
        net_update_discovery(endpoint->request);
    }
    if (endpoint->slot.index < 8) {
        if (dme_shared_discovery_started != 0) {
            return 0;
        }
    } else if (endpoint->active != 0) {
        return 0;
    }
    result = ((s32 (*)(DmeEndpointState *))dme_endpoint_poll)(endpoint);
    if (result != 0) {
        return result;
    }
    remote = endpoint->entries;
    for (index = 0; index < endpoint->count; index++, remote++) {
        switch (remote->state) {
        case 0:
            break;
        case 1:
            event = 7;
            goto notify;
        case 2:
            dme_block_pool_reset(&remote->first);
            event = 6;
            goto notify;
        case 3:
            event = 8;
            goto notify;
        /* Release both queues and recycle the slot after its timeout clock advances. */
        case 4:
            dme_timer_elapsed(&remote->timeout, &elapsed);
            found = 0;
            if (elapsed != 0) {
                for (slot = 0; slot < endpoint->count; slot++) {
                    if (remote == &endpoint->entries[slot] && remote->state != 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found && dme_client_api_00166FD8 != 0) {
                    dme_client_api_00166FD8->release(-1, remote->handle);
                }
                dme_block_pool_destroy(&remote->first);
                dme_block_pool_destroy(&remote->second);
                func_0011D534(remote, 0, sizeof(DmeRemote));
            }
            break;
        case 5:
            dme_timer_elapsed(&remote->timeout, &elapsed);
            if (elapsed > 30000) {
                goto timeout;
            }
            break;
        case 6:
            endpoint->callback(endpoint, (s32)remote, 9, remote->tag, endpoint->context);
            remote->state = 4;
            break;
        case 7:
            event = 2;
        notify:
            endpoint->callback(endpoint, (s32)remote, event, remote->tag, endpoint->context);
            break;
        case 8:
        case 9:
            dme_timer_elapsed(&remote->timeout, &elapsed);
            if (elapsed <= 30000) {
                break;
            }
            goto timeout;
        case 10:
            break;
        /* Handshake acknowledged. Enter the connected state and notify the service once. */
        case 11:
            remote->state = 12;
            event = 4;
            goto notify;
        /* Report send space and readable packets while the remote stays within the 30 second timeout. */
        case 12:
            dme_timer_elapsed(&remote->timeout, &elapsed);
            if (elapsed > 30000) {
            timeout:
                remote->state = 2;
                break;
            }
            if (endpoint->capacity + 32 < remote->first.size - remote->first.used) {
                endpoint->callback(endpoint, (s32)remote, 1, remote->tag, endpoint->context);
            }
            for (node = dme_block_head(&remote->second); node != 0; node = node->next) {
                if (node->size != 0) {
                    header = (DmePacketHeader *)dme_block_payload((u8 *)node);
                    event = 0;
                    if (!(header->flags & 4) || header->sequence == remote->detail + 1 || remote->detail == 0) {
                        goto notify;
                    }
                }
            }
            break;
        }
    }
    node = dme_block_head(&endpoint->collection);
    if (node != 0 && node->size != 0) {
        endpoint->callback(endpoint, 0, 0, 0, endpoint->context);
    }
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl dme_endpoint_update\n"
    ".ent dme_endpoint_update\n"
    "dme_endpoint_update:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x40\n"
    "	addiu $2, $0, 0x2\n"
    "	sd $18, 0x20($sp)\n"
    "	daddu $18, $4, $0\n"
    "	sd $16, 0x10($sp)\n"
    "	sd $17, 0x18($sp)\n"
    "	sd $19, 0x28($sp)\n"
    "	beqz $18, .L001674A8\n"
    "	sd $31, 0x30($sp)\n"
    "	lw $4, 0x8($18)\n"
    "	beql $4, $0, .L0016718C\n"
    "	lw $2, 0x7C($18)\n"
    "	jal net_update_discovery\n"
    "	nop\n"
    "	lw $2, 0x7C($18)\n"
    ".L0016718C:\n"
    "	sltiu $2, $2, 0x8\n"
    "	beql $2, $0, .L001671B0\n"
    "	lw $3, 0x70($18)\n"
    "	lui $2, %hi(dme_shared_discovery_started_short)\n"
    "	lw $3, %lo(dme_shared_discovery_started_short)($2)\n"
    "	beqz $3, .L001671B8\n"
    "	daddu $2, $0, $0\n"
    "	b .L001674AC\n"
    "	ld $16, 0x10($sp)\n"
    ".L001671B0:\n"
    "	bnez $3, .L001674A8\n"
    "	daddu $2, $0, $0\n"
    ".L001671B8:\n"
    "	jal dme_endpoint_poll\n"
    "	daddu $4, $18, $0\n"
    "	bnez $2, .L001674AC\n"
    "	ld $16, 0x10($sp)\n"
    "	lw $4, 0x4C($18)\n"
    "	daddu $19, $0, $0\n"
    "	beqz $4, .L0016746C\n"
    "	lw $17, 0x4($18)\n"
    ".L001671D8:\n"
    "	lw $3, 0x0($17)\n"
    "	sltiu $2, $3, 0xD\n"
    "	beql $2, $0, .L00167460\n"
    "	addiu $19, $19, 0x1\n"
    "	sll $2, $3, 2\n"
    "	lui $3, %hi(jtbl_001BBD90)\n"
    "	addu $3, $3, $2\n"
    "	lw $3, %lo(jtbl_001BBD90)($3)\n"
    "	jr $3\n"
    "	nop\n"
    "	b .L0016732C\n"
    "	addiu $6, $0, 0x7\n"
    "	jal dme_block_pool_reset\n"
    "	addiu $4, $17, 0x10\n"
    "	b .L0016732C\n"
    "	addiu $6, $0, 0x6\n"
    "	b .L0016732C\n"
    "	addiu $6, $0, 0x8\n"
    "	addiu $4, $17, 0x40\n"
    "	jal dme_timer_elapsed\n"
    "	daddu $5, $sp, $0\n"
    "	lw $2, 0x0($sp)\n"
    "	beqz $2, .L00167458\n"
    "	daddu $6, $0, $0\n"
    "	lw $4, 0x4C($18)\n"
    "	daddu $3, $0, $0\n"
    "	beqz $4, .L0016728C\n"
    "	daddu $5, $4, $0\n"
    "	lw $4, 0x4($18)\n"
    "	beql $17, $4, .L00167280\n"
    "	lw $2, 0x0($17)\n"
    "	addiu $3, $3, 0x1\n"
    ".L00167258:\n"
    "	sltu $2, $3, $5\n"
    "	beqz $2, .L0016728C\n"
    "	sll $2, $3, 5\n"
    "	addu $2, $2, $3\n"
    "	sll $2, $2, 2\n"
    "	addu $2, $4, $2\n"
    "	nop\n"
    "	.word 0x5622FFF8\n" /* bnel $17, $2, .L00167258 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    "	lw $2, 0x0($17)\n"
    ".L00167280:\n"
    "	.word 0x5040FFF5\n" /* beql $2, $0, .L00167258 -- raw so ee-as can't pad the short loop */
    "	addiu $3, $3, 0x1\n"
    "	addiu $6, $0, 0x1\n"
    ".L0016728C:\n"
    "	bnez $6, .L001672B0\n"
    "	lui $2, %hi(dme_client_api_short)\n"
    "	lw $2, %lo(dme_client_api_short)($2)\n"
    "	beqz $2, .L001672B0\n"
    "	nop\n"
    "	lw $2, 0x50($2)\n"
    "	addiu $4, $0, -0x1\n"
    "	jalr $2\n"
    "	lw $5, 0x80($17)\n"
    ".L001672B0:\n"
    "	jal dme_block_pool_destroy\n"
    "	addiu $4, $17, 0x10\n"
    "	jal dme_block_pool_destroy\n"
    "	addiu $4, $17, 0x28\n"
    "	daddu $4, $17, $0\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x84\n"
    "	b .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	addiu $4, $17, 0x40\n"
    "	jal dme_timer_elapsed\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	sltiu $3, $3, 0x7531\n"
    "	bnel $3, $0, .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	b .L001673A8\n"
    "	addiu $2, $0, 0x2\n"
    "	nop\n"
    "	lw $3, 0x80($18)\n"
    "	daddu $4, $18, $0\n"
    "	lw $7, 0x4($17)\n"
    "	daddu $5, $17, $0\n"
    "	lw $8, 0x84($18)\n"
    "	jalr $3\n"
    "	addiu $6, $0, 0x9\n"
    "	addiu $2, $0, 0x4\n"
    "	b .L00167458\n"
    "	sw $2, 0x0($17)\n"
    "	addiu $6, $0, 0x2\n"
    ".L0016732C:\n"
    "	lw $2, 0x80($18)\n"
    ".L00167330:\n"
    "	daddu $4, $18, $0\n"
    "	lw $7, 0x4($17)\n"
    "	daddu $5, $17, $0\n"
    "	jalr $2\n"
    "	lw $8, 0x84($18)\n"
    "	b .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	nop\n"
    "	addiu $4, $17, 0x40\n"
    "	jal dme_timer_elapsed\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	sltiu $3, $3, 0x7531\n"
    "	bnel $3, $0, .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	b .L001673A8\n"
    "	addiu $2, $0, 0x2\n"
    "	nop\n"
    "	addiu $2, $0, 0xC\n"
    "	addiu $6, $0, 0x4\n"
    "	b .L0016732C\n"
    "	sw $2, 0x0($17)\n"
    "	addiu $4, $17, 0x40\n"
    "	jal dme_timer_elapsed\n"
    "	daddu $5, $sp, $0\n"
    "	lw $3, 0x0($sp)\n"
    "	sltiu $3, $3, 0x7531\n"
    "	bnel $3, $0, .L001673B8\n"
    "	lw $2, 0x58($18)\n"
    "	addiu $2, $0, 0x2\n"
    ".L001673A8:\n"
    "	lw $4, 0x4C($18)\n"
    "	b .L0016745C\n"
    "	sw $2, 0x0($17)\n"
    "	nop\n"
    ".L001673B8:\n"
    "	lw $3, 0x18($17)\n"
    "	lw $4, 0x1C($17)\n"
    "	addiu $2, $2, 0x20\n"
    "	subu $3, $3, $4\n"
    "	sltu $2, $2, $3\n"
    "	beqz $2, .L001673EC\n"
    "	daddu $5, $17, $0\n"
    "	lw $2, 0x80($18)\n"
    "	daddu $4, $18, $0\n"
    "	lw $7, 0x4($17)\n"
    "	lw $8, 0x84($18)\n"
    "	jalr $2\n"
    "	addiu $6, $0, 0x1\n"
    ".L001673EC:\n"
    "	jal dme_block_head\n"
    "	addiu $4, $17, 0x28\n"
    "	daddu $16, $2, $0\n"
    "	beql $16, $0, .L0016745C\n"
    "	lw $4, 0x4C($18)\n"
    "	lw $2, 0x0($16)\n"
    "	nop\n"
    ".L00167408:\n"
    "	beql $2, $0, .L00167450\n"
    "	lw $16, 0x4($16)\n"
    "	jal dme_block_payload\n"
    "	daddu $4, $16, $0\n"
    "	daddu $3, $2, $0\n"
    "	lbu $2, 0x0($3)\n"
    "	andi $2, $2, 0x4\n"
    "	beqz $2, .L0016732C\n"
    "	daddu $6, $0, $0\n"
    "	lw $4, 0x78($17)\n"
    "	lw $3, 0x8($3)\n"
    "	addiu $2, $4, 0x1\n"
    "	beql $3, $2, .L00167330\n"
    "	lw $2, 0x80($18)\n"
    "	bnel $4, $0, .L00167450\n"
    "	lw $16, 0x4($16)\n"
    "	b .L00167330\n"
    "	lw $2, 0x80($18)\n"
    ".L00167450:\n"
    "	bnel $16, $0, .L00167408\n"
    "	lw $2, 0x0($16)\n"
    ".L00167458:\n"
    "	lw $4, 0x4C($18)\n"
    ".L0016745C:\n"
    "	addiu $19, $19, 0x1\n"
    ".L00167460:\n"
    "	sltu $2, $19, $4\n"
    "	bnez $2, .L001671D8\n"
    "	addiu $17, $17, 0x84\n"
    ".L0016746C:\n"
    "	jal dme_block_head\n"
    "	addiu $4, $18, 0xC\n"
    "	daddu $16, $2, $0\n"
    "	beqz $16, .L001674A8\n"
    "	daddu $2, $0, $0\n"
    "	lw $2, 0x0($16)\n"
    "	beqz $2, .L001674A4\n"
    "	daddu $4, $18, $0\n"
    "	lw $2, 0x80($18)\n"
    "	lw $8, 0x84($4)\n"
    "	daddu $5, $0, $0\n"
    "	daddu $6, $0, $0\n"
    "	jalr $2\n"
    "	daddu $7, $0, $0\n"
    ".L001674A4:\n"
    "	daddu $2, $0, $0\n"
    ".L001674A8:\n"
    "	ld $16, 0x10($sp)\n"
    ".L001674AC:\n"
    "	ld $17, 0x18($sp)\n"
    "	ld $18, 0x20($sp)\n"
    "	ld $19, 0x28($sp)\n"
    "	ld $31, 0x30($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x40\n"
    "	nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end dme_endpoint_update\n"
);
#endif
/* localdecomp:end dme_endpoint_update */
