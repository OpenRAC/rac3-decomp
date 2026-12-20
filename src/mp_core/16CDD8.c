#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016CDD8(TransportConnection *, TransportPeer *, u32, u8 *, u32);
/* --- end of declarations from other files --- */

/* The fields of a TransportConnection inside its padding: the value its
 * callback receives at 0x54, the reason code of a close at 0x58 and the peer
 * address and port a connect reply carries at 0x60 and 0x64. */
typedef struct {
    u8 pad00[0x54];
    s32 detail;
    u32 reason;
    u8 pad5c[4];
    u32 address;
    u32 port;
} TransportConnectionReason;

extern u32 func_00151FA8(const char *text);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);
extern s32 func_0016EA50(s32, u8, u8, u8);

extern s32 func_00152440(u8 *src, u16 *value);
extern s32 func_0016C5D8(u32);

/* localdecomp:start func_0016CDD8 */
typedef s32 (*TransportHandler)(void *, s32, u8 *, u32);

extern ClientApi *D_001A1DE0;
extern s32 func_001524B0(u8 *src, u32 *value);
extern s32 func_0016D080(void *, s32, u8 *, u32);
extern s32 func_0016D4D0(void *, s32, u8 *, u32);
extern s32 func_0016D650(void *, s32, u8 *, u32);
extern s32 func_0016D728(void *, s32, u8 *, u32);
extern s32 func_0016D7C8(void *, s32, u8 *, u32);
extern s32 func_0016D888(void *, s32, u8 *, u32);
extern s32 func_0016D958(void *, s32, u8 *, u32);
extern s32 func_0016D2E0(void *, s32, u8 *, u32);
extern s32 func_0016D438(void *, s32, u8 *, u32);
extern s32 func_0016D9A0(void *, s32, u8 *, u32);
extern s32 func_0016E168(void *, s32, u8 *, u32);

/* Strip the reliable header, then dispatch the packet by its low seven type bits. */
s32 func_0016CDD8(TransportConnection *conn, TransportPeer *peer, u32 type, u8 *data, u32 size)
{
    u32 sequence;
    union {
        u16 low;
        u32 word;
    } port;
    s32 reliable;
    TransportHandler dispatch;
    s32 result;

    result = 0;
    reliable = ((s32)type >> 7) & 1;
    type &= 0x7F;
    sequence = 0;
    if ((u32)conn->id != peer->id) {
        return 2;
    }
    if (reliable && size != 0) {
        func_001524B0(data, &sequence);
        data += 4;
        if (peer->state != 1) {
            return 0x1B;
        }
        if (sequence == 0) {
            return 0x1C;
        }
        if (type == 3 || type == 0x1B) {
            port.word = 0;
            func_00152440(data, &port.low);
            /* Retail reads the port and then passes the wildcard to the client. */
            port.word = 0xFFFF;
            D_001A1DE0->onReliable(conn->id & 0x7FFFFFFF, port.word, sequence, data + 2, size - 2);
        } else {
            D_001A1DE0->onReliable(conn->id & 0x7FFFFFFF, 0xFFFF, sequence, data, size);
        }
    }
    dispatch = 0;
    switch (type) {
    case 26:
        dispatch = func_0016D438;
        break;
    case 6:
    case 7:
        dispatch = func_0016D080;
        break;
    case 24:
        dispatch = func_0016D888;
        break;
    case 25:
        if (conn->state == 6) {
            dispatch = func_0016D2E0;
        }
        break;
    case 8:
    case 9:
        dispatch = func_0016D4D0;
        break;
    case 2:
    case 3:
    case 10:
        if (conn->state == 8) {
            dispatch = func_0016D650;
        }
        break;
    case 5:
        peer->pending--;
        break;
    case 17:
        dispatch = func_0016D728;
        break;
    case 19:
    case 27:
        dispatch = func_0016D7C8;
        break;
    case 20:
        D_001A1DE0->onControl(conn->id & 0x7FFFFFFF, conn->id, data);
        break;
    case 28:
        dispatch = func_0016D958;
        break;
    case 29:
        result = func_0016D9A0(peer, type, data, size);
        break;
    case 30:
        dispatch = func_0016E168;
        break;
    default:
        result = 3;
        break;
    }
    if (dispatch != 0) {
        result = dispatch(conn, type, data, size);
    }
    return result;
}
/* localdecomp:end func_0016CDD8 */
/* localdecomp:start func_0016D080 */
/* Handles a connect reply (kind 7) or a connect refusal (kind 6) after the version bytes:
 * `minimum` counts the bytes read so far. A version mismatch, or a refusal, closes the
 * connection (state 11) and tells its callback the status (3, or the refusal's code). A
 * reply records the peer's id, port and address, hands the id to the client table, and
 * moves the connection to state 7 (mode 0) or 5 (mode 1). */
