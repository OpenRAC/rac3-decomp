#include "common.h"

/* localdecomp:start func_L39_004BCDE0 */
typedef struct S_004BCDE0 {
    u8 _00[0x88];
    long f88;
    long f90;
    u8 _98[8];
    s32 fA0;
} S_004BCDE0;
extern s32 **func_L39_004BD178(S_004BCDE0 *, s32, s32 *);

/* lh_retrieve: Look up key in table and count the hit or miss. Return the value or null. */
s32 func_L39_004BCDE0(S_004BCDE0 *table, s32 key) {
    s32 hash[4];
    s32 *node;

    /* Clear the error flag. The hit and miss counters are at 0x88 and 0x90. */
    table->fA0 = 0;
    node = *func_L39_004BD178(table, key, hash);
    if (node == 0) {
        table->f90++;
        return 0;
    }
    table->f88++;
    return *node;
}
/* localdecomp:end func_L39_004BCDE0 */

/* localdecomp:start func_L39_004BCE38 */
/* SSLeay lh_doall: lh_doall_arg (func_L39_004BCE40, defined later in this file with its own
 * table typedefs) with a NULL argument. Declared without a prototype here because its parameter
 * types are typedefs that only appear after this function; all three are pointers. */
extern void func_L39_004BCE40();

/* lh_doall: Call func for each value of lh with a null context. */
void func_L39_004BCE38(void *lh, void (*func)(void *, void *)) {
    func_L39_004BCE40(lh, func, (void *)0);
}
/* localdecomp:end func_L39_004BCE38 */

/* localdecomp:start func_L39_004BCE40 */
typedef void (*Fn_4BCE40)(void *value, void *context);
typedef struct Node_4BCE40 {
    void *value;
    struct Node_4BCE40 *next;
} Node_4BCE40;
typedef struct {
    Node_4BCE40 **buckets;
    char pad[8];
    int count;
} Tab_4BCE40;

/* lh_doall_arg: Walk tab backwards and pass each value and ctx to fn. Save the next link before
 * the callback. */
void func_L39_004BCE40(Tab_4BCE40 *tab, Fn_4BCE40 fn, void *ctx) {
    int i;
    Node_4BCE40 *node;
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
