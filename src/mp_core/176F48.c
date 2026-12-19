#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern LobbyNode *func_0017B668(LobbyNode *, u32);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00177080(PeerState *, const void *, s32, u32, u32);
extern PeerTransportApi *D_001A1B78;
extern u32 D_0023FFE8;
extern u32 D_0023FFEC;

/* localdecomp:start func_00176F48 */
s32 func_00176F48(PeerState *ctx, u32 id, const void *header, const void *data, u32 size) {
    u8 buffer[0x500];
    LobbyNode *state;
    u32 length;
    s32 result = 0;

    state = func_0017B668(ctx->entries, id);
    if (size + 8 > sizeof(buffer)) {
        return -1;
    }
    if (!state) {
        return -1;
    }

    length = 8;
    __builtin_memcpy(buffer, header, 8);
    func_0011D380(buffer + length, data, size);
    length += size;

    if (state->payload.params.field04 && state->mode < 2) {
        if (!state->payload.params.field0C) {
            return -1;
        }
        if (length != func_00177080(ctx, buffer, length, state->payload.params.field04, state->payload.params.field0C))
            result = -1;
    }
    if (state->payload.params.field00 && (state->mode == 2 || state->mode == 0)) {
        if (!state->payload.params.field08) {
            return -1;
        }
        if (length != func_00177080(ctx, buffer, length, state->payload.params.field00, state->payload.params.field08))
            result = -1;
    }
    return result;
}
/* localdecomp:end func_00176F48 */

/* localdecomp:start func_00177080 */
s32 func_00177080(PeerState *connection, const void *data, s32 length, u32 address, u32 port) {
    if (D_001A1B78->send(connection->handle, address, port, data, (u16)length)) {
        D_0023FFEC += length;
        return -1;
    }
    D_0023FFE8 += length;
    return length;
}
/* localdecomp:end func_00177080 */
