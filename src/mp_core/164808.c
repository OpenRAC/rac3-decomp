#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00164970(DmeService *);
extern s32 func_001650A8(DmeService *);
extern s32 func_00165260(DmeService *);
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
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00164B10);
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
