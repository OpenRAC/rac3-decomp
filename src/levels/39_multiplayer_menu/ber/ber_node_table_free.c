#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005176A0 */
typedef struct BerOwnedNode {
    s32 f0;
    s32 f4;
    void *f8;
    u8 padC[0xA];
    u8 f16;
    u8 pad17[0x11];
} BerOwnedNode;
typedef struct BerNodeFreeTable {
    s32 f0;
    u32 count;
    BerOwnedNode *items;
    s32 flags;
} BerNodeFreeTable;
extern void CRYPTO_free(void *);

/* ber_node_table_free: Frees the data of the nodes that own it, the node array when the table owns it and the table itself when it was heap allocated; the count is reset.
 * Parameter a is the table. */
void ber_node_table_free(BerNodeFreeTable *a) {
    u32 i;

    for (i = 0; i < a->count; i++) {
        if (a->items[i].f8 != 0 && (a->items[i].f16 & 1)) {
            CRYPTO_free(a->items[i].f8);
            a->items[i].f8 = 0;
        }
    }
    if ((a->flags & 2) && a->items != 0) {
        CRYPTO_free(a->items);
        a->items = 0;
    }
    a->f0 = 0;
    if (a->flags & 1) {
        CRYPTO_free(a);
    }
}
/* localdecomp:end func_L39_005176A0 */
