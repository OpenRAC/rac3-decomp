#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016D650(void *, s32, u8 *, u32);
extern s32 func_0016D728(void *, s32, u8 *, u32);
extern s32 func_0016D7C8(void *, s32, u8 *, u32);
extern s32 func_0016D888(void *, s32, u8 *, u32);
extern s32 func_0016D958(void *, s32, u8 *, u32);
extern s32 func_0016D9A0(void *, s32, u8 *, u32);
extern s32 func_0016E168(void *, s32, u8 *, u32);
/* --- end of declarations from other files --- */

/* A transport connection with its message callbacks (0x84 to 0x90). */
typedef struct {
    TransportConnection base;
    void (*onData)(void *, u32, u8 *, u32);
    void (*onState)(void *);
    void (*onStatus)(void *, s32);
    void (*onAddress)(void *, s32, s32, s32, s32, u32, u8 *);
} TransportHandlers;

/* The client key table at D_001A1DE0 (only the entry used here). */
typedef struct {
    u8 pad00[0x2C];
    void (*setKey)(u32 id, u32 channel, u8 *key);
} ClientKeyApi;

extern ClientKeyApi *D_001A1DE0;

/* The address fields of a transport peer (0x10 and 0x14 in TransportPeer's padding). */
typedef struct {
    u8 pad00[4];
    s32 active;
    u8 pad08[8];
    u32 address;
    u32 port;
} PeerEndpoint;

extern u32 func_00151FA8(const char *);
extern s32 func_0016C908(TransportHandlers *, PeerEndpoint *);
extern s32 func_00152440(u8 *, u16 *);
extern s32 func_0016C710(TransportHandlers *);
extern s32 func_0016C5D8(u32);

/* localdecomp:start func_0016D650 */
s32 func_0016D650(void *arg, s32 type, u8 *data, u32 size)
{
    TransportHandlers *conn = arg;
    u16 value;
    u32 channel;
    u32 offset = 0;
    s32 id;

    if (type != 2 && type != 3 && type != 10) {
        return 2;
    }
    if (type == 10) {
        channel = 0xFFFF;
    } else {
        if (size <= offset + 1) {
            return 1;
        }
        func_00152440(data, &value);
        channel = value;
        data += 2;
        offset = 2;
    }
    if (conn->onData != 0) {
        id = conn->base.id;
        conn->onData(conn->base.context, channel, data, size - offset);
        if (func_0016C5D8(id) == 0) {
            return 0xB;
        }
    }
    return 0;
}
/* localdecomp:end func_0016D650 */
/* localdecomp:start func_0016D728 */
s32 func_0016D728(void *arg, s32 type, u8 *data, u32 size)
{
    TransportHandlers *conn = arg;
    s32 status;
    s32 id;

    if (size == 0) {
        return 1;
    }
    switch (data[0]) {
    case 0:
        status = 0;
        break;
    case 1:
        status = 1;
        break;
    case 2:
        status = 2;
        break;
    case 3:
        status = 3;
        break;
    case 4:
        status = 4;
        break;
    default:
        return 1;
    }
    if (conn->onStatus != 0) {
        id = conn->base.id;
        conn->onStatus(conn->base.context, status);
        if (func_0016C5D8(id) == 0) {
            return 0xB;
        }
    }
    return 0;
}
/* localdecomp:end func_0016D728 */
/* localdecomp:start func_0016D7C8 */
s32 func_0016D7C8(void *arg, s32 type, u8 *data, u32 size)
{
    TransportHandlers *conn = arg;
    u16 value;
    u32 channel = 0xFFFF;
    s32 result;

    if (type == 0x1B) {
        func_00152440(data, &value);
        data += 2;
        size -= 2;
        channel = value;
    }
    if (size != 0x40) {
        return 2;
    }
    D_001A1DE0->setKey(conn->base.id & 0x7FFFFFFF, channel, data);
    if (conn->base.state == 3) {
        result = func_0016C710(conn);
        if (result != 0) {
            return result;
        }
        conn->base.state = 4;
    }
    return 0;
}
/* localdecomp:end func_0016D7C8 */
/* localdecomp:start func_0016D888 */
s32 func_0016D888(void *arg, s32 type, u8 *data, u32 size)
{
    TransportHandlers *conn = arg;
    u16 port;
    s32 mode;
    PeerEndpoint *peer;
    u32 offset = 0;
    u8 *portData;
    s32 result;

    mode = conn->base.mode;
    if (mode != 1) {
        return 1;
    }
    peer = (PeerEndpoint *)conn->base.peers[1];
    if (peer == 0) {
        return 9;
    }
    if (size < 16) {
        return 1;
    }
    peer->address = func_00151FA8((char *)data + offset);
    offset += 16;
    portData = data + offset;
    if (size <= offset + 1) {
        return 1;
    }
    func_00152440(portData, &port);
    peer->port = port;
    if (peer->port == 0) {
        return 1;
    }
    peer->active = mode;
    result = func_0016C908(conn, peer);
    if (result == 0) {
        conn->base.state = 6;
    }
    return result;
}
/* localdecomp:end func_0016D888 */
/* localdecomp:start func_0016D958 */
s32 func_0016D958(void *arg, s32 type, u8 *data, u32 size)
{
    TransportHandlers *conn = arg;

    if (conn->onAddress != 0) {
        conn->onAddress(conn->base.context, data[0], data[1], data[2], data[3], size - 4, data = data + 4);
    }
    return 0;
}
/* localdecomp:end func_0016D958 */
/* localdecomp:start func_0016D9A0 */
/* The slots of D_001A1DE0 the debug service calls: two digests and two keyed digests. */
typedef struct {
    u8 pad00[0x64];
    s32 (*digest)(const void *data, u32 size, u8 *out, u32 outSize);
    s32 (*digestDefault)(const void *data, u32 size, u8 *out);
    s32 (*keyedDigest)(const u8 *key, u32 keySize, const void *data, u32 size, u8 *out, u32 outSize);
    s32 (*keyedDigestDefault)(const u8 *key, u32 keySize, const void *data, u32 size, u8 *out);
} DigestApi_16D9A0;

