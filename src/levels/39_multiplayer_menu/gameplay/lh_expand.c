#include "common.h"
#include "names/levels/level_39.h"
#include "structs/dnas_types.h"

/* declared by functions of L39_004BCDE0.c, which this file was cut from */
extern s32 **lh_find_slot(LhashRetrieveView *, s32, s32 *);

/* localdecomp:start func_L39_004BCED8 */
extern void *crypto_realloc(void *, s32, s32);
extern unsigned long func_130D30(unsigned long, unsigned long);

typedef struct LhashExpandNode {
    s32 pad0;
    struct LhashExpandNode *next;
    unsigned long key;
} LhashExpandNode;

typedef struct LhashExpandTable {
    LhashExpandNode **buckets;
    s32 pad4;
    s32 pad8;
    s32 count;
    u32 size;
    u32 split;
    u32 maxp;
    u8 pad1C[0x38 - 0x1C];
    unsigned long added;
    unsigned long grows;
    unsigned long removed;
    unsigned long shrinks;
    u8 pad58[0xA0 - 0x58];
    s32 fails;
} LhashExpandTable;

/* Split the next bucket of table. Grow its bucket array at the end of a split round. */
void lh_expand(LhashExpandTable *table) {
    u32 split;
    LhashExpandNode **new_bucket;
    LhashExpandNode **link;
    LhashExpandNode *node;
    LhashExpandNode **buckets;
    u32 newsize;
    u32 i;
    unsigned long size;

    split = table->split;
    new_bucket = &table->buckets[split + table->maxp];
    table->count++;
    table->added++;
    table->split = split + 1;
    link = &table->buckets[split];
    *new_bucket = 0;
    size = table->size;
    while ((node = *link) != 0) {
        if (func_130D30(node->key, size) != split) {
            *link = node->next;
            node->next = *new_bucket;
            *new_bucket = node;
        } else {
            link = &node->next;
        }
    }
    if (table->split >= table->maxp) {
        newsize = table->size * 2;
        buckets = crypto_realloc(table->buckets, table->size * 8, table->size * 4);
        if (buckets == 0) {
            table->split = 0;
            table->fails++;
            return;
        }
        for (i = table->size; i < newsize; i++) {
            buckets[i] = 0;
        }
        table->buckets = buckets;
        table->maxp = table->size;
        table->size = newsize;
        table->grows++;
        table->split = 0;
    }
}
/* localdecomp:end func_L39_004BCED8 */

/* localdecomp:start func_L39_004BD050 */
typedef struct LhashContractNode {
    s32 pad0;
    struct LhashContractNode *next;
    unsigned long key;
} LhashContractNode;

typedef struct LhashContractTable {
    LhashContractNode **buckets;
    s32 pad4;
    s32 pad8;
    s32 count;
    u32 size;
    u32 timer;
    u32 maxp;
    u8 pad1C[0x48 - 0x1C];
    unsigned long removed;
    unsigned long shrinks;
    u8 pad58[0xA0 - 0x58];
    s32 fails;
} LhashContractTable;

/* Merge the last active bucket of table and shrink the array when a split round is undone. */
void lh_contract(LhashContractTable *table) {
    LhashContractNode *last;
    LhashContractNode *node;
    LhashContractNode **buckets;

    last = table->buckets[table->timer + table->maxp - 1];
    table->buckets[table->timer + table->maxp - 1] = 0;
    if (table->timer == 0) {
        buckets = crypto_realloc(table->buckets, (table->size >> 1) * 4, table->size * 4);
        if (buckets == 0) {
            table->fails++;
            return;
        }
        table->shrinks++;
        table->size >>= 1;
        table->maxp >>= 1;
        table->timer = table->maxp - 1;
        table->buckets = buckets;
    } else {
        table->timer--;
    }
    table->count--;
    table->removed++;
    node = table->buckets[table->timer];
    if (node == 0) {
        table->buckets[table->timer] = last;
    } else {
        while (node->next != 0) {
            node = node->next;
        }
        node->next = last;
    }
}
/* localdecomp:end func_L39_004BD050 */

/* localdecomp:start func_L39_004BD178 */
typedef struct LhashFindNode {
    void *key;
    struct LhashFindNode *next;
    unsigned long hash;
} LhashFindNode;
typedef struct {
    LhashFindNode **buckets;
    s32 (*cmp)(void *, void *);
    unsigned long (*hashfn)(void *);
    char _pC[4];
    u32 allocated;
    u32 split;
    u32 split_limit;
    char _p1C[0x58 - 0x1C];
    long hash_calls;
    long comparisons;
    char _p68[0x98 - 0x68];
    long hash_comparisons;
} LhashFindTable;


/*
 * Hash lookup into hash_out and walk the matching bucket of table. Return the link to the node or
 * insertion point.
 */
s32 **lh_find_slot(LhashRetrieveView *table, s32 lookup, s32 *hash_out) {
    LhashFindTable *h = (LhashFindTable *)table;
    void *key = (void *)lookup;
    unsigned long *hashp = (unsigned long *)hash_out;
    unsigned long hash;
    unsigned long bucket;
    s32 (*cmp)(void *, void *);
    LhashFindNode **slot;
    LhashFindNode *n;

    hash = h->hashfn(key);
    h->hash_calls++;
    *hashp = hash;
    bucket = func_130D30(hash, h->split_limit);
    if (bucket < h->split) {
        bucket = func_130D30(hash, h->allocated);
    }
    slot = &h->buckets[bucket];
    cmp = h->cmp;
    for (n = *slot; n != 0; n = n->next) {
        h->hash_comparisons++;
        if (n->hash == hash) {
            h->comparisons++;
            if (cmp(n->key, key) == 0) {
                break;
            }
        }
        slot = &n->next;
    }
    return (s32 **)slot;
}
/* localdecomp:end func_L39_004BD178 */
