#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017B0F8(ChannelOwner *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017B0F8 */
void func_0017B0F8(ChannelOwner *owner, u32 id) {
    ChannelLink *link = owner->chain.head;
    ChannelLink *first = link;

    while (link) {
        u32 i;

        for (i = 0; i < 4; i++) {
            if (link->slots[i] == id) {
                link->slots[i] = 0xFFFF;
            }
        }
        link = link->next;
        if (link == first) {
            link = 0;
        }
    }
}
/* localdecomp:end func_0017B0F8 */
