#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0017BBA8(void *cache, s32 type);
extern void *func_0017BAD8(void *pool, s32 type, s32 size);
/* --- end of declarations from other files --- */

typedef struct {
    void *base;
    s32 capacity;
    s32 used;
    u8 pad0C[0x20 - 0x0C];
    s32 busy;
    u8 pad24[0x2C - 0x24];
    void *cached;
} Pool_17BAD8;

typedef struct Node_17BBA8 {
    struct Node_17BBA8 *prev;
    struct Node_17BBA8 *next;
    u8 pad08[4];
    void *stream;
} Node_17BBA8;

typedef struct {
    void *base;
    s32 capacity;
    u8 pad08[0x18 - 0x08];
    s32 used;
    s32 count;
    u8 pad20[4];
    Node_17BBA8 *active;
    Node_17BBA8 *idle;
} Cache_17BBA8;

extern s32 func_001785D0(void *p);
extern s32 func_00152150(void *pointer, s32 size);
extern s32 func_001521C0(void *pointer);
extern void func_00178538(void *node);
extern void *func_00178298(void *base, s32 type, s32 mode);
extern s32 func_00178578(void *peer);

/* localdecomp:start func_0017BAD8 */
void *func_0017BAD8(void *arg, s32 type, s32 size) {
    Pool_17BAD8 *pool = arg;
    void *stream;

    if (pool->busy != 0) {
        return 0;
    }
    if (pool->used >= pool->capacity && pool->capacity + 1 < size) {
        return 0;
    }
    if (pool->cached != 0) {
        if (func_001785D0(pool->cached) != type) {
            func_00178538(pool->cached);
            pool->cached = 0;
        }
    }
    if (pool->cached == 0) {
        pool->cached = func_00178298(pool->base, type, 1);
    }
    stream = pool->cached;
    if (stream != 0) {
        func_00178578(stream);
        pool->busy = 1;
    }
    return stream;
}
/* localdecomp:end func_0017BAD8 */
/* localdecomp:start func_0017BBA8 */
void *func_0017BBA8(void *arg, s32 type) {
    Cache_17BBA8 *cache = arg;
    Node_17BBA8 *victim;
    Node_17BBA8 *node;
    Node_17BBA8 *link;
    void *stream = 0;

    node = cache->idle;
    while (node != 0) {
        if (func_001785D0(node->stream) == type) {
            break;
        }
        node = node->next;
        if (node == cache->idle) {
            node = 0;
        }
    }
    if (node != 0) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
        if (--cache->count <= 0) {
            cache->idle = 0;
        } else if (cache->idle == node) {
            cache->idle = node->next;
        }
    } else {
        while (cache->count > 0 && cache->used + cache->count >= cache->capacity) {
            victim = cache->idle->prev;
            cache->count--;
            victim->prev->next = victim->next;
            victim->next->prev = victim->prev;
            if (cache->count <= 0) {
                cache->idle = 0;
            }
            func_00178538(victim->stream);
            func_001521C0(&victim);
        }
        if (cache->used < cache->capacity) {
            func_00152150(&node, sizeof(Node_17BBA8));
            if (node != 0) {
                node->stream = func_00178298(cache->base, type, 2);
                if (node->stream == 0) {
                    func_001521C0(&node);
                }
            }
        }
    }
    if (node != 0) {
    if (cache->active == 0) {
        link = node;
        link->next = link;
        link->prev = link;
        cache->active = node;
    } else {
        node->next = cache->active;
        node->prev = cache->active->prev;
        node->next->prev = node;
        node->prev->next = node;
    }
    cache->used++;
    stream = node->stream;
    func_00178578(stream);
    }
    return stream;
}
/* localdecomp:end func_0017BBA8 */
