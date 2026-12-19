#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void func_0017BDD8(u32, void *);
extern void func_00176300(PeerState *);

/* localdecomp:start func_00175F18 */
void func_00175F18(u32 *state) {
    if (state[24]) {
        func_0017BDD8(state[23], (void *)state[24]);
        state[24] = 0;
        state[36] = 0;
    }
    func_00176300((PeerState *)state);
}
/* localdecomp:end func_00175F18 */
