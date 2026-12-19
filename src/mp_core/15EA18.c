#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeNode *func_00151F58(s32);
extern DmeEntry *func_0015DD88(DmeNode *, u32);
extern void func_0015DDC0(DmeNode *, DmeEntry *);
extern void func_0015DCD0(DmeEntry *);

/* localdecomp:start func_0015EA18 */
void func_0015EA18(s32 context, s32 key) {
    DmeNode *container;
    DmeEntry *entry;

    container = func_00151F58(context);
    entry = func_0015DD88(container, key);
    if (entry != 0) {
        func_0015DDC0(container, entry);
        func_0015DCD0(entry);
    }
}
/* localdecomp:end func_0015EA18 */
