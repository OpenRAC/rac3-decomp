#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_00177330(s32 *, s32);
extern PeerRoom *func_00177868(PeerState *);

/* localdecomp:start func_00177FF0 */
u32 func_00177FF0(PeerState *peer) {
    if (peer->current > 0) {
        func_00177330((s32 *)peer, peer->current);
    }
    if (func_00177868(peer)) {
        peer->flags |= 8;
    } else {
        peer->flags &= ~8;
    }
    return peer->flags;
}
/* localdecomp:end func_00177FF0 */
