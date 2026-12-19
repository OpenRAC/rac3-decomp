#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);
extern s32 func_00161E28(DmeWriteCursor *, u32);
extern void func_00161EB0(DmeWriteCursor *);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);

extern void *func_0011D534(void *, s32, u32);
extern s32 func_00161E28(DmeWriteCursor *, u32);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);
extern void func_00161EB0(DmeWriteCursor *);

/* localdecomp:start func_001623A0 */
s32 func_001623A0(DmeWriteCursor *container, DmeBlock **selected) {
    DmeWriteCursor old;
    DmeBlock *entry;
    s32 result;

    if (!container || !container->data || !container->field || !container->size) {
        return 2;
    }

    old = *container;
    func_0011D534(container, 0, sizeof(DmeWriteCursor));
    result = func_00161E28(container, old.size);
    if (result) {
        *container = old;
        return result;
    }

    for (entry = old.field; entry; entry = entry->next) {
        func_00161F78(container, func_00162338(container), entry + 1, entry->size);
        if (selected && entry == *selected)
            *selected = func_00162338(container);
    }

    func_00161EB0(&old);
    return 0;
}
/* localdecomp:end func_001623A0 */

/* localdecomp:start func_001624E8 */
s32 func_001624E8(DmeWriteCursor *buffer, u32 capacity) {
    DmeWriteCursor old;
    DmeBlock *entry;
    s32 result;

    if (!buffer || !buffer->data || !buffer->field || !buffer->size) {
        return 2;
    }
    if (capacity < buffer->used) {
        return 1;
    }

    old = *buffer;
    func_0011D534(buffer, 0, sizeof(DmeWriteCursor));
    result = func_00161E28(buffer, capacity);
    if (result != 0) {
        *buffer = old;
        return result;
    }

    entry = old.field;
    while (entry != 0) {
        func_00161F78(buffer, func_00162338(buffer), entry + 1, entry->size);
        entry = entry->next;
    }
    func_00161EB0(&old);
    return 0;
}
/* localdecomp:end func_001624E8 */
