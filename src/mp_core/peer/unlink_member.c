#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void peer_unlink_member(LobbyNode **, u32);
extern s32 peer_chain_count(void *);
extern s32 peer_chain_count(void *p);
/* --- end of declarations from other files --- */

extern LobbyNode *peer_lookup_member(LobbyNode *, u32);
extern void peer_free_member(LobbyNode *);

/* localdecomp:start peer_unlink_member */
/* peer_unlink_member: Remove and free id in the member ring, advancing head if necessary. */
void peer_unlink_member(LobbyNode **head, u32 id) {
    LobbyNode *node = peer_lookup_member(*head, id);

    if (node == 0) {
        return;
    }

    if (node == *head)
        *head = node == node->next ? 0 : node->next;

    node->prev->next = node->next;
    node->next->prev = node->prev;
    peer_free_member(node);
}
/* localdecomp:end peer_unlink_member */

/* localdecomp:start peer_lookup_member */
/* peer_lookup_member: Walk from first and return the member with id or null after one circuit. */
LobbyNode * peer_lookup_member(LobbyNode *first, u32 id) {
    LobbyNode *node = first;

    while (node && node->payload.params.id != id) {
        node = node->next;
        if (node == first) {
            node = 0;
        }
    }
    return node;
}
/* localdecomp:end peer_lookup_member */

LINKER_REMNANT("asm/mp_core/remnants", func_0017B698);
LINKER_REMNANT("asm/mp_core/remnants", func_0017B6A0);

extern ChannelLink *peer_find_member_link(ChannelChain *, s32);
extern ChannelLink *peer_allocate_member_link(LobbyNode *);

/* localdecomp:start peer_append_member */
/* peer_append_member: Link item at the tail of list unless the member is already present. */
void peer_append_member(ChannelChain *list, LobbyNode *item) {
    ChannelLink *node;

    if (peer_find_member_link(list, item->payload.params.id)) {
        return;
    }

    node = peer_allocate_member_link(item);
    if (!list->head)
        list->head = node;

    node->next = list->head;
    node->prev = list->head->prev;
    list->count++;
    node->next->prev = node;
    node->prev->next = node;
}
/* localdecomp:end peer_append_member */

/* localdecomp:start peer_find_member_link */
/* peer_find_member_link: Return the link for id in chain or null. */
ChannelLink *peer_find_member_link(ChannelChain *chain, s32 id) {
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
/* localdecomp:end peer_find_member_link */

/* localdecomp:start peer_chain_count */
/* peer_chain_count: Return the number of member links in chain. */
s32 peer_chain_count(void *chain) {
    return *(s32 *)((u8 *)chain + 0x0);
}
/* localdecomp:end peer_chain_count */
