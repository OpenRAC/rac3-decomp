#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void dme_peer_local_state(DmeService *, s32 *, s32 *);
extern s32 dme_peer_take_slot(DmeService *ctx);
extern s32 dme_peer_drain_messages(DmeService *);
extern s32 dme_peer_finish_join(DmeService *);
extern s32 dme_peer_send_keep_alive(DmeService *);
extern s32 dme_peer_find_remote(DmeService *, DmeRemote *);
extern s32 dme_peer_build_hello();
extern s32 dme_peer_send_player_id(DmeService *svc, u32 index);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad_00[0x44];
    u32 address;
    u8 pad_48[4];
    u32 port;
} PeerEndpointKey;
extern s32 dme_peer_get_endpoint(DmeService *, u32, s32, u32 *, u32 *);

/* localdecomp:start dme_peer_find_endpoint */
/* dme_peer_find_endpoint: Write the service index matching the key's address and port or -2 if
 * absent. Return zero or 2 for a null service. */
s32 dme_peer_find_endpoint(DmeService *service, const PeerEndpointKey *key, s32 *index) {
    u32 address, port;
    u32 peerIndex;

    *index = -2;
    if (!service) {
        return 2;
    }

    peerIndex = 0;
    while (peerIndex < service->count) {
        s32 found = 0;
        dme_peer_get_endpoint(service, peerIndex, 0, &address, &port);
        /* The second lookup overwrites the first pair before comparison. */
        dme_peer_get_endpoint(service, peerIndex, 1, &address, &port);
        if (address == key->address && port == key->port)
            found = 1;
        if (found) {
            *index = peerIndex;
            return 0;
        }
        ++peerIndex;
    }
    return 0;
}
/* localdecomp:end dme_peer_find_endpoint */

/* localdecomp:start dme_peer_find_remote */
/* dme_peer_find_remote: Return the service index whose primary or secondary route owns the
 * remote, or -2 if absent. */
s32 dme_peer_find_remote(DmeService *service, DmeRemote *remote)
{
    u32 index;
    DmePeerRef *ref;

    for (index = 0; index < service->count; index++) {
        ref = &service->entries[index];
        if (remote == ref->first) {
            return index;
        }
        if (remote == ref->second) {
            return index;
        }
    }
    return -2;
}
/* localdecomp:end dme_peer_find_remote */

/* localdecomp:start dme_peer_local_state */
/* dme_peer_local_state: Scan the service backwards for a local slot in states 5 through 7.
 * Write its type and index or the defaults 0 and -2. */
void dme_peer_local_state(DmeService *service, s32 *outType, s32 *outIndex) {
    s32 index;
    s32 type;

    *outType = 0;
    *outIndex = -2;
    type = 0;
    index = service->count;
    while (index-- > 0) {
        type = service->entries[index].type;
        if ((u32)type - 5U < 3U)
            break;
    }
    if (index >= 0) {
        *outType = type;
        *outIndex = index;
    }
}
/* localdecomp:end dme_peer_local_state */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start dme_peer_take_slot */
/* dme_peer_take_slot: Clear the first unused entry in the service and return its index, or -2
 * if no slot is available. */
s32 dme_peer_take_slot(DmeService *service) {
    DmePeerRef *entry;
    u32 index;

    if (service == 0) {
        return -2;
    }

    entry = service->entries;
    for (index = 0; index < service->count; index++, entry++) {
        if (entry->type == 0) {
            func_0011D534(entry, 0, sizeof(DmePeerRef));
            entry->first = 0;
            entry->second = 0;
            return index;
        }
    }
    return -2;
}
/* localdecomp:end dme_peer_take_slot */

/* The keep-alive fields of a DmeService (inside its padding): how many have
 * been sent at 0x194, the timer at 0x198 and whether they are on at 0x1A8. */
