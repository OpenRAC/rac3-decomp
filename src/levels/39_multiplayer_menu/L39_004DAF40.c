#include "common.h"

/* declared by functions of L39_004D7740.c, which this file was cut from */
extern void func_L39_004DAE48(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);

/* localdecomp:start func_L39_004DAF40 */
typedef struct BioPushView_004DAF40 { char pad[0x24]; struct BioPushView_004DAF40 *next; struct BioPushView_004DAF40 *prev; } BioPushView_004DAF40;

/* bio_push: Append child to the chain at head, notify the filter and return the new head. */
BioPushView_004DAF40 *func_L39_004DAF40(BioPushView_004DAF40 *head, BioPushView_004DAF40 *child) {
    BioPushView_004DAF40 *tail;
    if (head == 0) return child;
    tail = head;
    while (tail->next != 0) tail = tail->next;
    tail->next = child;
    if (child != 0) child->prev = tail;
    func_L39_004DAE48((s32)head, 6, 0, 0);
    return head;
}
/* localdecomp:end func_L39_004DAF40 */

/* localdecomp:start func_L39_004DAFC0 */
/* bio_pop: Detach bio from its neighbours and return the following BIO or null. */
void *func_L39_004DAFC0(void *bio) {
    BioPushView_004DAF40 *node = bio;
    BioPushView_004DAF40 *next;

    if (node == 0) return 0;
    next = node->next;
    if (node->prev != 0) node->prev->next = next;
    if (node->next != 0) node->next->prev = node->prev;
    node->next = 0;
    node->prev = 0;
    func_L39_004DAE48((s32)node, 7, 0, 0);
    return next;
}
/* localdecomp:end func_L39_004DAFC0 */
