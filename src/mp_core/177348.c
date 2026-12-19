#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern PeerLink *func_00177348(PeerState *, PeerLink *);
/* --- end of declarations from other files --- */

extern void func_001790C8(PeerLink *item);

/* localdecomp:start func_00177348 */
PeerLink *func_00177348(PeerState *peer, PeerLink *item) {
    if (item) {
        if (item == peer->channels) {
            peer->channels = 0;
        } else {
            func_001790C8(item);
        }
    }
    return item;
}
/* localdecomp:end func_00177348 */
