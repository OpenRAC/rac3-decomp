#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern KeyStore *D_001A1DDC;
extern DmeNode *func_00151F58(s32);
extern void func_0015DDC0(DmeNode *, DmeEntry *);
extern void func_0015DCD0(DmeEntry *);
extern s32 func_001521C0(void *);

/* localdecomp:start func_0015EA88 */
void func_0015EA88(s32 id) {
    DmeNode *entry;
    DmeEntry *child;

    entry = func_00151F58(id);
    if (!entry) {
        return;
    }

    child = entry->tail;
    while (child) {
        func_0015DDC0(entry, child);
        func_0015DCD0(child);
        child = entry->tail;
    }

    if (entry->second) {
        func_001521C0(&entry->second);
    }
    if (entry->first) {
        func_001521C0(&entry->first);
    }
    if (entry->config) {
        func_001521C0(&entry->config);
    }
    if (entry->primary) {
        func_001521C0(&entry->primary);
    }
    if (entry->secondary) {
        func_001521C0(&entry->secondary);
    }

    if (D_001A1DDC->head == entry)
        D_001A1DDC->head = entry->next;
    entry->next->prev = entry->prev;
    entry->prev->next = entry->next;
    if (D_001A1DDC->head == entry)
        D_001A1DDC->head = 0;
    func_001521C0(&entry);
}
/* localdecomp:end func_0015EA88 */
