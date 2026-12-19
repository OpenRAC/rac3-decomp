#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017C200(PeerState *, u32, PeerRecord *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017C200 */
extern s32 func_00177CC0(PeerState *peer, u32 index, PeerRecord *out);
s32 func_0017C200(PeerState *peer, u32 index, PeerRecord *out)
{
    return func_00177CC0(peer, index, out);
}
/* localdecomp:end func_0017C200 */
