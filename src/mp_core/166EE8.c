#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166EE8(DmeEndpointState *, DmeRemote *);
extern s32 func_00166EE8();
/* --- end of declarations from other files --- */

extern s32 func_001693A8(DmeEndpointState *, DmeRemote *);

/* localdecomp:start func_00166EE8 */
s32 func_00166EE8(DmeEndpointState *context, DmeRemote *peer) {
    if (!context) {
        return 1;
    }
    if (!peer) {
        return 3;
    }
    if (peer->state != 7) {
        return 4;
    }
    peer->state = 4;
    func_001693A8(context, peer);
    return 0;
}
/* localdecomp:end func_00166EE8 */
