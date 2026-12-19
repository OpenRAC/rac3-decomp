#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_001521C0(void *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00161EB0 */
void func_00161EB0(DmeWriteCursor *entry) {
    if (!entry) {
        return;
    }
    if (!entry->data) {
        return;
    }
    if (!entry->field) {
        return;
    }
    if (!entry->size) {
        return;
    }
    func_001521C0(&entry->data);
    func_0011D534(entry, 0, sizeof(*entry));
}
/* localdecomp:end func_00161EB0 */
