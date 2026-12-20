#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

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
    enum { LOCAL_ADDRESS_DONE = 2 } state;
    u8 padC0[0x14];
    void (*onLocal)(struct Socket_00178050 *, u32, u32);
} Socket_00178050;

extern TransportApi_00178050 *D_001A1B78;

/* localdecomp:start func_00178050 */
/* Publish the local address, or clear both copies if the lookup failed. */
void func_00178050(Socket_00178050 *socket, s32 failed) {
    if (failed == 0) {
        D_001A1B78->getLocal(socket->handle, &socket->address, &socket->port);
        socket->peer->address = socket->address;
        socket->state = LOCAL_ADDRESS_DONE;
        socket->peer->port = socket->port;
        if (socket->onLocal != 0) {
            socket->onLocal(socket, socket->address, socket->port);
        }
    } else {
        socket->port = 0;
        socket->address = 0;
        socket->peer->address = 0;
        socket->state = LOCAL_ADDRESS_DONE;
        socket->peer->port = socket->port;
        if (socket->onLocal != 0) {
            socket->onLocal(socket, socket->address, socket->port);
        }
    }
}
/* localdecomp:end func_00178050 */

/* localdecomp:start func_00178120 */
void func_00178120(void *arg0, void *arg1, s32 event, s32 status, Socket_00178050 *socket) {
    if (socket == 0) {
        return;
    }
    switch (event) {
    case 0:
    case 1:
        break;
    case 2:
        D_001A1B78->update(socket->handle, arg1);
        break;
    case 5:
        func_00178050(socket, status);
        return;
    case 3:
    case 4:
    case 6:
    case 7:
        D_001A1B78->close(socket->handle, arg1);
        break;
    case 8:
        D_001A1B78->close(socket->handle, arg1);
        break;
    }
}
/* localdecomp:end func_00178120 */
