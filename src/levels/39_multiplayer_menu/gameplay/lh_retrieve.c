#include "common.h"
#include "names/levels/level_39.h"
#include "structs/dnas_types.h"

/* localdecomp:start func_L39_004BCDE0 */
extern s32 **lh_find_slot(LhashRetrieveView *, s32, s32 *);

/* Look up key in table and count the hit or miss. Return the value or null. */
s32 lh_retrieve(LhashRetrieveView *table, s32 key) {
    s32 hash[4];
    s32 *node;

    /* Clear the error flag. The hit and miss counters are at 0x88 and 0x90. */
    table->unk_A0 = 0;
    node = *lh_find_slot(table, key, hash);
    if (node == 0) {
        table->counter2++;
        return 0;
    }
    table->counter++;
    return *node;
}
/* localdecomp:end func_L39_004BCDE0 */

/* localdecomp:start func_L39_004BCE38 */
/*
 * Declared without a prototype here because its parameter types are typedefs that only appear
 * after this function; all three are pointers.
 */
extern void lh_doall_arg();

/*
 * Call func for each value of lh with a null context. SSLeay lh_doall: lh_doall_arg
 * (`lh_doall_arg`, defined later in this file with its own table typedefs) with a NULL argument.
 */
void lh_doall(void *lh, void (*func)(void *, void *)) {
    lh_doall_arg(lh, func, 0);
}
/* localdecomp:end func_L39_004BCE38 */

/* localdecomp:start func_L39_004BCE40 */
typedef void (*Fn_4BCE40)(void *value, void *context);
typedef struct LhashDoallNode {
    void *value;
    struct LhashDoallNode *next;
} LhashDoallNode;
typedef struct {
    LhashDoallNode **buckets;
    char pad[8];
    int count;
} LhashDoallTable;

/* Walk tab backwards and pass each value and ctx to fn. Save the next link before the callback. */
void lh_doall_arg(LhashDoallTable *tab, Fn_4BCE40 fn, void *ctx) {
    int i;
    LhashDoallNode *node;
    for (i = tab->count - 1; i >= 0; i--) {
        node = tab->buckets[i];
        while (node != 0) {
            void *value = node->value;
            node = node->next;
            fn(value, ctx);
        }
    }
}
/* localdecomp:end func_L39_004BCE40 */
