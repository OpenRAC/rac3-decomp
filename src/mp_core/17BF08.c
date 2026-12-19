#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017C058(u32, void *);
extern void *func_0017BF08();
/* --- end of declarations from other files --- */

typedef struct Node_17BF08 {
    struct Node_17BF08 *prev;
    struct Node_17BF08 *next;
    u8 pad08[4];
    void *stream;
} Node_17BF08;

typedef struct {
    u8 pad00[4];
    s32 capacity;
    s32 active;
    s32 idle;
    Node_17BF08 *activeList;
    Node_17BF08 *idleList;
} Cache_17BF08;

extern s32 func_00152150(void *pointer, s32 size);
extern s32 func_001521C0(void *pointer);
extern ChannelSet *func_0017C4B8(void);
extern void func_0017C560(ChannelSet *set);

/* localdecomp:start func_0017BF08 */
void *func_0017BF08(Cache_17BF08 *cache) {
    Node_17BF08 *node = 0;
    Node_17BF08 *link;
    void *stream = 0;

    if (cache->idleList == 0) {
        if (cache->active < cache->capacity) {
            func_00152150(&node, sizeof(Node_17BF08));
            if (node != 0) {
                node->stream = func_0017C4B8();
                if (node->stream == 0) {
                    func_001521C0(&node);
                    node = 0;
                }
            }
        }
    } else {
        node = cache->idleList->prev;
        if (node == cache->idleList) {
            cache->idleList = 0;
        } else {
            cache->idleList->prev = node->prev;
            cache->idleList->prev->next = cache->idleList;
        }
        cache->idle--;
    }
    if (node != 0) {
        if (cache->activeList == 0) {
            link = node;
            link->next = link;
            link->prev = link;
            cache->activeList = node;
        } else {
            node->next = cache->activeList;
            node->prev = cache->activeList->prev;
            node->next->prev = node;
            node->prev->next = node;
        }
        cache->active++;
        stream = node->stream;
        func_0017C560(stream);
    }
    return stream;
}
/* localdecomp:end func_0017BF08 */
/* localdecomp:start func_0017C058 */
void func_0017C058(u32 owner, void *stream) {
    Cache_17BF08 *cache = (Cache_17BF08 *)owner;
    Node_17BF08 *node;
    Node_17BF08 *link;

    node = cache->activeList;
    if (stream == 0) {
        return;
    }
    while (node != 0) {
        if (node->stream == stream) {
            break;
        }
        node = node->next;
        if (node == cache->activeList) {
            node = 0;
        }
    }
    if (node == 0) {
        return;
    }
    node->next->prev = node->prev;
    node->prev->next = node->next;
    if (node == cache->activeList) {
        cache->activeList = (node != node->next) ? node->next : 0;
    }
    cache->active--;
    if (cache->idleList == 0) {
        node->next = node;
        node->prev = node;
        cache->idleList = node;
    } else {
        node->next = cache->idleList;
        node->prev = cache->idleList->prev;
        node->next->prev = node;
        node->prev->next = node;
    }
    cache->idle++;
}
/* localdecomp:end func_0017C058 */
