#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/lh_new.h"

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
} Lhash;

extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern s32 mp_strcmp(void *, void *);
extern unsigned long lh_string_hash(void *);

/* lh_new: Create a linear hash table using the supplied callbacks or string defaults. Return
 * null on allocation failure. */
Lhash *lh_new(unsigned long (*hash_fn)(void *), s32 (*compare_fn)(void *, void *)) {
    Lhash *table;
    int i;

    table = CRYPTO_malloc(sizeof(Lhash));
    if (table == 0) {
        goto err0;
    }
    table->b = CRYPTO_malloc(sizeof(void *) * 16);
    if (table->b == 0) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        table->b[i] = 0;
    }
    table->comp = (compare_fn == 0) ? mp_strcmp : compare_fn;
    table->hash = (hash_fn == 0) ? lh_string_hash : hash_fn;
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
    CRYPTO_free(table);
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
void lh_free(Lhash *lh) {
    unsigned int i;
    LN_004BCBB0 *node, *next;

    for (i = 0; i < lh->num_nodes; i++) {
        node = lh->b[i];
        while (node != 0) {
            next = node->next;
            CRYPTO_free(node);
            node = next;
        }
    }
    CRYPTO_free(lh->b);
    CRYPTO_free(lh);
}
/* localdecomp:end func_L39_004BCBB0 */

/* localdecomp:start func_L39_004BCC38 */
/* OpenSSL lh_insert, natural form (LH_004BCA88 is the file's LHASH). */
typedef struct LhashNode {
    void *data;
    struct LhashNode *next;
    unsigned long hash;
} LhashNode;

extern void lh_expand(Lhash *);
extern LhashNode **lh_find_slot(Lhash *, void *, unsigned long *);

/* lh_insert: Insert data into lh. Return the displaced value or null. The table error flag
 * distinguishes allocation failure. */
void *lh_insert(Lhash *lh, void *data) {
    unsigned long hash;
    LhashNode *node, **slot;
    void *previous;

    lh->error = 0;
    if (lh->up_load <= (lh->num_items * 256 / lh->num_nodes)) {
        lh_expand(lh);
    }
    slot = lh_find_slot(lh, data, &hash);
    if (*slot == 0) {
        if ((node = (LhashNode *)CRYPTO_malloc(sizeof(LhashNode))) == 0) {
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
