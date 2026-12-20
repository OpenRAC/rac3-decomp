/* Near miss of func_0016CDD8 (src/mp_core/16CDD8.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 4 diff (tools/check.py --target mp_core).
   What differs: in the type 3/0x1B arm of the reliable header, conn->id gets $v0 and the
   onReliable pointer $t1 where retail has $t0 and $v0 (the same kind of swap as
   func_0016D4D0's near miss in this file); everything else, the jump table and the case
   order included, matches. The case bodies must come in this order (retail's block order),
   not in the order of their numbers. Same 4 with the mask first, `&data[2]`, the table in a
   local, an inline id helper, `(*api->f)(...)`, an unprototyped pointer and the literal
   0xFFFF for port; the negated test with the arms swapped gives 32. */
#include "structs/mp_dme_item.h"

/* The client table at D_001A1DE0 (the two entries used here). */
typedef struct {
    u8 pad00[0x24];
    void (*onControl)(u32 id, u32 client, u8 *data);
    u8 pad28[0x40 - 0x28];
    void (*onReliable)(u32 id, u32 port, u32 sequence, u8 *data, u32 size);
} ClientDispatchApi;

/* The transport peer's ack count at 0x38 (TransportPeer's padding). */
typedef struct {
    u8 pad00[8];
    s32 id;
    s32 state;
    u8 pad10[0x28];
    s32 pending;
} TransportPeerState;

typedef s32 (*TransportHandler)(TransportConnection *, s32, u8 *, u32);

extern ClientDispatchApi *D_001A1DE0;
extern s32 func_001524B0(u8 *src, u32 *value);
extern s32 func_0016D080(TransportConnection *, s32, u8 *, u32);
extern s32 func_0016D4D0(TransportConnection *, s32, u8 *, u32);
extern s32 func_0016D650(void *, s32, u8 *, u32);
extern s32 func_0016D728(void *, s32, u8 *, u32);
extern s32 func_0016D7C8(void *, s32, u8 *, u32);
extern s32 func_0016D888(TransportConnection *, s32, u8 *, u32);
extern s32 func_0016D958(TransportConnection *, s32, u8 *, u32);
extern s32 func_0016D2E0(TransportConnection *, TransportPeer *, u8 *, u32);
extern s32 func_0016D438(TransportConnection *, TransportPeer *, u8 *, u32);
extern s32 func_0016D9A0(TransportPeer *, s32, u8 *, u32);
extern s32 func_0016E168(void *, s32, u8 *, u32);

s32 func_0016CDD8(TransportConnection *conn, TransportPeer *peer, u32 type, u8 *data, u32 size)
{
    u32 sequence;
    u32 port;
    s32 reliable;
    TransportHandler handler;
    s32 result;

    result = 0;
    reliable = ((s32)type >> 7) & 1;
    type &= 0x7F;
    sequence = 0;
    if (conn->id != ((TransportPeerState *)peer)->id) {
        return 2;
    }
    if (reliable && size != 0) {
        func_001524B0(data, &sequence);
        data += 4;
        if (((TransportPeerState *)peer)->state != 1) {
            return 0x1B;
        }
        if (sequence == 0) {
            return 0x1C;
        }
        if (type == 3 || type == 0x1B) {
            port = 0;
            func_00152440(data, (u16 *)&port);
            port = 0xFFFF;
            D_001A1DE0->onReliable(conn->id & 0x7FFFFFFF, port, sequence, data + 2, size - 2);
        } else {
            D_001A1DE0->onReliable(conn->id & 0x7FFFFFFF, 0xFFFF, sequence, data, size);
        }
    }
    handler = 0;
    switch (type) {
    case 26:
        handler = (TransportHandler)func_0016D438;
        break;
    case 6:
    case 7:
        handler = func_0016D080;
        break;
    case 24:
        handler = func_0016D888;
        break;
    case 25:
        if (conn->state == 6) {
            handler = (TransportHandler)func_0016D2E0;
        }
        break;
    case 8:
    case 9:
        handler = func_0016D4D0;
        break;
    case 2:
    case 3:
    case 10:
        if (conn->state == 8) {
            handler = (TransportHandler)func_0016D650;
        }
        break;
    case 5:
        ((TransportPeerState *)peer)->pending--;
        break;
    case 17:
        handler = (TransportHandler)func_0016D728;
        break;
    case 19:
    case 27:
        handler = (TransportHandler)func_0016D7C8;
        break;
    case 20:
        D_001A1DE0->onControl(conn->id & 0x7FFFFFFF, conn->id, data);
        break;
    case 28:
        handler = func_0016D958;
        break;
    case 29:
        result = func_0016D9A0(peer, type, data, size);
        break;
    case 30:
        handler = (TransportHandler)func_0016E168;
        break;
    default:
        result = 3;
        break;
    }
    if (handler != 0) {
        result = handler(conn, type, data, size);
    }
    return result;
}