typedef struct {
    u8 pad000[0x194];
    u32 keepAlives;
    DmeTime keepAliveTimer;
    u8 pad1a0[8];
    s32 keepAliveEnabled;
} DmeServiceKeepAlive;

typedef struct {
    u32 magic;
    u32 type;
} DmeKeepAliveMessage;

/* A DmeService with its receive buffer and the two receive callbacks in its
 * padding. */
typedef struct {
    DmeSlot slots[32];
    DmeEndpointState *context;
    DmePeerRef *entries;
    u32 count;
    u32 bufferSize;
    u32 *buffer;
    u8 pad194[0xC];
    s32 pending;
    u8 pad1a4[0x18];
    void (*onRaw)(u32 index, u32 *data, u32 length);
    void (*onUnknown)(u32 address, u32 port, u32 *data, u32 length);
} DmeServiceReceive;

/* The host-change callbacks of a DmeService (0x1AC and 0x1B8, inside its
 * padding). */
typedef struct {
    u8 pad000[0x1AC];
    void (*onHostChange)(s32 host, u32 count, s32 unused);
    u8 pad1b0[8];
    void (*onPeerReady)(u32 index, s32 unused);
} DmeServiceHost;

/* The flag at 0x24 of a DmePeerRef (inside its padding). */
typedef struct {
    u8 pad00[0x24];
    s32 notify;
} DmePeerNotify;

