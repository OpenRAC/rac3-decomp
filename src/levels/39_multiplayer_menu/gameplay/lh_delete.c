#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004BCD28 */
typedef struct LhashDeleteTable {
    char pad0[12]; u32 div;
    char pad1[24]; unsigned long limit;
    unsigned long count;
    char pad2[64]; unsigned long taken;
    unsigned long misses;
    char pad3[24]; s32 error;
} LhashDeleteTable;
extern s32 *lh_find_slot(LhashDeleteTable *, s32, void *);
extern void CRYPTO_free(void *);
extern void lh_contract(LhashDeleteTable *);
extern long divide_u64(long, long);

/* Unlink key from table and shrink sparse buckets. Return the removed value or null. */
s32 lh_delete(LhashDeleteTable *table, s32 key)
{
    s32 hash[4];
    s32 *slot;
    s32 *node;
    s32 value;
    table->error = 0;
    slot = lh_find_slot(table, key, hash);
    node = (s32 *)*slot;
    if (node == 0) { table->misses++; return 0; }
    *slot = node[1];
    value = node[0];
    CRYPTO_free(node);
    table->taken++; table->count--;
    if (table->div > 16) { if (table->limit >= divide_u64(table->count << 8, table->div)) { lh_contract(table); } }
    return value;
}
/* localdecomp:end func_L39_004BCD28 */
