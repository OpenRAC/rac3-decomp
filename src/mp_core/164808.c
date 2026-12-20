#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00164970(DmeService *);
extern s32 func_001650A8(DmeService *);
extern s32 func_00165260(DmeService *);
extern s32 func_00164808();
/* --- end of declarations from other files --- */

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

extern s32 func_00164B10(DmeService *, u32, u32);
extern s32 func_00165300(DmeService *owner, DmePeerRef *entry, u8 mode, s32 arg3, s32 arg4);
extern s32 func_001661F8(DmeEndpointState *, DmeRemote *, u32 *, u32 *);
extern s32 func_00166A40(void *, void *, u32 *, u32, u32 *);
extern s32 func_001532B0(DmeTime *);
extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_00166870(DmeEndpointState *ctx, u8 flags, const void *data, u32 size);

/* localdecomp:start func_00164808 */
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

extern DmeHelloApi *D_001A1DE0;
extern void func_00164700(DmeService *, s32 *, s32 *);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00162F70(DmeService *, s32, u32 *, s32 *);
extern s32 func_00162EB0(DmeService *, s32, s32, u32 *, s32 *);

/* Build the hello for `peer`; a lookup error is returned as is. The last check of `status`
   cannot fire (both branches return on an error) but retail keeps it. */
