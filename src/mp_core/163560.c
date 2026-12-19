#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00163560();
extern s32 func_00163788();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00163560 */
/* The peer func_00163560 adds and func_00163788 connects to: 0x40 bytes of key data, then
   two addresses and their ports. */
typedef struct {
    u8 key[0x40];
    u32 firstAddress;
    u32 secondAddress;
    u32 firstPort;
    u32 secondPort;
} PeerAddPair;

typedef struct {
    u32 address;
    u32 port;
    s32 index;
} PeerTarget;

typedef struct {
    s32 (*getHandle)(s32);
    s32 (*getClient)(s32, s32);
    u8 pad08[0x10];
    s32 (*setKey)(s32, s32, PeerAddPair *);
    u8 pad1c[0x10];
    s32 (*setLocalKey)(s32, s32, u8 *);
    u8 pad30[0x24];
    void (*makeKey)(u8 *);
} PeerKeyApi;

extern PeerKeyApi *D_001A1DE0;
extern void func_00164700(DmeService *, s32 *, s32 *);
extern s32 func_00164770(DmeService *ctx);
extern void *func_0011D534(void *, s32, u32);

/* Adds a peer with the given addresses to the service: 9 when it is already known, 10 when
   no slot is free, 7 when a connection cannot be opened. */
s32 func_00163560(DmeService *svc, PeerAddPair *pair) {
    extern s32 func_001645D0(DmeService *, PeerAddPair *, s32 *);
    extern s32 func_00166F30(void *, PeerTarget *, DmeRemote **);
    PeerTarget target;
    u8 key[0x40];
    s32 state = 0;
    s32 index = -2;
    DmePeerRef *ref;
    s32 status;

    if (!svc) {
        return 2;
    }
    func_00164700(svc, &state, &index);
    if (state == 7) {
        index = -2;
        status = func_001645D0(svc, pair, &index);
        if (status) {
            return status;
        }
        if (index == -2) {
            index = func_00164770(svc);
            if (index == -2) {
                return 10;
            }
            ref = &svc->entries[index];
            if (D_001A1DE0) {
                D_001A1DE0->setKey(-1, index, pair);
                ref->client = D_001A1DE0->getClient(D_001A1DE0->getHandle(-1), index);
                D_001A1DE0->makeKey(key);
                D_001A1DE0->setLocalKey(-1, index, key);
            } else {
                func_0011D534(pair, 0, 0x40);
            }
            target.index = index;
            if (pair->firstAddress == pair->secondAddress && pair->firstPort == pair->secondPort) {
                pair->firstAddress = 0;
                pair->firstPort = 0;
            }
            if (pair->firstAddress && pair->firstPort) {
                target.address = pair->firstAddress;
                target.port = pair->firstPort;
                status = func_00166F30(svc->context, &target, &ref->first);
                if (status != 0x15) {
                    if (status) {
                        return 7;
                    }
                    ref->type = DME_PEER_ADDED;
                }
            }
            if (pair->secondAddress && pair->secondPort) {
                target.address = pair->secondAddress;
                target.port = pair->secondPort;
                status = func_00166F30(svc->context, &target, &ref->second);
                if (status != 0x15) {
                    if (status) {
                        return 7;
                    }
                    ref->type = DME_PEER_ADDED;
                }
            }
        } else {
            return 9;
        }
    }
    return 0;
}
/* localdecomp:end func_00163560 */
/* localdecomp:start func_00163788 */
/* Connects slot 0 of the service to the peer at pair's addresses, trying the second address
   first: 9 when the service is busy, 7 when no connection could be opened. */
s32 func_00163788(DmeService *svc, PeerAddPair *pair, s32 value) {
    extern s32 func_001662A8(void *, PeerTarget *, DmeRemote **);
    PeerTarget first;
    PeerTarget second;
    u8 key[0x40];
    s32 state = 0;
    s32 index = -2;
    DmePeerRef *ref;
    s32 status;

    if (!svc) {
        return 2;
    }
    func_00164700(svc, &state, &index);
    if (!state) {
        ref = svc->entries;
        func_0011D534(ref, 0, sizeof(DmePeerRef));
        ref->first = 0;
        ref->second = 0;
        if (D_001A1DE0) {
            D_001A1DE0->setKey(-1, 0, pair);
            ref->client = D_001A1DE0->getClient(D_001A1DE0->getHandle(-1), 0);
            D_001A1DE0->makeKey(key);
            D_001A1DE0->setLocalKey(-1, 0, key);
        }
        if (pair->firstAddress == pair->secondAddress && pair->firstPort == pair->secondPort) {
            pair->firstAddress = 0;
            pair->firstPort = 0;
        }
        if (pair->secondAddress && pair->secondPort) {
            func_0011D534(&second, 0, sizeof(second));
            second.address = pair->secondAddress;
            second.port = pair->secondPort;
            second.index = 0;
            status = func_001662A8(svc->context, &second, &ref->second);
            if (status != 0x15) {
                if (status) {
                    return 7;
                }
                if (!ref->second) {
                    return 7;
                }
                ref->type = DME_PEER_CONNECTED;
            }
        }
        if (pair->firstAddress && pair->firstPort) {
            func_0011D534(&first, 0, sizeof(first));
            first.address = pair->firstAddress;
            first.port = pair->firstPort;
            first.index = 0;
            status = func_001662A8(svc->context, &first, &ref->first);
            if (status != 0x15) {
                if (status) {
                    return 7;
                }
                if (!ref->first) {
                    return 7;
                }
                ref->type = DME_PEER_CONNECTED;
            }
        }
        if (ref->type != DME_PEER_CONNECTED) {
            return 7;
        }
        svc->connectValue = value;
        return 0;
    }
    return 9;
}
/* localdecomp:end func_00163788 */
