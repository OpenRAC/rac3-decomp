#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017BDD8(u32, void *);
extern void func_0017BDD8(u32 address, void *item);
/* --- end of declarations from other files --- */

typedef struct ResourceLink ResourceLink;
typedef struct PoolItem PoolItem;
struct ResourceLink {
    ResourceLink *prev;
    ResourceLink *next;
    u32 unknown08;
    PoolItem *item;
};
typedef struct {
    u8 pad00[0x18];
    s32 activeCount;
    s32 freeCount;
    s32 enabled;
    ResourceLink *active;
    ResourceLink *freeList;
    PoolItem *current;
} ResourcePool;
extern s32 func_001785D8(void *);

/* localdecomp:start func_0017BDD8 */
void func_0017BDD8(u32 address, void *item) {
    ResourcePool *pool = (ResourcePool *)address;
    ResourceLink *node;
    ResourceLink *head;

    if (item == 0) {
        return;
    }
    if (func_001785D8(item) == 1) {
        if (item == pool->current)
            pool->enabled = 0;
        return;
    }

    node = pool->active;
    if (node == 0) {
        return;
    }
    while (node->item != item) {
        node = node->next;
        if (node == pool->active)
            node = 0;
        if (node == 0) {
            return;
        }
    }
    if (node == 0) {
        return;
    }

    node->next->prev = node->prev;
    node->prev->next = node->next;
    if (--pool->activeCount <= 0)
        pool->active = 0;
    else if (node == pool->active)
        pool->active = node->next;

    head = pool->freeList;
    if (head == 0) {
        node->next = node;
        node->prev = node;
        pool->freeList = node;
    } else {
        node->next = head;
        node->prev = pool->freeList->prev;
        head->prev = node;
        node->prev->next = node;
    }
    pool->freeCount++;
}
/* localdecomp:end func_0017BDD8 */
