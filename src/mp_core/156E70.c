#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00156E70 */
s32 func_00156E70(DmeRequest *peer, u32 *address, u32 *port) {
    if (!peer) {
        return 2;
    }
    if (peer->pending) {
        return 7;
    }
    if (!address) {
        return 2;
    }
    if (!port) {
        return 2;
    }
    *address = peer->externalAddress;
    *port = peer->externalPort;
    return 0;
}
/* localdecomp:end func_00156E70 */
