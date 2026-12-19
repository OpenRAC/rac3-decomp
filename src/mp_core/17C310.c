#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017C310(PeerState *, ChannelVisitor, PeerSlot *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017C310 */
extern s32 func_00177AD8(PeerState *peer, ChannelVisitor visit, PeerSlot *slot);
s32 func_0017C310(PeerState *peer, ChannelVisitor visit, PeerSlot *slot)
{
    return func_00177AD8(peer, visit, slot);
}
/* localdecomp:end func_0017C310 */
