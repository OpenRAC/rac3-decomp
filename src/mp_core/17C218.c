#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017C218(PeerState *, PeerParamsBlock *);
/* --- end of declarations from other files --- */

extern LobbyNode *func_00177DF0(PeerState *, PeerParamsBlock *);

/* localdecomp:start func_0017C218 */
s32 func_0017C218(PeerState *state, PeerParamsBlock *params) {
    return func_00177DF0(state, params) ? 0 : -1;
}
/* localdecomp:end func_0017C218 */
