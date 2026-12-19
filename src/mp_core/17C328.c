#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017C328(PeerState *, ClientVisitor, PeerSlot *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017C328 */
extern s32 func_00177B70(PeerState *peer, ClientVisitor visit, PeerSlot *slot);
s32 func_0017C328(PeerState *peer, ClientVisitor visit, PeerSlot *slot)
{
    return func_00177B70(peer, visit, slot);
}
/* localdecomp:end func_0017C328 */