s32 func_00164808(DmeService *svc, s32 peer, DmeHelloMessage *msg) {
    s32 state = 0;
    s32 self = -2;
    u32 address0;
    s32 port0;
    u32 address1;
    s32 port1;
    s32 status;

    func_00164700(svc, &state, &self);
    func_0011D534(msg, 0, sizeof(*msg));
    msg->magic = 0xEFF0CDAB;
    msg->type = 0;
    msg->peer = peer;
    if (peer == self) {
        msg->local = 1;
        status = func_00162F70(svc, 0, &address0, &port0);
        if (status != 0) {
            return status;
        }
        status = func_00162F70(svc, 1, &address1, &port1);
        if (status != 0) {
            return status;
        }
    } else {
        status = func_00162EB0(svc, peer, 0, &address0, &port0);
        if (status != 0) {
            return status;
        }
        status = func_00162EB0(svc, peer, 1, &address1, &port1);
        if (status != 0) {
            return status;
        }
    }
    msg->address[0] = address0;
    msg->address[1] = address1;
    msg->port[0] = port0;
    msg->port[1] = port1;
    if (D_001A1DE0 != 0) {
        D_001A1DE0->fillHello(-1, peer, msg->data);
    } else if (status != 0) {
        return status;
    }
    return 0;
}
/* localdecomp:end func_00164808 */
/* localdecomp:start func_00164970 */
s32 func_00164970(DmeService *svc)
{
    DmeServiceReceive *rx = (DmeServiceReceive *)svc;
    DmePeerRef *peer;
    DmeRemote *remote;
    u32 length;
    u32 address;
    u32 port;
    u32 *data;
    u32 index;
    s32 received;
    s32 left;
    s32 result;

    peer = svc->entries;
    for (index = 0; index < svc->count; index++, peer++) {
        while (peer->ready != 0) {
            received = 0;
            remote = peer->first;
            for (left = 2; left != 0; left--) {
                if (remote != 0 &&
                    func_00166A40(svc->context, remote, rx->buffer, rx->bufferSize, &length) == 0 &&
                    length != 0) {
                    data = rx->buffer;
                    if (data[0] != 0xEFF0CDAB) {
                        rx->onRaw(index, data, length);
                    } else {
                        result = func_00164B10(svc, index, data[1]);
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
        if (func_001661F8(svc->context, 0, &address, &port) != 0) {
            return 7;
        }
        if (func_00166A40(svc->context, 0, rx->buffer, rx->bufferSize, &length) != 0) {
            rx->pending = 0;
        } else if (length != 0) {
            rx->onUnknown(address, port, rx->buffer, length);
        } else {
            rx->pending = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_00164970 */
/* localdecomp:start func_00164B10 */

/* A DmeService message: the hello (type 0, see func_00164808) or a single value (types 2
   and 3). */
typedef struct {
    u32 magic;
    u32 type;
    u32 address[2];
    u16 port[2];
    u16 peer;
    u8 local;
    u8 reset;
    u8 data[0x40];
} DmeHello_164B10;

/* The words a DmePeerRef keeps at 0x1C, 0x20 and 0x24 (inside its padding). */
typedef struct {
    DmePeerType type;
    DmeRemote *first;
    DmeRemote *second;
    u8 pad0c[0x10];
    u32 value;
    s32 closed;
    s32 notify;
    u8 pad28[8];
    s32 client;
} DmePeer_164B10;

/* The fields of a DmeService this handler reads. */
typedef struct {
    u8 pad000[0x180];
    DmeEndpointState *context;
    DmePeer_164B10 *entries;
    u32 count;
    u8 pad18c[4];
    DmeHello_164B10 *buffer;
    u8 pad194[0x1B8 - 0x194];
    void (*onPeerReady)(u32 index, s32 unused);
    u8 pad1bc[0x1C8 - 0x1BC];
    void (*onValue)(u32 index, u32 value);
} DmeService_164B10;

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
} DmeTarget_164B10;

extern s32 func_00165730(); /* DmeJoinInfo_165730 * and DmePeerRef * in 165600.c */
extern s32 func_001662A8();
extern s32 func_00166F30();
extern void func_00166520();
extern s32 func_00165400(DmeService *, DmeRemote *, s32);

s32 func_00164B10(DmeService *svc_, u32 index, u32 type) {
    register DmeService *svc __asm__("$18") = svc_; /* FAKEMATCH: register pin */
    DmePeer_164B10 *entry;
    DmeHello_164B10 *msg = ((DmeService_164B10 *)svc)->buffer;
    DmeTarget_164B10 target;
    u8 key[0x40];
    s32 state;
    s32 self;
    DmePeer_164B10 *first;
    DmeRemote **slot;
    s32 left;
    s32 result;

    if (type == 0) {
        u32 count = ((DmeService_164B10 *)svc)->count;
        state = 0;
        self = -2;
        target.index = msg->peer;
        if (target.index >= count) {
            return 0xE;
        }
        entry = &((DmeService_164B10 *)svc)->entries[target.index];
        func_00164700(svc, &state, &self);
        if (state == 0 || state == 5) {
            if (msg->local && target.index != 0) {
                *entry = *((DmeService_164B10 *)svc)->entries;
                first = ((DmeService_164B10 *)svc)->entries;
                func_0011D534(first, 0, sizeof(*first));
                first->first = 0;
                first->second = 0;
                if (D_001A1DE0 != 0) {
                    ((DmeMessageApi *)D_001A1DE0)->join(-1, 0, -1, target.index);
                    ((DmeMessageApi *)D_001A1DE0)->leave(-1, 0);
                    entry->client = ((DmeMessageApi *)D_001A1DE0)->getClient(((DmeMessageApi *)D_001A1DE0)->getHandle(-1), target.index);
                }
                if (entry->first != 0) {
                    func_00166520(entry->first, target.index);
                }
                if (entry->second != 0) {
                    func_00166520(entry->second, target.index);
                }
                return 0;
            }
            if (state == 0 && msg->reset) {
                if (D_001A1DE0 != 0) {
                    ((DmeMessageApi *)D_001A1DE0)->reset(-1, target.index);
                }
                entry->type = 5;
                return 0;
            }
            if (D_001A1DE0 != 0) {
                ((DmeMessageApi *)D_001A1DE0)->setKey(-1, target.index, msg->data);
                entry->client = ((DmeMessageApi *)D_001A1DE0)->getClient(((DmeMessageApi *)D_001A1DE0)->getHandle(-1), target.index);
                ((DmeMessageApi *)D_001A1DE0)->makeKey(key);
                ((DmeMessageApi *)D_001A1DE0)->setLocalKey(-1, target.index, key);
            }
            if (func_00165730(svc, msg, entry) != 0) {
                return 0;
            }
            target.address = msg->address[0];
            left = 2;
            target.port = msg->port[0];
            slot = &entry->first;
            for (; left != 0; left--) {
                if (target.address != 0 && target.port != 0) {
                    if (state == 0) {
                        result = func_001662A8(((DmeService_164B10 *)svc)->context, &target, slot);
                    } else {
                        result = func_00166F30(((DmeService_164B10 *)svc)->context, &target, slot);
                    }
                    if (result != 0x15) {
                        if (result != 0) {
                            return 7;
                        }
                        entry->type = DME_PEER_ADDED;
                    }
                }
                target.address = msg->address[1];
                target.port = msg->port[1];
                slot = &entry->second;
            }
        } else if (state == 6) {
            if (D_001A1DE0 != 0) {
                ((DmeMessageApi *)D_001A1DE0)->setKey(-1, target.index, msg->data);
                entry->client = ((DmeMessageApi *)D_001A1DE0)->getClient(((DmeMessageApi *)D_001A1DE0)->getHandle(-1), target.index);
                ((DmeMessageApi *)D_001A1DE0)->makeKey(key);
                ((DmeMessageApi *)D_001A1DE0)->setLocalKey(-1, target.index, key);
            }
            if (func_00165730(svc, msg, entry) != 0) {
                return 0;
            }
            target.address = msg->address[0];
            left = 2;
            target.port = msg->port[0];
            slot = &entry->first;
            for (; left != 0; left--) {
                if (target.address != 0 && target.port != 0) {
                    result = func_00166F30(((DmeService_164B10 *)svc)->context, &target, slot);
                    if (result != 0x15) {
                        if (result != 0) {
                            return 7;
                        }
                        entry->type = DME_PEER_ADDED;
                    }
                }
                target.address = msg->address[1];
                target.port = msg->port[1];
                slot = &entry->second;
            }
        }
    } else if (type == 1) {
        s32 kind = 0;
        s32 host = -2;

        func_00164700(svc, &kind, &host);
        if ((u32)(kind - 6) < 2) {
            ((DmeService_164B10 *)svc)->onPeerReady(index, 0);
            return 0;
        }
        ((DmeService_164B10 *)svc)->entries[index].notify = 1;
    } else if (type == 2) {
        ((DmeService_164B10 *)svc)->entries[index].value = msg->address[0];
        ((DmeService_164B10 *)svc)->onValue(index, msg->address[0]);
    } else if (type == 3) {
        DmeRemote *remote;

        if ((remote = ((DmeService_164B10 *)svc)->entries[msg->address[0]].first) != 0 ||
            (remote = ((DmeService_164B10 *)svc)->entries[msg->address[0]].second) != 0) {
            func_00165400(svc, remote, 0x10);
        }
    } else if (type == 4) {
        ((DmeService_164B10 *)svc)->entries[index].closed = 1;
    }
    return 0;
}
/* localdecomp:end func_00164B10 */
/* localdecomp:start func_001650A8 */
s32 func_001650A8(DmeService *svc)
{
    DmeKeepAliveMessage message;
    DmePeerRef *peer;
    u32 index;
    s32 state;
    s32 host;
    u32 joining;
    u32 ready;
    s32 result;

    state = 0;
    host = -2;
    ready = 0;
    joining = 0;
    for (index = 0; index < svc->count; index++) {
        switch (svc->entries[index].type) {
        case 1:
        case 2:
            joining++;
            break;
        case 3:
        case 4:
            ready++;
            break;
        case 5:
            state = 5;
            host = index;
            break;
        case 0:
        case 6:
        case 7:
            break;
        }
    }
    if (state != 5 || joining != 0 || ready == 0) {
        return 0;
    }
    svc->entries[host].type = 6;
    if (((DmeServiceHost *)svc)->onHostChange == 0) {
        return 11;
    }
    ((DmeServiceHost *)svc)->onHostChange(host, ready + 1, 0);
    peer = svc->entries;
    for (index = 0; index < svc->count; index++, peer++) {
        if (peer->type == 3 || peer->type == 4) {
            message.magic = 0xEFF0CDAB;
            message.type = 1;
            result = func_00165300(svc, peer, 7, (s32)&message, sizeof(message));
            if (result != 0) {
                return result;
            }
            if (((DmePeerNotify *)peer)->notify != 0) {
                ((DmePeerNotify *)peer)->notify = 0;
                ((DmeServiceHost *)svc)->onPeerReady(index, 0);
            }
        }
    }
    return 0;
}
/* localdecomp:end func_001650A8 */
/* localdecomp:start func_00165260 */
s32 func_00165260(DmeService *svc)
{
    DmeServiceKeepAlive *alive = (DmeServiceKeepAlive *)svc;
    DmeKeepAliveMessage message;
    u32 elapsed;

    if (alive->keepAliveEnabled != 0 && alive->keepAlives < 10) {
        func_001532E0(&alive->keepAliveTimer, &elapsed);
        if (elapsed > 500) {
            message.magic = 0xEFF0CDAB;
            message.type = 4;
            func_00166870(svc->context, 0, &message, sizeof(message));
            alive->keepAlives++;
            func_001532B0(&alive->keepAliveTimer);
        }
    }
    return 0;
}
/* localdecomp:end func_00165260 */
