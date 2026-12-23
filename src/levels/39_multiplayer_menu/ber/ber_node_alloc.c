#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00518150 */
typedef struct {
    u8 data[0x28];
} BerNodeSlot;

typedef struct {
    u32 count;
    u32 cap;
    BerNodeSlot *items;
} BerNodeAllocTable;

extern s32 ber_node_table_grow(BerNodeAllocTable *, s32);
extern void mp_memset(void *, s32, s32);

/* ber_node_alloc: Takes the next free node of a node table (growing the table by `ber_node_table_grow` when it is full), clears it (0x28 bytes) and gives its index.
 * Parameters: p the table, out receives the index. Returns 0 or the grow error. */
s32 ber_node_alloc(BerNodeAllocTable *p, s32 *out) {
    s32 r;
    if (p->count >= p->cap) {
        r = ber_node_table_grow(p, (p->count + 2) * 2);
        if (r != 0) {
            return r;
        }
    }
    *out = p->count;
    mp_memset(&p->items[p->count++], 0, 0x28);
    return 0;
}
/* localdecomp:end func_L39_00518150 */