extern s32 dme_peer_handle_control(DmeService *, u32, u32);
extern s32 dme_peer_send_route(DmeService *, DmePeerRef *, u8, s32, s32);
extern s32 dme_endpoint_remote_address(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern s32 dme_endpoint_receive(void *, void *, u32 *, u32, u32 *);
extern s32 dme_timer_start(DmeTime *);
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 dme_endpoint_broadcast(DmeEndpointState *ctx, u8 flags, const void *data, u32 size);

/* localdecomp:start dme_peer_build_hello */
/* The hello a DmeService sends a peer: both addresses (and ports) of `peer`, whether it is
   this machine, then 0x40 bytes the client API fills in. */
typedef struct {
    u32 magic;
    u32 type;
    u32 address[2];
    u16 port[2];
    s16 peer;
    u8 local;
    u8 pad17;
    u8 data[0x40];
} DmeHelloMessage;

/* The client API entry at 0x1C (inside the padding of ClientApi). */
typedef struct {
    u8 pad00[0x1C];
    void (*fillHello)(s32 index, s32 peer, void *data);
} DmeHelloApi;

extern DmeHelloApi *dme_client_api;
extern void dme_peer_local_state(DmeService *, s32 *, s32 *);
extern void *func_0011D534(void *, s32, u32);
extern s32 dme_peer_get_address(DmeService *, s32, u32 *, s32 *);
extern s32 dme_peer_get_endpoint(DmeService *, u32, s32, u32 *, u32 *);

/* dme_peer_build_hello: Fill a type 0 hello for peer with both routes and client data from the
 * service. Return zero or the address lookup error. Retail retains a final status check even
 * though both branches have already returned on error. */
s32 dme_peer_build_hello(DmeService *service, s32 peer, DmeHelloMessage *hello) {
    s32 localType = 0;
    s32 localIndex = -2;
    u32 primaryAddress;
    s32 primaryPort;
    u32 secondaryAddress;
    s32 secondaryPort;
    s32 status;

    dme_peer_local_state(service, &localType, &localIndex);
    func_0011D534(hello, 0, sizeof(*hello));
    hello->magic = 0xEFF0CDAB;
    hello->type = 0;
    hello->peer = peer;
    if (peer == localIndex) {
        hello->local = 1;
        status = dme_peer_get_address(service, 0, &primaryAddress, &primaryPort);
        if (status != 0) {
            return status;
        }
        status = dme_peer_get_address(service, 1, &secondaryAddress, &secondaryPort);
        if (status != 0) {
            return status;
        }
    } else {
        status = dme_peer_get_endpoint(service, peer, 0, &primaryAddress, &primaryPort);
        if (status != 0) {
            return status;
        }
        status = dme_peer_get_endpoint(service, peer, 1, &secondaryAddress, &secondaryPort);
        if (status != 0) {
            return status;
        }
    }
    hello->address[0] = primaryAddress;
    hello->address[1] = secondaryAddress;
    hello->port[0] = primaryPort;
    hello->port[1] = secondaryPort;
    if (dme_client_api != 0) {
        dme_client_api->fillHello(-1, peer, hello->data);
    } else if (status != 0) {
        return status;
    }
    return 0;
}
/* localdecomp:end dme_peer_build_hello */
/* localdecomp:start dme_peer_drain_messages */
/* dme_peer_drain_messages: Drain ready peers and unassociated packets for the service. Deliver
 * payloads to callbacks and dispatch control messages. Return zero or the first error. */
s32 dme_peer_drain_messages(DmeService *service)
{
    DmeServiceReceive *rx = (DmeServiceReceive *)service;
    DmePeerRef *peer;
    DmeRemote *remote;
    u32 length;
    u32 address;
    u32 port;
    u32 *data;
    u32 index;
    s32 received;
    s32 routesLeft;
    s32 result;

    peer = service->entries;
    for (index = 0; index < service->count; index++, peer++) {
        while (peer->ready != 0) {
            received = 0;
            remote = peer->first;
            for (routesLeft = 2; routesLeft != 0; routesLeft--) {
                if (remote != 0 &&
                    dme_endpoint_receive(service->context, remote, rx->buffer, rx->bufferSize, &length) == 0 &&
                    length != 0) {
                    data = rx->buffer;
                    /* The control signature is followed by a message type word. */
                    if (data[0] != 0xEFF0CDAB) {
                        rx->onRaw(index, data, length);
                    } else {
                        result = dme_peer_handle_control(service, index, data[1]);
                        if (result != 0) {
                            return result;
                        }
                    }
                    received = 1;
                }
                remote = peer->second;
            }
            if (!received) {
                peer->ready = 0;
            }
        }
    }
    while (rx->pending != 0) {
        if (dme_endpoint_remote_address(service->context, 0, &address, &port) != 0) {
            return 7;
        }
        if (dme_endpoint_receive(service->context, 0, rx->buffer, rx->bufferSize, &length) != 0) {
            rx->pending = 0;
        } else if (length != 0) {
            rx->onUnknown(address, port, rx->buffer, length);
        } else {
            rx->pending = 0;
        }
    }
    return 0;
}
/* localdecomp:end dme_peer_drain_messages */
/* localdecomp:start dme_peer_handle_control */

/* A DmeService message: the hello (type 0, see func_00164808) or a single value (types 2
   and 3). */
typedef struct {
    u32 magic;
    u32 type;
    u32 address[2];
    u16 port[2];
    u16 peer;
    u8 local;
    u8 lastHello;
    u8 data[0x40];
} PeerControlMessage;

/* The words a DmePeerRef keeps at 0x1C, 0x20 and 0x24 (inside its padding). */
typedef struct {
    DmePeerType type;
    DmeRemote *first;
    DmeRemote *second;
    u8 pad0c[0x10];
    u32 playerId;
    s32 keepAliveReceived;
    s32 notify;
    u8 pad28[8];
    s32 client;
} PeerControlEntry;

/* The fields of a DmeService this handler reads. */
typedef struct {
    u8 pad000[0x180];
    DmeEndpointState *context;
    PeerControlEntry *entries;
    u32 count;
    u8 pad18c[4];
    PeerControlMessage *buffer;
    u8 pad194[0x1B8 - 0x194];
    void (*onPeerReady)(u32 index, s32 unused);
    u8 pad1bc[0x1C8 - 0x1BC];
    void (*onPlayerId)(u32 index, u32 value);
} PeerControlService;

/* The client API entries used here (see ClientApi, PeerKeyApi). */
typedef struct {
    s32 (*getHandle)(s32);
    s32 (*getClient)(s32, s32);
    u8 pad08[0x10];
    void (*setKey)(s32, s32, u8 *);
    u8 pad1c[0x10];
    void (*setLocalKey)(s32, s32, u8 *);
    u8 pad30[0x14];
    void (*join)(s32, s32, s32, s32);
    u8 pad48[8];
    void (*leave)(s32, s32);
    void (*makeKey)(u8 *);
    void (*reset)(s32, s32);
} DmeMessageApi;

typedef struct {
    u32 address;
    u32 port;
    u32 index;
} PeerControlTarget;

extern s32 dme_peer_match_pending(); /* PeerJoinAddresses * and DmePeerRef * in 165600.c */
extern s32 dme_endpoint_connect();
extern s32 dme_endpoint_add_peer();
extern void dme_remote_set_peer_index();
extern s32 dme_peer_remove(DmeService *, DmeRemote *, s32);

/* dme_peer_handle_control: Handle a control message of the supplied type in the service receive
 * buffer. Use the sender index for notifications. Return zero or a slot or transport error. */
s32 dme_peer_handle_control(DmeService *service, u32 sender, u32 messageType) {
    register DmeService *activeService __asm__("$18") = service; /* FAKEMATCH: register pin */
    PeerControlEntry *entry;
    PeerControlMessage *message = ((PeerControlService *)activeService)->buffer;
    PeerControlTarget target;
    u8 localKey[0x40];
    s32 localType;
    s32 localIndex;
    PeerControlEntry *initialEntry;
    DmeRemote **slot;
    s32 routesLeft;
    s32 result;

    if (messageType == 0) {
        u32 count = ((PeerControlService *)activeService)->count;
        localType = 0;
        localIndex = -2;
        target.index = message->peer;
        if (target.index >= count) {
            return 0xE;
        }
        entry = &((PeerControlService *)activeService)->entries[target.index];
        dme_peer_local_state(activeService, &localType, &localIndex);
        if (localType == 0 || localType == 5) {
            /* Move the initial host connection from slot zero to its announced index. */
            if (message->local && target.index != 0) {
                *entry = *((PeerControlService *)activeService)->entries;
                initialEntry = ((PeerControlService *)activeService)->entries;
                func_0011D534(initialEntry, 0, sizeof(*initialEntry));
                initialEntry->first = 0;
                initialEntry->second = 0;
                if (dme_client_api != 0) {
                    ((DmeMessageApi *)dme_client_api)->join(-1, 0, -1, target.index);
                    ((DmeMessageApi *)dme_client_api)->leave(-1, 0);
                    entry->client = ((DmeMessageApi *)dme_client_api)->getClient(((DmeMessageApi *)dme_client_api)->getHandle(-1), target.index);
                }
                if (entry->first != 0) {
                    dme_remote_set_peer_index(entry->first, target.index);
                }
                if (entry->second != 0) {
                    dme_remote_set_peer_index(entry->second, target.index);
                }
                return 0;
            }
            /* The final hello assigns this machine's index and starts state 5. */
            if (localType == 0 && message->lastHello) {
                if (dme_client_api != 0) {
                    ((DmeMessageApi *)dme_client_api)->reset(-1, target.index);
                }
                entry->type = 5;
                return 0;
            }
            if (dme_client_api != 0) {
                ((DmeMessageApi *)dme_client_api)->setKey(-1, target.index, message->data);
                entry->client = ((DmeMessageApi *)dme_client_api)->getClient(((DmeMessageApi *)dme_client_api)->getHandle(-1), target.index);
                ((DmeMessageApi *)dme_client_api)->makeKey(localKey);
                ((DmeMessageApi *)dme_client_api)->setLocalKey(-1, target.index, localKey);
            }
            if (dme_peer_match_pending(activeService, message, entry) != 0) {
                return 0;
            }
            target.address = message->address[0];
            routesLeft = 2;
            target.port = message->port[0];
            slot = &entry->first;
            for (; routesLeft != 0; routesLeft--) {
                if (target.address != 0 && target.port != 0) {
                    if (localType == 0) {
                        result = dme_endpoint_connect(((PeerControlService *)activeService)->context, &target, slot);
                    } else {
                        result = dme_endpoint_add_peer(((PeerControlService *)activeService)->context, &target, slot);
                    }
                    if (result != 0x15) {
                        if (result != 0) {
                            return 7;
                        }
                        entry->type = DME_PEER_ADDED;
                    }
                }
                target.address = message->address[1];
                target.port = message->port[1];
                slot = &entry->second;
            }
        } else if (localType == 6) {
            if (dme_client_api != 0) {
                ((DmeMessageApi *)dme_client_api)->setKey(-1, target.index, message->data);
                entry->client = ((DmeMessageApi *)dme_client_api)->getClient(((DmeMessageApi *)dme_client_api)->getHandle(-1), target.index);
                ((DmeMessageApi *)dme_client_api)->makeKey(localKey);
                ((DmeMessageApi *)dme_client_api)->setLocalKey(-1, target.index, localKey);
            }
            if (dme_peer_match_pending(activeService, message, entry) != 0) {
                return 0;
            }
            target.address = message->address[0];
            routesLeft = 2;
            target.port = message->port[0];
            slot = &entry->first;
            for (; routesLeft != 0; routesLeft--) {
                if (target.address != 0 && target.port != 0) {
                    result = dme_endpoint_add_peer(((PeerControlService *)activeService)->context, &target, slot);
                    if (result != 0x15) {
                        if (result != 0) {
                            return 7;
                        }
                        entry->type = DME_PEER_ADDED;
                    }
                }
                target.address = message->address[1];
                target.port = message->port[1];
                slot = &entry->second;
            }
        }
    /* The remaining types signal ready, player ID, departure and keep-alive. */
    } else if (messageType == 1) {
        s32 currentType = 0;
        s32 currentIndex = -2;

        dme_peer_local_state(activeService, &currentType, &currentIndex);
        if ((u32)(currentType - 6) < 2) {
            ((PeerControlService *)activeService)->onPeerReady(sender, 0);
            return 0;
        }
        ((PeerControlService *)activeService)->entries[sender].notify = 1;
    } else if (messageType == 2) {
        ((PeerControlService *)activeService)->entries[sender].playerId = message->address[0];
        ((PeerControlService *)activeService)->onPlayerId(sender, message->address[0]);
    } else if (messageType == 3) {
        DmeRemote *remote;

        if ((remote = ((PeerControlService *)activeService)->entries[message->address[0]].first) != 0 ||
            (remote = ((PeerControlService *)activeService)->entries[message->address[0]].second) != 0) {
            dme_peer_remove(activeService, remote, 0x10);
        }
    } else if (messageType == 4) {
        ((PeerControlService *)activeService)->entries[sender].keepAliveReceived = 1;
    }
    return 0;
}
/* localdecomp:end dme_peer_handle_control */
/* localdecomp:start dme_peer_finish_join */
/* dme_peer_finish_join: Move the local slot from joining to active when all service routes
 * settle. Announce readiness and deliver deferred notifications. Return zero or a callback or
 * send error. */
s32 dme_peer_finish_join(DmeService *service)
{
    DmeKeepAliveMessage message;
    DmePeerRef *peer;
    u32 index;
    s32 localType;
    s32 localIndex;
    u32 joining;
    u32 ready;
    s32 result;

    localType = 0;
    localIndex = -2;
    ready = 0;
    joining = 0;
    for (index = 0; index < service->count; index++) {
        switch (service->entries[index].type) {
        case 1:
        case 2:
            joining++;
            break;
        case 3:
        case 4:
            ready++;
            break;
        case 5:
            localType = 5;
            localIndex = index;
            break;
        case 0:
        case 6:
        case 7:
            break;
        }
    }
    if (localType != 5 || joining != 0 || ready == 0) {
        return 0;
    }
    service->entries[localIndex].type = 6;
    if (((DmeServiceHost *)service)->onHostChange == 0) {
        return 11;
    }
    ((DmeServiceHost *)service)->onHostChange(localIndex, ready + 1, 0);
    peer = service->entries;
    for (index = 0; index < service->count; index++, peer++) {
        if (peer->type == 3 || peer->type == 4) {
            message.magic = 0xEFF0CDAB;
            message.type = 1;
            result = dme_peer_send_route(service, peer, 7, (s32)&message, sizeof(message));
            if (result != 0) {
                return result;
            }
            if (((DmePeerNotify *)peer)->notify != 0) {
                ((DmePeerNotify *)peer)->notify = 0;
                ((DmeServiceHost *)service)->onPeerReady(index, 0);
            }
        }
    }
    return 0;
}
/* localdecomp:end dme_peer_finish_join */
/* localdecomp:start dme_peer_send_keep_alive */
/* dme_peer_send_keep_alive: Queue a type 4 keep-alive for the service after each 500 ms
 * interval, up to ten times when enabled. Return zero. */
s32 dme_peer_send_keep_alive(DmeService *service)
{
    DmeServiceKeepAlive *alive = (DmeServiceKeepAlive *)service;
    DmeKeepAliveMessage message;
    u32 elapsed;

    if (alive->keepAliveEnabled != 0 && alive->keepAlives < 10) {
        dme_timer_elapsed(&alive->keepAliveTimer, &elapsed);
        if (elapsed > 500) {
            message.magic = 0xEFF0CDAB;
            message.type = 4;
            dme_endpoint_broadcast(service->context, 0, &message, sizeof(message));
            alive->keepAlives++;
            dme_timer_start(&alive->keepAliveTimer);
        }
    }
    return 0;
}
/* localdecomp:end dme_peer_send_keep_alive */

extern s32 dme_endpoint_send(DmeEndpointState *, DmeRemote *, u8, s32, s32);

/* localdecomp:start dme_peer_send_route */
/* dme_peer_send_route: Send the payload address, size and flags via the peer's enabled primary
 * route or its secondary route. Return zero, 6 for no route or 7 for a send error. */
s32 dme_peer_send_route(DmeService *service, DmePeerRef *peer, u8 flags, s32 dataAddress, s32 size) {
    if (peer->first && peer->primaryEnabled) {
        if (dme_endpoint_send(service->context, peer->first, flags, dataAddress, size)) {
            return 7;
        }
    } else if (peer->second && peer->secondaryEnabled) {
        if (dme_endpoint_send(service->context, peer->second, flags, dataAddress, size)) {
            return 7;
        }
    } else {
        return 6;
    }
    return 0;
}
/* localdecomp:end dme_peer_send_route */

/* The word at 0x1A4 of a DmeService (inside its padding): this player's id. */
typedef struct {
    u8 pad000[0x1A4];
    u32 playerId;
} DmeServiceId;

typedef struct {
    u32 magic;
    u32 type;
    u32 playerId;
} DmePlayerIdMessage;

extern s32 dme_peer_send_route(DmeService *, DmePeerRef *, u8, s32, s32);

/* localdecomp:start dme_peer_send_player_id */
/* dme_peer_send_player_id: Send the service's current player ID to the indexed peer as control
 * type 2. Return 8 for a bad index or the route status. */
s32 dme_peer_send_player_id(DmeService *service, u32 index)
{
    DmePlayerIdMessage message;

    if (index >= service->count) {
        return 8;
    }
    message.magic = 0xEFF0CDAB;
    message.type = 2;
    message.playerId = ((DmeServiceId *)service)->playerId;
    return dme_peer_send_route(service, &service->entries[index], 7, &message, sizeof(message));
}
/* localdecomp:end dme_peer_send_player_id */
/* localdecomp:start dme_peer_remove */
typedef struct {
    u8 pad000[0x1AC];
    void (*onError)(s32, s32, s32);
    u8 pad1B0[4];
    void (*onHostChange)(s32, s32);
    void (*onLeave)(s32, s32);
} PeerDepartureCallbacks;

extern s32 dme_peer_find_remote(DmeService *, DmeRemote *);
extern void dme_endpoint_close_remote(DmeEndpointState *, DmeRemote *);
extern void dme_peer_local_state(DmeService *, s32 *, s32 *);
extern void dme_peer_disconnect_all(DmeService *);
extern s32 dme_peer_select_host(DmeService *, s32 *);
extern s32 dme_peer_announce_departure(DmeService *, u32, u32);
extern void *func_0011D534(void *, s32, u32);
/* dme_peer_remove: Drop the remote's routes and notify the service of the departure and any
 * host change. Return 6 if joining failed or zero otherwise. The reason is unused. */
s32 dme_peer_remove(DmeService *service, DmeRemote *remote, s32 unused)
{
    s32 index = -2;
    s32 localType = 0;
    s32 localIndex = -2;
    s32 newHost = -2;
    DmePeerRef *ref;
    PeerDepartureCallbacks *callbacks = (PeerDepartureCallbacks *)service;

    index = dme_peer_find_remote(service, remote);
    if (index == -2) {
        dme_endpoint_close_remote(service->context, remote);
        dme_peer_local_state(service, &localType, &localIndex);
        if (localType == 5 || localType == 0) {
            dme_peer_disconnect_all(service);
            if (callbacks->onError != 0) {
                callbacks->onError(-2, 0, 6);
            }
            return 6;
        }
        return 0;
    }
    ref = &service->entries[index];
    dme_peer_local_state(service, &localType, &localIndex);
    if (localType == 5 || localType == 0) {
        dme_peer_disconnect_all(service);
        if (callbacks->onError != 0) {
            callbacks->onError(-2, 0, 6);
        }
        return 6;
    }
    if (ref->first != 0) {
        dme_endpoint_close_remote(service->context, ref->first);
    }
    if (ref->second != 0) {
        dme_endpoint_close_remote(service->context, ref->second);
    }
    callbacks->onLeave(index, 1);
    if (ref->type == 4) {
        dme_peer_select_host(service, &newHost);
    }
    func_0011D534(ref, 0, sizeof(*ref));
    ref->first = 0;
    ref->second = 0;
    {
        s32 oldLocalIndex = localIndex;
        if (newHost != -2) {
            callbacks->onHostChange(newHost, oldLocalIndex);
        }
    }
    dme_peer_announce_departure(service, localIndex, index);
    return 0;
}
/* localdecomp:end dme_peer_remove */

/* localdecomp:start dme_peer_select_host */
/* dme_peer_select_host: Promote the first connected remote or active local slot to host on this
 * service. Write its index or -2. Return 2 for a missing output or zero. */
s32 dme_peer_select_host(DmeService *service, s32 *hostIndex) {
    DmePeerRef *entry;
    u32 index;

    if (!hostIndex) {
        return 2;
    }

    entry = service->entries;
    *hostIndex = -2;
    index = 0;
    while (index < service->count) {
        if (entry->type == 3) {
            *hostIndex = index;
            entry->type = 4;
            break;
        }
        if (entry->type == 6) {
            *hostIndex = index;
            entry->type = 7;
            break;
        }
        index++;
        entry++;
    }
    return 0;
}
/* localdecomp:end dme_peer_select_host */

/* The host-change message 00165600 sends to every connected peer. */
typedef struct {
    u32 magic;
    u32 type;
    u32 departed;
} PeerDepartureMessage;

extern s32 dme_peer_send_route(DmeService *, DmePeerRef *, u8, s32, s32);

/* localdecomp:start dme_peer_announce_departure */
/* dme_peer_announce_departure: Send type 3 with the departed peer index if no connected peer
 * falls in the intervening range before the local index. Return zero. */
s32 dme_peer_announce_departure(DmeService *service, u32 localIndex, u32 departed)
{
    PeerDepartureMessage message;
    s32 found = 0;
    u32 index = 0;
    DmePeerRef *peer;

    message.magic = 0xEFF0CDAB;
    message.type = 3;
    message.departed = departed;
    if (localIndex != 0) {
        if (departed < localIndex) {
            index = localIndex - 1;
        }
    } else {
        index = service->count - 1;
    }
    for (; departed < index; index--) {
        if (service->entries[index].type == 3) {
            found = 1;
        }
        if (service->entries[index].type == 4) {
            found = 1;
        }
    }
    if (found == 0) {
        peer = service->entries;
        for (index = 0; index < service->count; index++, peer++) {
            if (peer->type == 3 || peer->type == 4) {
                dme_peer_send_route(service, peer, 7, (s32)&message, sizeof(message));
            }
        }
    }
    return 0;
}
/* localdecomp:end dme_peer_announce_departure */
typedef struct {
    u8 pad00[8];
    u32 addressA;
    u32 addressB;
    u16 portA;
    u16 portB;
    u16 id;
} PeerJoinAddresses;

typedef struct {
    u8 pad00[0x2C];
    s32 (*setKey)(s32 handle, s32 client, u8 *key);
    u8 pad30[0x54 - 0x30];
    void (*makeKey)(u8 *key);
} PeerJoinKeys;

extern PeerJoinKeys *dme_client_api_00165600;
extern s32 dme_endpoint_remote_address(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern void dme_remote_set_peer_index();
extern s32 dme_endpoint_accept(DmeEndpointState *ctx, DmeRemote *conn);

/* localdecomp:start dme_peer_match_pending */
/* dme_peer_match_pending: Match the hello's addresses against pending remotes on the service.
 * Attach and accept the matching route for this peer. Return one on a match or zero. */
s32 dme_peer_match_pending(DmeService *service, PeerJoinAddresses *hello, DmePeerRef *peer)
{
    u32 endpoint[2];
    u8 key[0x40];
    DmeSlot *slot;
    DmeRemote *remote;
    u32 index;
    u32 addressA;
    u32 addressB;
    u16 peerIndex;

    if (service == 0) {
        return 0;
    }
    if (hello == 0) {
        return 0;
    }
    index = 0;
    addressA = hello->addressA;
    addressB = hello->addressB;
    peerIndex = hello->id;
    slot = service->slots;
    for (; index < 32; index++, slot++) {
        remote = slot->handle;
        if (remote == 0) {
            continue;
        }
        /* FAKEMATCH: no-op increment and decrement of portB, keeps its load where retail has it (permuter find) */
        hello->portB++;
        hello->portB--;
        if (dme_endpoint_remote_address(service->context, remote, &endpoint[0], &endpoint[1]) != 0) {
            return 0;
        }
        if (endpoint[1] == 0) {
            continue;
        }
        if (endpoint[0] == addressA && endpoint[1] == hello->portA) {
            peer->valueA = addressB;
            peer->valueB = hello->portB;
            peer->first = remote;
        } else if (endpoint[0] == addressB && endpoint[1] == hello->portB) {
            peer->valueA = addressA;
            peer->valueB = hello->portA;
            peer->second = remote;
        } else {
            continue;
        }
        dme_remote_set_peer_index(remote, peerIndex);
        if (dme_client_api_00165600 != 0) {
            dme_client_api_00165600->makeKey(key);
            dme_client_api_00165600->setKey(-1, peerIndex, key);
        }
        dme_endpoint_accept(service->context, remote);
        peer->type = 2;
        slot->handle = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end dme_peer_match_pending */
TEXT_FILL(1);
