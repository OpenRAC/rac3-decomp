#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001639C8();
/* --- end of declarations from other files --- */

extern void func_00166490(DmeEndpointState *, DmeRemote *);
extern s32 func_00166EE8(DmeEndpointState *, DmeRemote *);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_001639C8 */
void func_001639C8(DmeService *manager) {
    u32 i;
    DmePeerRef *entry;
    DmeSlot *slot;

    if (manager != 0) {
        i = 0;
        entry = manager->entries;
        while (i < manager->count) {
            i++;
            func_00166490(manager->context, entry->first);
            func_00166490(manager->context, entry->second);
            func_0011D534(entry, 0, sizeof(*entry));
            entry->second = 0;
            entry->first = 0;
            entry++;
        }

        i = 0;
        slot = manager->slots;
        do {
            void *handle = slot->handle;
            if (handle) {
                func_00166EE8(manager->context, handle);
                slot->handle = 0;
            }
            i++;
            slot++;
        } while (i < 32);
    }
}
/* localdecomp:end func_001639C8 */
