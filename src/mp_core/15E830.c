#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00151E00(const u32 *);
extern DmeNode *func_00151F58(s32);
extern DmeEntry *func_0015DD88(DmeNode *, u32);
extern s32 func_0015DC28(const u8 *);
extern void func_0015DE28(const void *, u32, void *, u32);
extern void func_0015D278(const void *, const void *, const void *, void *, u32);
extern void func_0015D200(void *, const void *, void *, u32);

/* localdecomp:start func_0015E830 */
s32 func_0015E830(s32 id, s32 index, const void *first, const void *second, void *buffer) {
    DmeNode *context;
    DmeEntry *entry;

    if (!buffer)
        goto failure;
    if (func_00151E00(first)) {
        return -1;
    }
    if (func_00151E00(second))
        goto failure;
    context = func_00151F58(id);
    if (context == 0) {
        return -1;
    }
    entry = func_0015DD88(context, index);
    if (entry == 0) {
        return -1;
    }
    if (func_0015DC28(entry->control)) {
failure:
        return -1;
    }
    func_0015DE28(entry->control, 4, buffer, 64);
    func_0015D278(first, second, buffer, buffer, 64);
    return 0;
}
/* localdecomp:end func_0015E830 */

/* localdecomp:start func_0015E920 */
s32 func_0015E920(s32 handle, s32 index, void *context, const void *source) {
    u32 expected[16];
    u32 actual[16];
    DmeNode *table;
    DmeEntry *entry;
    u32 i;

    if (!source)
        goto failure;
    if (func_00151E00(context)) {
        return -1;
    }
    table = func_00151F58(handle);
    if (!table) {
        return -1;
    }
    entry = func_0015DD88(table, index);
    if (!entry) {
        return -1;
    }
    if (func_0015DC28(entry->control)) {
failure:
        return -1;
    }

    func_0015DE28(entry->control, 4, expected, sizeof(expected));
    func_0015D200(context, source, actual, sizeof(actual));
    for (i = 0; i < 16; ++i) {
        if (expected[i] != actual[i])
            goto failure;
    }
    return 0;
}
/* localdecomp:end func_0015E920 */
