#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017B7F0(ChannelChain *);
extern void func_0017B780(ChannelChain *, s32);
/* --- end of declarations from other files --- */

extern ChannelLink *func_0017B730(ChannelChain *, s32);
extern void func_0017B5C8(void *);
typedef struct {
    s32 first;
    s32 second;
    u8 pad08[0x28];
} StreamLink;
extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_0017B780 */
void func_0017B780(ChannelChain *chain, s32 id) {
    ChannelLink *link = func_0017B730(chain, id);

    if (link) {
        if (link == chain->head) {
            chain->head = link == link->next ? 0 : link->next;
        }
        link->prev->next = link->next;
        link->next->prev = link->prev;
        func_0017B5C8(link);
        chain->count--;
    }
}
/* localdecomp:end func_0017B780 */

/* localdecomp:start func_0017B7F0 */
void func_0017B7F0(ChannelChain *chain) {
    while (chain->head) {
        func_0017B780(chain, chain->head->info->payload.params.id);
    }
}
/* localdecomp:end func_0017B7F0 */
TEXT_FILL(1);

/* localdecomp:start func_0017B840 */
StreamLink *func_0017B840(s32 first, s32 second) {
    StreamLink *link = 0;

    func_00152150(&link, sizeof(*link));
    if (link) {
        link->first = first;
        link->second = second;
    }
    return link;
}
/* localdecomp:end func_0017B840 */
