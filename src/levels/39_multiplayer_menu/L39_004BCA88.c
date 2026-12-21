#include "common.h"

/* localdecomp:start func_L39_004BCA88 */
/* OpenSSL lh_new, natural form. */
typedef struct {
    void **b;
    s32 (*comp)(void *, void *);
    unsigned long (*hash)(void *);
    unsigned int num_nodes;
    unsigned int num_alloc_nodes;
    unsigned int p;
    unsigned int pmax;
    char _p1C[4];
    unsigned long up_load;
    unsigned long down_load;
    unsigned long num_items;
    unsigned long num_expands;
    unsigned long num_expand_reallocs;
    unsigned long num_contracts;
    unsigned long num_contract_reallocs;
    unsigned long num_hash_calls;
    unsigned long num_comp_calls;
    unsigned long num_insert;
    unsigned long num_replace;
    unsigned long num_delete;
    unsigned long num_no_delete;
    unsigned long num_retrieve;
    unsigned long num_retrieve_miss;
    unsigned long num_hash_comps;
    int error;
} LH_004BCA88;

extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_1205B0(void *, void *);
extern unsigned long func_L39_004BD280(void *);

/* lh_new: Create a linear hash table using the supplied callbacks or string defaults. Return
 * null on allocation failure. */
LH_004BCA88 *func_L39_004BCA88(unsigned long (*hash_fn)(void *), s32 (*compare_fn)(void *, void *)) {
    LH_004BCA88 *table;
    int i;

    table = func_L39_004BEED8(sizeof(LH_004BCA88));
    if (table == 0) {
        goto err0;
    }
    table->b = func_L39_004BEED8(sizeof(void *) * 16);
    if (table->b == 0) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        table->b[i] = 0;
    }
    table->comp = (compare_fn == 0) ? func_1205B0 : compare_fn;
    table->hash = (hash_fn == 0) ? func_L39_004BD280 : hash_fn;
    table->num_nodes = 16 / 2;
    table->num_alloc_nodes = 16;
    table->p = 0;
    table->pmax = 16 / 2;
    table->up_load = 512;
    table->down_load = 256;
    table->num_items = 0;
    table->num_expands = 0;
    table->num_expand_reallocs = 0;
    table->num_contracts = 0;
    table->num_contract_reallocs = 0;
    table->num_hash_calls = 0;
    table->num_comp_calls = 0;
    table->num_insert = 0;
    table->num_replace = 0;
    table->num_delete = 0;
    table->num_no_delete = 0;
    table->num_retrieve = 0;
    table->num_retrieve_miss = 0;
    table->num_hash_comps = 0;
    table->error = 0;
    return table;
err1:
    func_L39_004BEF28(table);
err0:
    return 0;
}
/* localdecomp:end func_L39_004BCA88 */

/* localdecomp:start func_L39_004BCBB0 */
/* OpenSSL lh_free, natural form (LH_004BCA88 is the file's LHASH). */
typedef struct LN_004BCBB0 {
    void *data;
    struct LN_004BCBB0 *next;
    unsigned long hash;
} LN_004BCBB0;

/* lh_free: Release all nodes, buckets and the table lh. The caller owns the values. */
void func_L39_004BCBB0(LH_004BCA88 *lh) {
    unsigned int i;
    LN_004BCBB0 *node, *next;

    for (i = 0; i < lh->num_nodes; i++) {
        node = lh->b[i];
        while (node != 0) {
            next = node->next;
            func_L39_004BEF28(node);
            node = next;
        }
    }
    func_L39_004BEF28(lh->b);
    func_L39_004BEF28(lh);
}
/* localdecomp:end func_L39_004BCBB0 */

/* localdecomp:start func_L39_004BCC38 */
/* OpenSSL lh_insert, natural form (LH_004BCA88 is the file's LHASH). */
typedef struct LN_004BCC38 {
    void *data;
    struct LN_004BCC38 *next;
    unsigned long hash;
} LN_004BCC38;

extern void func_L39_004BCED8(LH_004BCA88 *);
extern LN_004BCC38 **func_L39_004BD178(LH_004BCA88 *, void *, unsigned long *);

/* lh_insert: Insert data into lh. Return the displaced value or null. The table error flag
 * distinguishes allocation failure. */
void *func_L39_004BCC38(LH_004BCA88 *lh, void *data) {
    unsigned long hash;
    LN_004BCC38 *node, **slot;
    void *previous;

    lh->error = 0;
    if (lh->up_load <= (lh->num_items * 256 / lh->num_nodes)) {
        func_L39_004BCED8(lh);
    }
    slot = func_L39_004BD178(lh, data, &hash);
    if (*slot == 0) {
        if ((node = (LN_004BCC38 *)func_L39_004BEED8(sizeof(LN_004BCC38))) == 0) {
            lh->error++;
            return 0;
        }
        node->data = data;
        node->next = 0;
        node->hash = hash;
        *slot = node;
        previous = 0;
        lh->num_insert++;
        lh->num_items++;
    } else {
        previous = (*slot)->data;
        (*slot)->data = data;
        lh->num_replace++;
    }
    return previous;
}
/* localdecomp:end func_L39_004BCC38 */
