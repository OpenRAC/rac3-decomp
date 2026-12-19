/* PAL mp_core near miss for src/mp_core/178050.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 5 differing words (tools/check.py), register allocation in the success arm: retail
 * puts the constant 2 in $v1 and socket->peer in $a1, ours the reverse. Its types are
 * the ones func_00178120 declares in the same file. Tried: statement orders, a peer
 * local, a state local, &address/&port locals, the two arms swapped, one shared
 * onLocal call (5 to 48 words). */
#include "common.h"

/* The transport API at D_001A1B78 (entries used by these handlers). */
typedef struct {
    u8 pad00[0x24];
    void (*getLocal)(void *, u32 *, u32 *);
    u8 pad28[0x10];
    void (*close)(void *, void *);
    u8 pad3c[0x20];
    void (*update)(void *, void *);
} TransportApi_00178050;

typedef struct {
    u8 pad00[0x20];
    u32 address;
    u8 pad24[4];
    u32 port;
} PeerInfo_00178050;

typedef struct Socket_00178050 {
    u8 pad00[0x68];
    PeerInfo_00178050 *peer;
    u8 pad6c[0x18];
    u32 address;
    u32 port;
    void *handle;
    u8 pad90[0x2C];
    s32 state;
    u8 padC0[0x14];
    void (*onLocal)(struct Socket_00178050 *, u32, u32);
} Socket_00178050;

extern TransportApi_00178050 *D_001A1B78;

void func_00178050(Socket_00178050 *socket, s32 failed) {
    if (failed == 0) {
        D_001A1B78->getLocal(socket->handle, &socket->address, &socket->port);
        socket->peer->address = socket->address;
        socket->state = 2;
        socket->peer->port = socket->port;
        if (socket->onLocal != 0) {
            socket->onLocal(socket, socket->address, socket->port);
        }
    } else {
        socket->port = 0;
        socket->address = 0;
        socket->peer->address = 0;
        socket->state = 2;
        socket->peer->port = socket->port;
        if (socket->onLocal != 0) {
            socket->onLocal(socket, socket->address, socket->port);
        }
    }
}
