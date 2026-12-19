#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00177A10(PeerState *, s32);
extern void func_0017ACE8(PeerRoom *);

/* localdecomp:start func_001765D8 */
void func_001765D8(PeerState *peer) {
    if (peer->current > 0) {
        func_00177A10(peer, peer->current);
    }
    if (peer->channels) {
        func_0017ACE8(peer->channels);
    }
    peer->flags &= ~2;
}
/* localdecomp:end func_001765D8 */
