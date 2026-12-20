/* Near miss of func_00164B10 (src/mp_core/164808.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 52 diff (tools/check.py --target mp_core). Everything but registers matches: the
   service and the peer entry swap $s2/$s3 (retail keeps the service in $s2). Declaring the
   entry first, in the type-0 block, as `register`, and copying straight from svc->entries
   all give the same 52. The message is the hello of func_00164808 (with the peer read as
   u16) or a one-word value; the client API entries, the DmeService fields at 0x1B8/0x1C8 and
   the DmePeerRef words at 0x1C-0x24 are local overlays. Built with 164808.c's context (it
   uses that file's D_001A1DE0, func_00164700 and func_0011D534 declarations); the same
   52 standalone with the declarations below. */
#include "structs/mp_dme_item.h"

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

extern DmeMessageApi *D_001A1DE0;
extern void func_00164700(DmeService *, s32 *, s32 *);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00165730(DmeService *, DmeHello_164B10 *, DmePeer_164B10 *);
extern s32 func_001662A8();
extern s32 func_00166F30();
extern void func_00166520();
extern void func_00165400(DmeService *, DmeRemote *, s32);

s32 func_00164B10(DmeService *svc, u32 index, u32 type) {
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
        state = 0;
        self = -2;
        target.index = msg->peer;
        if (target.index >= ((DmeService_164B10 *)svc)->count) {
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
