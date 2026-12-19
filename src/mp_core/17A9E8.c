#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017A9E8(u32 *);
/* --- end of declarations from other files --- */

extern void func_0017AA18(PeerRoom *);

/* localdecomp:start func_0017A9E8 */
s32 func_0017A9E8(u32 *state) {
    func_0017AA18((PeerRoom *)state);
    return state[26] ? 0 : -1;
}
/* localdecomp:end func_0017A9E8 */
