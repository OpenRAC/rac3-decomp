#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004D7740.c, which this file was cut from */
extern void bio_ctrl(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

/* localdecomp:start func_L39_004DAF40 */
typedef struct BioChainNode {
    /* 0x00 */ char pad[0x24];
    /* 0x24 */ struct BioChainNode *next;
    /* 0x28 */ struct BioChainNode *prev;
} BioChainNode;

/* Append child to the chain at head, notify the filter and return the new head. */
BioChainNode *bio_push(BioChainNode *head, BioChainNode *child) {
    BioChainNode *tail;
    if (head == 0) return child;
    tail = head;
    while (tail->next != 0) tail = tail->next;
    tail->next = child;
    if (child != 0) child->prev = tail;
    bio_ctrl((s32)head, 6, 0, 0);
    return head;
}
/* localdecomp:end func_L39_004DAF40 */

/* localdecomp:start func_L39_004DAFC0 */
/* Detach bio from its neighbours and return the following BIO or null. */
void *bio_pop(void *bio) {
    BioChainNode *node = bio;
    BioChainNode *next;

    if (node == 0) return 0;
    next = node->next;
    if (node->prev != 0) node->prev->next = next;
    if (node->next != 0) node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
    bio_ctrl((s32)node, 7, 0, 0);
    return next;
}
/* localdecomp:end func_L39_004DAFC0 */
