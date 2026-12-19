#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166DF0(DmeEndpointState *ctx, DmeRemote *conn);
/* --- end of declarations from other files --- */

extern DmeHandshakeApi *D_001A1DE0;
extern s32 func_001658B8(void);
extern s32 func_00168768(DmeEndpointState *, DmeRemote *, DmeHandshake *);
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);

/* localdecomp:start func_00166DF0 */
s32 func_00166DF0(DmeEndpointState *ctx, DmeRemote *conn) {
    DmeHandshake message;
    DmePacketHeader packet;
    s32 status;

    if (ctx == 0) {
        return 1;
    }
    if (conn == 0) {
        return 3;
    }
    if (conn->state != 7) {
        return 4;
    }

    conn->state = 8;
    if (func_001658B8() == 1) {
        D_001A1DE0->negative(-1, conn->handle, &message);
        status = func_00168768(ctx, conn, &message);
    } else {
        func_00167530(ctx, conn, 4, &packet);
        packet.flags |= 0x40;
        status = func_00167608(ctx, conn, &packet, 0, 0);
    }

    if (status != 0) {
        conn->state = 6;
        return 7;
    }
    return 0;
}
/* localdecomp:end func_00166DF0 */
