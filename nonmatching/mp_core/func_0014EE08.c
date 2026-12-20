/* Near miss of func_0014EE08 (src/mp_core/14BDB0.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 28 diff (tools/check.py --target mp_core).
   What differs: D_001A1BBC is loaded into $a0 and tested with beqz, where the original loads
   it into $v0 and tests with beql (the return of result in the annulled slot); and when
   func_0014F738(0) returns 0 the original returns result through `move $v0, $s4` plus
   `movz $v0, $s4, $s4` set before that test, which this C (and a single return at the end,
   38) does not give: the tail is one word longer here, which shifts the rest.
   It polls the four connection slots into D_001CD930 (a server poll for slots 1 to 3 while
   linked, then the stream layer's), runs the socket layer's update, then the peer layer's
   update (mode 1) or poll (mode 0), and returns the last failure. */
#include "structs/mp_dme_transport.h"

/* SocketApi (structs/mp_socket.h) as far as its update slot at 0x5C (see 166FD8.c). */
typedef struct {
    u8 pad00[0x5C];
    s32 (*update)(void);
} SocketApi_14EE08;

extern SocketApi_14EE08 *D_001A1B6C;
extern ServerApi *D_001A1B64;
extern StreamApi *D_001A1B68;
extern PeerApi *D_001A1B74;
extern void *D_001A1BC0;
extern s32 D_001A1BBC;
extern s32 D_001CF5E0[4];
extern DmePoll D_001CD930;
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_0014F5D0(s32 result, s32 fallback);
extern DmeConnection *func_0014F738(u32 slot);

/* Polls every transport layer; returns 0 or the last failure. */
s32 func_0014EE08(s32 mode) {
    DmeConnection *connection;
    s32 result = 0;
    s32 status;
    u8 slot;
    s32 size = sizeof(D_001CD930);

    func_0011D534(D_001CF5E0, 0, sizeof(D_001CF5E0));
    func_0011D534(&D_001CD930, 0, size);
    D_001CD930.size = size;
    for (slot = 0; slot < 4; slot++) {
        connection = func_0014F738(slot);
        D_001CD930.slots[slot].connection = connection;
        D_001CD930.slots[slot].status = 0;
        if (connection == 0) {
            continue;
        }
        if (slot != 0 && connection->active - 1 < 2U) {
            status = func_0014F5D0(D_001A1B64->poll(connection->handle, mode), 24);
            if (status != 0) {
                D_001CD930.slots[slot].status = status;
                result = status;
                continue;
            }
            if (D_001CF5E0[slot] != 0) {
                D_001CD930.slots[slot].status = 12;
                result = 12;
                continue;
            }
        }
        if (D_001A1B68 != 0 && D_001A1B68->isActive(connection) != 0) {
            status = D_001A1B68->poll(connection, mode);
            if (status != 0) {
                D_001CD930.slots[slot].status = status;
                result = status;
            }
        }
    }
    D_001A1B6C->update();
    if (D_001A1BBC == 0) {
        return result;
    }
    if (mode != 0) {
        status = D_001A1B74->update(D_001A1BC0) != 0 ? 37 : 0;
    } else {
        status = D_001A1B74->poll(D_001A1BC0) != 0 ? 37 : 0;
    }
    if (status != 0) {
        D_001CD930.peerStatus = status;
        return status;
    }
    if (D_001CF5E0[0] != 0) {
        D_001CD930.slots[0].status = 12;
        D_001CD930.peerStatus = 12;
        return 12;
    }
    connection = func_0014F738(0);
    if (connection == 0) {
        if (result == 0) {
            result = status;
        }
        return result;
    }
    if (connection->active - 1 < 2U) {
        D_001CD930.slots[0].status = D_001CD930.peerStatus;
    }
    return result;
}
