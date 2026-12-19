/* Near miss of func_0016BE08 (src/mp_core/16BE08.c, the only function of that file).
   Committed flags of 16BE08.c (-O2 -G8 -fopt-stack -mno-check-zero-division): 138 diff
   (tools/check.py --target mp_core). The retail code is ee-gcc 2.96's: with @ee296 @newas
   -O2 -G0 on 16BE08.c's line it gives 3 diff. The flags line was not changed, as the
   function does not match either way.
   What differs (@ee296): the ping byte. gcc loads 0xA5 as -0x5B (a QImode constant) where
   retail has `addiu 0xA5`, and schedules the load of conn->state before the store where
   retail stores first. An s32 temporary holding 0xA5 (or a u32 store through a union) gives
   the positive constant (2 diff), but the order stays. The two 16-byte buffers give retail's
   frame (0x70, counters at 0x20/0x24); setting the type before func_00152418 keeps it in $s2. */
#include "structs/mp_dme_item.h"

/* TransportPeer (structs/mp_dme_item.h) as the update pass reads it: the keep-alive period
   and its timer, the flush period, the pending acknowledgement and its port. */
typedef struct {
    s32 kind;
    u8 pad04[0x18];
    DmeTime flushTimer;
    u8 pad24[8];
    u32 keepAlive;
    DmeTime keepAliveTimer;
    u32 keepAlives;
    u32 flushPeriod;
    s32 ackPending;
    u32 ackPort;
    u8 pad48[0x20];
    DmeRing outgoing;
} PeerState_0016BE08;

/* TransportConnection with the hello timer at 0x68. */
typedef struct {
    u8 pad00[8];
    s32 state;
    u8 pad0c[0x5C];
    DmeTime helloTimer;
} Connection_0016BE08;

extern s32 func_001532E0(DmeTime *, u32 *);
extern s32 func_001532B0(DmeTime *);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);
extern s32 func_0016C908();
extern s32 func_00152418(u8 *dst, u16 value);
extern s32 func_0016E618();
extern s32 func_0016E288(TransportPeer *);
extern s32 func_00151B00(DmeRing *, u32 *);
extern s32 func_00151A30(DmeRing *, s32, u8 *);

s32 func_0016BE08(TransportConnection *connection, TransportPeer *transportPeer) {
    Connection_0016BE08 *conn = (Connection_0016BE08 *)connection;
    PeerState_0016BE08 *peer = (PeerState_0016BE08 *)transportPeer;
    u8 ping[16];
    u8 port[16];
    u32 elapsed;
    u32 used;
    s32 flush = 0;
    s32 recheck = 0;
    s32 type;
    u8 *data;
    u32 size;
    s32 result;

    ping[0] = 0xA5;
    used = 0;
    elapsed = 0;
    if (conn->state == 8) {
        if (peer->keepAlive) {
            func_001532E0(&peer->keepAliveTimer, &elapsed);
            if (peer->keepAlive < elapsed) {
                result = func_0016CA28(peer, 5, 0xFFFF, ping, 1, 0);
                if (result != 0) {
                    return result;
                }
                func_001532B0(&peer->keepAliveTimer);
                peer->keepAlives++;
            }
        }
    } else if (conn->state == 6 && peer->kind == 1) {
        func_001532E0(&conn->helloTimer, &elapsed);
        if (elapsed > 200) {
            result = func_0016C908(conn, peer);
            if (result != 0) {
                return result;
            }
        }
    }
    if (peer->ackPending && peer->ackPort != 0xFFFF) {
        if (peer->ackPort == 0xFFFE) {
            type = 15;
            data = 0;
            size = 0;
        } else {
            type = 16;
            func_00152418(port, peer->ackPort);
            data = port;
            size = 2;
        }
        result = func_0016CA28(peer, type, 0xFFFF, data, size, 0);
        if (result != 0) {
            return result;
        }
    }
    func_001532E0(&peer->flushTimer, &elapsed);
    if (peer->flushPeriod < elapsed || peer->flushPeriod == 0 || peer->ackPending
        || conn->state != 8) {
        flush = 1;
        if (func_0016E618(peer) == 8) {
            recheck = 1;
        } else {
            peer->ackPending = 0;
        }
    }
    func_00151B00(&peer->outgoing, &used);
    if (!used) {
        return 0;
    }
    if (flush) {
        result = func_0016E288((TransportPeer *)peer);
        if (result != 0) {
            return result;
        }
        if (func_00151A30(&peer->outgoing, 0, 0) != 0) {
            return 21;
        }
    }
    if (recheck) {
        if (func_0016E618(peer) != 8) {
            peer->ackPending = 0;
        }
    }
    return 0;
}
