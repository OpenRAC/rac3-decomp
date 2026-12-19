#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern ChannelLink *func_0017B730(ChannelChain *, s32);
extern ChannelLink *func_0017B550(LobbyNode *);

/* localdecomp:start func_0017B6B0 */
void func_0017B6B0(ChannelChain *list, LobbyNode *item) {
    ChannelLink *node;

    if (func_0017B730(list, item->payload.params.id)) {
        return;
    }

    node = func_0017B550(item);
    if (!list->head)
        list->head = node;

    node->next = list->head;
    node->prev = list->head->prev;
    list->count++;
    node->next->prev = node;
    node->prev->next = node;
}
/* localdecomp:end func_0017B6B0 */
