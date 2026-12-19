#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern ChannelLink *func_0017B730(ChannelChain *chain, s32 id);
extern ChannelLink *func_0017B730(ChannelChain *, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017B730 */
ChannelLink *func_0017B730(ChannelChain *chain, s32 id) {
    ChannelLink *link = chain->head;

    while (link) {
        if (link->info->payload.params.id == id) {
            return link;
        }
        link = link->next;
        if (link == chain->head) {
            link = 0;
        }
    }
    return 0;
}
/* localdecomp:end func_0017B730 */
