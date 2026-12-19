#include "structs/mp_dme_item.h"
#include "structs/mp_socket.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016E3A8(TransportPeer *);
extern s32 func_0016E288(TransportPeer *);
/* --- end of declarations from other files --- */

/* The socket fields of a TransportPeer (inside its padding): the type
 * (0 stream, 1 datagram), the remote address and port, and the socket. */
typedef struct {
    s32 type;
    u8 pad04[0xC];
    u32 address;
    s32 port;
    DmeItem *handle;
} TransportPeerSocket;

extern u8 *D_001A2AB4;
extern SocketApi *D_001A1B6C;
extern s32 func_00151A30(DmeRing *, s32, u8 *);
extern s32 func_00151B28(DmeRing *, u32 *);
extern s32 func_00151C00(DmeRing *, u8 **);
extern s32 func_00151CE0(DmeRing *, s32 *);
extern s32 func_001516A8(DmeRing *, u32);
extern s32 func_00151750(DmeRing *, u32);
extern s32 func_00151BB0(DmeRing *, u32 *);
extern s32 func_00151C70(DmeRing *, u8 **);
extern s32 func_0016E578(s32);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0016E910(void *, u8 *, u32, u32 *);

/* localdecomp:start func_0016E288 */
s32 func_0016E288(TransportPeer *peer)
{
    DmeRing *ring = &peer->outgoing;
    u32 used;
    s32 wrapped;
    u8 *data;
    u32 sent;
    s32 result;

    data = 0;
    used = 0;
    sent = 0;

    func_00151B28(ring, &used);
    if (used == 0) {
        goto done;
    }
    if (((TransportPeerSocket *)peer)->type == 1) {
        wrapped = 1;
        func_00151CE0(ring, &wrapped);
        if (wrapped != 0) {
            if (func_00151A30(ring, 1, D_001A2AB4) != 0) {
                return 0x15;
            }
            func_00151B28(ring, &used);
        }
    }
    do {
        if (func_00151C00(ring, &data) != 0) {
            return 0x15;
        }
        sent = 0;
        result = func_0016E910(peer, data, used, &sent);
        if (result != 0) {
            return result;
        }
        if (sent != 0) {
            func_001532B0(&peer->first);
        }
        if (func_001516A8(ring, sent) != 0) {
            return 0x15;
        }
        func_00151B28(ring, &used);
    } while (used != 0 && sent != 0);
done:
    return 0;
}
/* localdecomp:end func_0016E288 */
/* localdecomp:start func_0016E3A8 */
s32 func_0016E3A8(TransportPeer *peer)
{
    TransportPeerSocket *sock = (TransportPeerSocket *)peer;
    DmeRing *ring = &peer->incoming;
    u32 space;
    u8 *data;
    u32 received;
    u32 address;
    s32 port;
    u32 length;
    s32 more;
    s32 result;

    data = 0;
    space = 0;
    received = 0;
    if (func_00151A30(ring, 0, 0) != 0) {
        return 0x15;
    }
    func_00151BB0(ring, &space);
    if (space == 0) {
        goto done;
    }
    do {
        received = 0;
        more = 0;
        if (func_00151C70(ring, &data) != 0) {
            return 0x15;
        }
        if (sock->type == 0) {
            length = 0x1000;
            if (space <= 0x1000) {
                length = space;
            }
            result = func_0016E578(D_001A1B6C->receive(sock->handle, data, length, &received));
            if (result != 0) {
                return result;
            }
            if (received == length) {
                more = 1;
            }
        } else if (sock->type == 1) {
            if (space >= 0x248) {
                result = func_0016E578(D_001A1B6C->receiveFrom(sock->handle, &address, &port, data,
                                                               0x248, &received));
                if (result != 0) {
                    return result;
                }
                if (received != 0) {
                    if (port != sock->port || address != sock->address) {
                        received = 0;
                    }
                    more = 1;
                }
            }
        } else {
            return 3;
        }
        if (received != 0) {
            func_001532B0(&peer->second);
            if (func_00151750(ring, received) != 0) {
                return 0x15;
            }
        }
        func_00151BB0(ring, &space);
    } while (space != 0 && more != 0);
done:
    return 0;
}
/* localdecomp:end func_0016E3A8 */
