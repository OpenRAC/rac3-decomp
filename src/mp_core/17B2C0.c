#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_0017B2C0 */
LobbyNode *func_0017B2C0(PeerState *context) {
    LobbyNode *link = 0;

    func_00152150(&link, sizeof(*link));
    if (link) {
        link->next = link->prev = link;
        link->context = context;
        link->field18 = 0;
    }
    return link;
}
/* localdecomp:end func_0017B2C0 */
