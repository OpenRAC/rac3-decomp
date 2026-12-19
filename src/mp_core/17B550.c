#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_0017B550 */
ChannelLink *func_0017B550(LobbyNode *owner) {
    ChannelLink *node = 0;
    u32 i;

    func_00152150(&node, sizeof(ChannelLink));
    if (node != 0) {
        node->info = owner;
        node->prev = node;
        node->next = node;
        for (i = 0; i < 4; i++) {
            node->slots[i] = 0xFFFF;
        }
    }
    return node;
}
/* localdecomp:end func_0017B550 */
