#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001781C8(PeerState *peer, u16 first, s32 target, u16 second);
/* --- end of declarations from other files --- */

extern void func_001794F0(void *, u8 *, s32, s32);
extern s32 func_00176F48(PeerState *, s32, u8 *, void *, u32);

/* localdecomp:start func_001781C8 */
s32 func_001781C8(PeerState *peer, u16 first, s32 target, u16 second) {
    u8 header[16];
    u16 payload[2];

    payload[0] = first;
    payload[1] = second;
    func_001794F0(peer->channels, header, 18, sizeof(payload));
    return func_00176F48(peer, target, header, payload, sizeof(payload));
}
/* localdecomp:end func_001781C8 */
