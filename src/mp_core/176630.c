#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_001771D0(PeerState *ctx, void *buffer, s32 capacity, u32 *outAddress, u32 *outPort);
extern s32 func_00176BE0(PeerState *ctx, u32 address, u32 port, u8 *buffer, s32 length);

/* localdecomp:start func_00176630 */
s32 func_00176630(PeerState *ctx) {
    u8 buffer[0x500];
    u32 address;
    u32 port = 0;
    s32 length;
    s32 result = 0;

    for (;;) {
        length = func_001771D0(ctx, buffer, sizeof(buffer), &address, &port);
        if (length < 0) {
            result = -1;
            break;
        }
        if (length == 0) {
            break;
        }
        if (func_00176BE0(ctx, address, port, buffer, length) != 0) {
            result = -1;
            break;
        }
    }
    return result;
}
/* localdecomp:end func_00176630 */