/* The answer: the request byte, its sequence and address, then the result words. */
typedef struct {
    u8 pad00[3];
    u8 op;
    u32 sequence;
    u32 address;
    u32 data[0x7D];
} DebugReply_16D9A0;

typedef struct {
    void *base;
    void *data;
} DebugBuffer_16D9A0;

extern u8 D_001A2AC0[];
extern s32 func_0016EA98();
extern s32 func_00152478(u8 *dst, u32 value);
extern s32 func_001524B0(u8 *src, u32 *value);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00169E08(s32 *count);
extern s32 func_00169FA8(s32 *outCount);
extern s32 func_0016A030(s32 *outCount);
extern s32 func_0016A0C8(s32 handle, ThreadStatus *output, u32 capacity, u32 *written);
extern s32 func_0016A1B0(void *context, s32 index, DebugBuffer_16D9A0 *entry);
extern s32 func_0016A250();
extern s32 func_0016A270(const char *path, const char *arguments, u32 *result);
extern s32 func_0016A410(u32 *code, u32 size);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);

/* The debug service on channel 29: memory reads and searches, digests of memory or of the
   files named by keys "4" and "5", the thread list and the counters, each answered with
   the request byte, its sequence and address. */
s32 func_0016D9A0(void *conn, s32 type, u8 *data, u32 size) {
    DebugReply_16D9A0 reply;
    DebugBuffer_16D9A0 entry;
    u32 sequence;
    u32 address;
    u32 length;
    u32 count;
    u32 *out;
    u8 *msg;
    u32 op;
    u32 n;
    s32 decode = 0;
    u32 skip;
    u32 i;
    u32 j;
    u8 *found;

    if (size < 13) {
        return 0;
    }
    op = *data++;
    func_001524B0(data, &sequence);
    data += 4;
    func_001524B0(data, &address);
    data += 4;
    size -= 13;
    func_001524B0(data, &length);
    data += 4;
    n = 9;
    msg = &reply.op;
    out = reply.data;
    *msg = op;
    count = 0;
    skip = 0;
    reply.sequence = sequence;
    reply.address = address;
    out[0] = 16;
    switch (op) {
    case 0:
        {
            u32 max = 0x1F3;
            u32 t = length;
            t = t < 0x1F3 ? t : max;
            length = t;
            out[0] = length;
        }
        func_0011D380(out + 1, (void *)address, length);
        n = length + 13;
        break;
    case 1:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->digest((void *)address, length, (u8 *)(out + 1), 16);
        break;
    case 2:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->digestDefault((void *)address, length, (u8 *)(out + 1));
        break;
    case 3:
        func_00169FA8((s32 *)&count);
        n = 13;
        out[0] = count;
        break;
    case 4:
        func_0016A030((s32 *)&count);
        n = 13;
        out[0] = count;
        break;
    case 5:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigest(data, size, (void *)address, length, (u8 *)(out + 1), 16);
        break;
    case 6:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigestDefault(data, size, (void *)address, length, (u8 *)(out + 1));
        break;
    case 8:
        out[0] = 4;
        out[1] = (u32)D_001A2AC0;
        n = 17;
        break;
    case 9:
        out[0] = 4;
        out[1] = (u32)func_0016EA98;
        n = 17;
        break;
    case 10:
        func_00169E08((s32 *)&count);
        n = 13;
        out[0] = count;
        break;
    case 11:
        func_0016A0C8(address, (ThreadStatus *)(out + 1), 0x1F3, &count);
        out[0] = count;
        n = count + 13;
        break;
    case 12:
        *out++ = 4;
        found = 0;
        for (i = 0, j = 0; i < length && j < size; i++, j++) {
            if (((u8 *)address)[i] != data[j]) {
                j = 0;
                found = 0;
            } else if (found == 0) {
                found = (u8 *)address + i;
            }
        }
        *out = (u32)found;
        n = 17;
        break;
    case 18:
        func_0016A270("4", (char *)data, &address);
        func_0016A270("5", (char *)data, &length);
        decode = 1;
    case 13:
        {
            u32 max = 0x1F3;
            length = length < max ? length : max;
        }
        func_00152478((u8 *)out++, length);
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            func_0011D380(out, entry.data, length);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, length);
        }
        n = length + 13;
        break;
    case 19:
        func_0016A270("4", (char *)data, &address);
        func_0016A270("5", (char *)data, &length);
        decode = 1;
    case 14:
        func_00152478((u8 *)out++, 16);
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->digest(entry.data, length, (u8 *)out, 16);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n = 29;
        break;
    case 20:
        func_0016A270("4", (char *)data, &address);
        func_0016A270("5", (char *)data, &length);
        decode = 1;
    case 15:
        func_00152478((u8 *)out++, 16);
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->digestDefault(entry.data, length, (u8 *)out);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n = 29;
        break;
    case 21:
        func_0016A270("4", (char *)data, &address);
        func_0016A270("5", (char *)data, &length);
        while (data[skip] != 0) {
            skip++;
            if (skip >= size) {
                func_0011D534(out, 0, 16);
                n = 25;
                break;
            }
        }
        skip++;
        decode = 1;
    case 16:
        func_00152478((u8 *)out++, 16);
        n += 4;
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigest(data + skip, size - skip, entry.data, length, (u8 *)out, 16);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n += 16;
        break;
    case 22:
        func_0016A270("4", (char *)data, &address);
        func_0016A270("5", (char *)data, &length);
        while (data[skip] != 0) {
            skip++;
            if (skip >= size) {
                func_0011D534(out, 0, 16);
                n = 25;
                break;
            }
        }
        skip++;
        decode = 1;
    case 17:
        func_00152478((u8 *)out++, 16);
        n += 4;
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigestDefault(data + skip, size - skip, entry.data, length, (u8 *)out);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n += 16;
        break;
    case 23:
        func_0016A270("3", 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 24:
        func_0016A270("4", (char *)data, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 25:
        func_0016A270("5", (char *)data, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 26:
        func_0016A270("2", 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 27:
        func_0016A270("0", 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 28:
        func_0016A270("1", 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    default:
        out[0] = 0;
        n = 13;
        break;
    }
    func_0016CA28(conn, 0x1D, 0xFFFF, msg, n, 0);
    return 0;
}
/* localdecomp:end func_0016D9A0 */
/* localdecomp:start func_0016E168 */
extern s32 func_001524B0(u8 *src, u32 *value);
extern void *func_0011D380(void *, const void *, u32);

s32 func_0016E168(void *self, s32 id, u8 *data, u32 size) {
    u32 address;
    u32 length;

    if (size < 9) {
        return 0;
    }
    func_001524B0(data, &address);
    func_001524B0(data + 4, &length);
    if (length != size - 8) {
        return 0;
    }
    func_0011D380((void *)address, data + 8, length);
    return 0;
}
/* localdecomp:end func_0016E168 */
