#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016CC58(TransportConnection *, TransportPeer *);
/* --- end of declarations from other files --- */

extern void *D_001A2AB4;
extern s32 func_00151BB0(DmeRing *, u32 *);
extern s32 func_0016E288(TransportPeer *);
extern s32 func_00151A30(DmeRing *, s32, u8 *);
typedef struct {
    u8 type;
    u16 length;
} TransportHeader;
extern s32 func_00151CE0(DmeRing *, s32 *);
extern s32 func_00151B28(DmeRing *, u32 *);
extern s32 func_00151C00(DmeRing *, u8 **);
extern s32 func_00152440(u8 *, u16 *);
extern s32 func_0016CDD8(TransportConnection *, TransportPeer *, u32, u8 *, u32);
extern s32 func_001516A8(DmeRing *, u32);

/* localdecomp:start func_0016CBA8 */
s32 func_0016CBA8(TransportPeer *ctx, u32 required) {
    u32 available = 0;
    s32 result;

    func_00151BB0(&ctx->outgoing, &available);
    if (available < required) {
        result = func_0016E288(ctx);
        if (result != 0) {
            return result;
        }
        if (func_00151A30(&ctx->outgoing, 1, D_001A2AB4) != 0) {
            return 0x15;
        }
        func_00151BB0(&ctx->outgoing, &available);
        if (available < required) {
            return 0x14;
        }
    }
    return 0;
}
/* localdecomp:end func_0016CBA8 */

/* localdecomp:start func_0016CC58 */
s32 func_0016CC58(TransportConnection *ctx, TransportPeer *conn) {
    u8 *data = 0;
    u32 available = 0;
    s32 pending;
    TransportHeader header;
    DmeRing *stream;
    u32 initialState;
    u32 packetSize;
    s32 status;

    if (ctx->id != conn->id) {
        return 2;
    }
    stream = &conn->incoming;
    func_00151CE0(stream, &pending);
    if (pending != 0 && func_00151A30(stream, 1, D_001A2AB4) != 0) {
        return 21;
    }
    func_00151B28(stream, &available);
    if (available >= 3) {
        initialState = ctx->state;
        for (;;) {
            if (func_00151C00(stream, &data) != 0) {
                return 21;
            }
            header.type = *data;
            func_00152440(&data[1], &header.length);
            packetSize = 3 + header.length;
            if (header.length != 0) {
                if (header.type & 0x80)
                    packetSize += 4;
            }
            if (available < packetSize)
                break;
            status = func_0016CDD8(ctx, conn, header.type, data += 3, header.length);
            if (status != 0) {
                return status;
            }
            if (func_001516A8(stream, packetSize) != 0) {
                return 21;
            }
            func_00151B28(stream, &available);
            if (available < 3 || initialState != ctx->state)
                break;
        }
    }
    return 0;
}
/* localdecomp:end func_0016CC58 */