s32 func_0016D080(void *arg, s32 kind, u8 *data, u32 size)
{
    TransportConnection *conn = arg;
    u16 detail;
    u16 port;
    s32 status = 0;
    u32 minimum = 3;
    s32 id;
    u8 major;
    u8 minor;
    u8 patch;

    major = data[0];
    minor = data[1];
    patch = data[2];
    data += 3;
    if (size < minimum) {
        return 1;
    }
    if (func_0016EA50(conn->mode, major, minor, patch) == 0) {
        conn->state = 11;
        if (conn->callback != 0) {
            id = conn->id;
            conn->callback(conn->context, 0, 0, 0, 3);
            if (func_0016C5D8(id) == 0) {
                return 11;
            }
        }
        return 0;
    }
    if (kind == 7) {
        if (size <= minimum + 1) {
            return 1;
        }
        func_00152440(data, &detail);
        data += 2;
        minimum += 2;
        ((TransportConnectionReason *)conn)->detail = detail;
    } else if (kind == 6) {
        if (size <= minimum) {
            return 1;
        }
        minimum += 1;
        switch (*data++) {
        case 0:
            status = 2;
            break;
        case 1:
            status = 4;
            break;
        case 2:
            status = 5;
            break;
        case 3:
            status = 6;
            break;
        case 4:
            status = 7;
            break;
        case 5:
            status = 8;
            break;
        case 6:
            status = 9;
            break;
        default:
            return 1;
        }
    } else {
        return 1;
    }
    if (size <= minimum + 1) {
        return 1;
    }
    func_00152440(data, &port);
    data += 2;
    if (size < minimum + 0x12) {
        return 1;
    }
    ((TransportConnectionReason *)conn)->address = func_00151FA8((const char *)data);
    if (kind == 7) {
        ((TransportConnectionReason *)conn)->reason = port;
        if (D_001A1DE0 != 0) {
            D_001A1DE0->setClient(conn->id & 0x7FFFFFFF, ((TransportConnectionReason *)conn)->detail);
        }
        if (conn->mode == 0) {
            conn->state = kind;
        } else if (conn->mode == 1) {
            conn->state = 5;
        } else {
            return 3;
        }
        return 0;
    }
    conn->state = 11;
    if (conn->callback != 0) {
        id = conn->id;
        conn->callback(conn->context, 0, 0, port, status);
        if (func_0016C5D8(id) == 0) {
            return 11;
        }
    }
    return 0;
}
/* localdecomp:end func_0016D080 */
/* localdecomp:start func_0016D2E0 */
s32 func_0016D2E0(void *arg, s32 kind, u8 *data, u32 size)
{
    TransportConnection *conn = arg;
    u16 value;
    s32 state;
    s32 result;
    u32 minimum;
    u8 major;
    u8 minor;
    u8 patch;

    state = conn->state;
    if (state != 6) {
        return 1;
    }
    if (conn->mode != 1) {
        return 1;
    }
    minimum = 0;
    if (size <= minimum) {
        return 1;
    }
    major = data[0];
    minor = data[1];
    patch = data[2];
    data += 3;
    if (size < 3) {
        return 1;
    }
    if (func_0016EA50(1, major, minor, patch) == 0) {
        return 0x10;
    }
    minimum = 4;
    if (size <= minimum) {
        return 1;
    }
    func_00152440(data, &value);
    data += 2;
    if (value != ((TransportConnectionReason *)conn)->detail) {
        return 1;
    }
    if (size <= state) {
        return 1;
    }
    func_00152440(data, &value);
    data += 2;
    ((TransportConnectionReason *)conn)->reason = value;
    if (size < 0x17) {
        return 1;
    }
    ((TransportConnectionReason *)conn)->address = func_00151FA8((const char *)data);
    data += 0x10;
    minimum = 0x18;
    if (size <= minimum) {
        return 1;
    }
    func_00152440(data, &value);
    ((TransportConnectionReason *)conn)->port = value;
    result = func_0016CA28(conn->session, 0x17, 0xFFFF, 0, 0, 1);
    if (result == 0) {
        conn->state = 7;
    }
    return result;
}
/* localdecomp:end func_0016D2E0 */
/* localdecomp:start func_0016D438 */
s32 func_0016D438(void *arg, s32 kind, u8 *data, u32 size)
{
    TransportConnection *conn = arg;
    u16 reason;
    s32 id;
    u32 minimum = 1;

    if (size <= minimum) {
        return 1;
    }
    func_00152440(data, &reason);
    conn->state = 8;
    ((TransportConnectionReason *)conn)->reason = reason;
    if (conn->callback != 0) {
        id = conn->id;
        conn->callback(conn->context, 1, ((TransportConnectionReason *)conn)->detail, reason, 0);
        if (func_0016C5D8(id) == 0) {
            return 11;
        }
    }
    return 0;
}
/* localdecomp:end func_0016D438 */
/* localdecomp:start func_0016D4D0 */
/* A transport connection with its key callback at 0x88. */
typedef struct {
    u8 pad00[0x88];
    void (*onKey)(void *, u32, u32, s32);
} TransportKeyHandlers;

extern void *func_0011D380(void *, const void *, u32);

s32 func_0016D4D0(void *arg, s32 type, u8 *data, u32 size)
{
    TransportConnection *conn = arg;
    u8 key[0x40];
    u16 value;
    u32 client;
    s32 secure = 0;
    u32 address;
    s32 id;
    u32 minimum = 1;

    if (type == 8) {
        secure = 1;
    } else if (type != 9) {
        return 2;
    }
    if (size <= minimum) {
        return 1;
    }
    func_00152440(data, &value);
    client = value;
    data += 2;
    if (secure) {
        if ((s32)(size - 2) != 0x50) {
            return 1;
        }
    } else if ((s32)(size - 2) != 0x10) {
        return 1;
    }
    address = func_00151FA8((const char *)data);
    data += 0x10;
    if (secure) {
        func_0011D380(key, data, sizeof(key));
        if (D_001A1DE0 != 0) {
            D_001A1DE0->setKey(conn->id & 0x7FFFFFFF, client, key);
        }
    } else if (D_001A1DE0 != 0) {
        D_001A1DE0->clearKey(conn->id & 0x7FFFFFFF, client);
    }
    if (((TransportKeyHandlers *)conn)->onKey != 0) {
        id = conn->id;
        ((TransportKeyHandlers *)conn)->onKey(conn->context, client, address, secure);
        if (func_0016C5D8(id) == 0) {
            return 11;
        }
    }
    return 0;
}
/* localdecomp:end func_0016D4D0 */
