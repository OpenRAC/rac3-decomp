#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017C2D0(PeerState *, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017C2D0 */
extern s32 func_00177580(PeerState *peer, s32 opcode, void *first, s32 second);
s32 func_0017C2D0(PeerState *peer, s32 opcode, s32 first, s32 second)
{
    return func_00177580(peer, opcode, (void *)first, second);
}
/* localdecomp:end func_0017C2D0 */
