#include "structs/mp_stdio.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011CAB0(void *, u32);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_0011AB50 */
FileList *func_0011AB50(void *allocator, u32 capacity) {
    FileList *list;
    StdioFile *entries;
    u32 bytes;

    bytes = sizeof(StdioFile) * capacity;
    list = func_0011CAB0(allocator, sizeof(FileList) + bytes);
    if (!list) {
        return 0;
    }
    entries = (StdioFile *)(list + 1);
    list->capacity = capacity;
    list->next = 0;
    list->entries = entries;
    func_0011D534(entries, 0, bytes);
    return list;
}
/* localdecomp:end func_0011AB50 */
