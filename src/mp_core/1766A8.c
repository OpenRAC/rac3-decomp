#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00177580(PeerState *, s32, void *, s32);

/* localdecomp:start func_001766A8 */
s32 func_001766A8(PeerState *receiver, u32 now) {
    u8 buffer[0x800];
    s32 source = 0;
    s32 count;
    s32 total = 0;

    do {
        count = receiver->receive(receiver, &source, buffer, 0x800);
        total = (s32)((u32)total + (u32)count);
        if (count > 0) {
            func_00177580(receiver, source, buffer, count);
            receiver->lastReceive = now;
        } else if (total == 0 && receiver->active) {
            func_00177580(receiver, source, buffer, -1);
        }
        if (count < 0x800 && (count <= 0 || source != 0x3F))
            break;
    } while (count > 0);

    if (total == 0 && receiver->active && (s32)(now - receiver->lastReceive) > 1500) {
        func_00177580(receiver, receiver->peer, buffer, 0);
    }
    return total;
}
/* localdecomp:end func_001766A8 */
