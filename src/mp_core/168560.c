#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00168560(DmeEndpointState *session, DmeRemote *conn, DmePeerInfo *peer, const DmeHandshake *data, s32 size);
/* --- end of declarations from other files --- */

extern DmeHandshakeApi *D_001A1DE0;
extern void *func_0011D380(void *, const void *, u32);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_00167A40(u8 *, PacketAddress *);
extern s32 func_00167A98(u8 *, const PacketAddress *);
extern s32 func_001693A8(DmeEndpointState *, DmeRemote *);
extern s32 func_001694D8(DmeEndpointState *, DmeRemote *, DmePeerInfo *);
extern s32 func_00168768(DmeEndpointState *, DmeRemote *, DmeHandshake *);

/* localdecomp:start func_00168560 */
s32 func_00168560(DmeEndpointState *session, DmeRemote *conn, DmePeerInfo *peer, const DmeHandshake *data, s32 size) {
    DmeHandshake packet;
    PacketAddress info;
    DmeBlock *endpoint;
    s32 handle;
    s32 status;
    s32 result = 0;

    if (size != sizeof(DmeHandshake)) {
        return 7;
    }

    if (conn->value == 0 && peer->id != 0) {
        if (conn->state == 8 || conn->state == 9) {
            conn->value = peer->id;
            conn->detail = peer->value;
            endpoint = func_00162300(&conn->first);
            if (endpoint == 0) {
                conn->state = 6;
                func_001693A8(session, conn);
                return 7;
            }
            func_00167A40((u8 *)endpoint, &info);
            info.id = conn->value;
            func_00167A98((u8 *)endpoint, &info);
        }
    }

    if (conn->state == 7) {
        return 0;
    }

    func_0011D380(&packet, data, sizeof(packet));
    handle = conn->handle;
    status = D_001A1DE0->check(-1, handle, &packet);
    if (status == 0) {
        status = func_001694D8(session, conn, peer);
        if (status != 0) {
            return status;
        }
    } else {
        if (status > 0) {
            D_001A1DE0->positive(-1, handle, &packet);
            status = func_001694D8(session, conn, peer);
            if (status != 0) {
                return status;
            }
        } else {
            D_001A1DE0->negative(-1, handle, &packet);
            status = func_001694D8(session, conn, peer);
            if (status != 0) {
                return status;
            }
        }
        if (conn->state != 11 && conn->state != 12) {
            result = func_00168768(session, conn, &packet);
            if (result != 0) {
                conn->state = 6;
                return 7;
            }
        }
    }
    return result;
}
/* localdecomp:end func_00168560 */
