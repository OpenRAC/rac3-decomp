#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 dme_heap_calloc(void *, unsigned long);

/* localdecomp:start peer_allocate_member_link */
/* peer_allocate_member_link: Return a new circular link for owner with four empty exclusions, or
 * null. */
ChannelLink *peer_allocate_member_link(LobbyNode *owner) {
    ChannelLink *node = 0;
    u32 routeIndex;

    dme_heap_calloc(&node, sizeof(ChannelLink));
    if (node != 0) {
        node->info = owner;
        node->prev = node;
        node->next = node;
        for (routeIndex = 0; routeIndex < 4; routeIndex++) {
            node->slots[routeIndex] = 0xFFFF;
        }
    }
    return node;
}
/* localdecomp:end peer_allocate_member_link */

extern s32 dme_heap_free(void *);

/* localdecomp:start peer_free_member_link */
/* peer_free_member_link: Release link after it has been detached from a channel. */
void peer_free_member_link(void *link) {
    if (link) {
        dme_heap_free(&link);
    }
}
/* localdecomp:end peer_free_member_link */
TEXT_FILL(1);
