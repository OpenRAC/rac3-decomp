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
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016D888);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016D958);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016D9A0);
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
