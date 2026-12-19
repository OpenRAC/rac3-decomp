#include "structs/mp_dme_item.h"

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

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016CDD8);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016D080);
/* localdecomp:start func_0016D2E0 */
s32 func_0016D2E0(TransportConnection *conn, TransportPeer *peer, u8 *data, u32 size)
{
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
s32 func_0016D438(TransportConnection *conn, TransportPeer *peer, u8 *data, u32 size)
{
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
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0016D4D0);
