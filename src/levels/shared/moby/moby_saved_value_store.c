#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_moby_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_004B3440 */
extern void copy_memory_aligned(void *, s32, s32);

/* from rac2-decomp's func_L06_0039A2F0, renamed */
void moby_saved_value_store(s32 data, s32 size, s32 moby, s32 base_is_moby, s32 *store)
{
    struct MobySavedValueNewEntry *new_entry;
    s32 used;
    s32 i;
    s32 tag = base_is_moby;
    s16 offset;
    s16 uid = ((struct Moby *)moby)->uid;
    s16 class_id = ((struct Moby *)moby)->oclass;
    if (base_is_moby == 1)
        offset = (s16)(data - moby);
    else
        offset = (s16)(data - *(u16 *)&((struct Moby *)moby)->pvar);
    for (i = 0; i < store[0]; i++) {
        struct MobySavedValueNewEntry *entry = (char *)store + 4 + i * 16;
        if (entry->offset != offset) continue;
        if (entry->size != size) continue;
        if (uid != entry->uid) continue;
        if (class_id != entry->class_id) continue;
        tag = entry->tag;
        if (tag != 0) {
            copy_memory_aligned(entry->unk_04, data, size);
            return;
        }
    }
    used = store[0];
    new_entry = (char *)store + 4 + used * 16;
    store[0] = used + 1;
    new_entry->offset = offset;
    copy_memory_aligned(new_entry->unk_04, data, size);
    new_entry->size = size;
    new_entry->tag = tag;
    new_entry->uid = uid;
    new_entry->class_id = class_id;
}
/* localdecomp:end func_L04_004B3440 */
