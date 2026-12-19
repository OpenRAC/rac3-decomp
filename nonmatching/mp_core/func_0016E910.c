/* Near miss of func_0016E910 (src/mp_core/16E618.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 25 diff (tools/check.py --target mp_core).
   What differs: retail keeps size in $t2 (here $v1), copies the parameters in another order,
   loads the socket before the API pointer and puts the clamp's movn in the jalr's delay slot;
   in the datagram branch it loads the socket before the port. Clamping size with an if
   instead of the ternary gives the same 25. */
#include "structs/mp_dme_item.h"
#include "structs/mp_socket.h"

/* A transport socket: the type (0 stream, 1 datagram), the peer address and
 * port, and the socket. */
typedef struct {
    s32 type;
    u8 pad04[0xC];
    u32 address;
    s32 port;
    DmeItem *socket;
} TransportSocket;

extern SocketApi *D_001A1B6C;
extern s32 func_0016E578(s32 status);
extern u32 func_0016E860(u8 *data, u32 size, u32 limit);

s32 func_0016E910(void *state, u8 *data, u32 size, u32 *sent)
{
    TransportSocket *sock = state;
    s32 status;

    *sent = 0;
    if (sock->type == 0) {
        status = D_001A1B6C->send(sock->socket, data, size > 0x1000 ? 0x1000 : size, sent);
    } else if (sock->type == 1) {
        size = func_0016E860(data, size, 0x248);
        if (size == 0) {
            goto done;
        }
        status = D_001A1B6C->sendTo(sock->socket, sock->address, sock->port, data, size, sent);
    } else {
        return 3;
    }
    status = func_0016E578(status);
    if (status != 0) {
        return status;
    }
done:
    return 0;
}
