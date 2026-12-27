#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00518240 */
typedef struct BerNodeLinks {
    char _p0[0x18];
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    s32 unk_24;
} BerNodeLinks;

typedef struct BerNodeGrowTable {
    u32 count;
    u32 cap;
    BerNodeLinks *data;
    s32 flags;
} BerNodeGrowTable;

extern void *CRYPTO_malloc(s32);
extern void *crypto_realloc(void *, s32, s32);
extern void mp_memset(void *, s32, s32);

/*
 * Grows a node table to hold n nodes, moving the array when needed and fixing the parent, sibling
 * and child pointers of every node to the new addresses. A table that may not grow gives 6 and a
 * failed allocation 5. Parameters: p the table, n the new capacity. Returns 0 or an error.
 */
s32 ber_node_table_grow(BerNodeGrowTable *p, u32 n) {
    BerNodeLinks *new;
    s32 moved;
    BerNodeLinks *old;
    BerNodeLinks *end;
    u32 i;
    s32 idx;

    if (p->count >= n) {
        return 0;
    }
    if (p->flags & 2) {
        if (p->data == 0) {
            moved = 0;
            new = CRYPTO_malloc(n * sizeof(BerNodeLinks));
            mp_memset(new, 0, n * sizeof(BerNodeLinks));
        } else {
            moved = 1;
            new = crypto_realloc(p->data, n * sizeof(BerNodeLinks), p->cap * sizeof(BerNodeLinks));
            mp_memset(new + p->cap, 0, (n - p->cap) * sizeof(BerNodeLinks));
        }
        if (new == 0) {
            return 5;
        }
        old = p->data;
        if (old != new) {
            if (moved) {
                end = old + p->count;
                for (i = 0; i < p->count; i++) {
                    if (new[i].unk_18 >= (u32)old && new[i].unk_18 <= (u32)end) {
                        idx = (BerNodeLinks *)new[i].unk_18 - old;
                        new[i].unk_18 = (u32)&new[idx];
                    }
                    if (new[i].unk_1C >= (u32)old && new[i].unk_1C <= (u32)end) {
                        idx = (BerNodeLinks *)new[i].unk_1C - old;
                        new[i].unk_1C = (u32)&new[idx];
                    }
                    if (new[i].unk_20 >= (u32)old && new[i].unk_20 <= (u32)end) {
                        idx = (BerNodeLinks *)new[i].unk_20 - old;
                        new[i].unk_20 = (u32)&new[idx];
                    }
                }
            }
        }
        p->cap = n;
        p->data = new;
        return 0;
    }
    return 6;
}
/* localdecomp:end func_L39_00518240 */
