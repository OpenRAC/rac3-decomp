#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_004B3440 */
extern void copy_memory_aligned(void *, s32, s32);

/* from rac2-decomp's func_L06_0039A2F0, renamed */
void moby_saved_value_store(s32 data, s32 size, s32 moby, s32 base_is_moby, s32 *store)
{
    char *new_entry;
    s32 used;
    s32 i;
    s32 tag = base_is_moby;
    s16 offset;
    s16 uid = *(s16 *)(moby + 0xB2);
    s16 class_id = *(s16 *)(moby + 0xAA);
    if (base_is_moby == 1)
        offset = (s16)(data - moby);
    else
        offset = (s16)(data - *(u16 *)(moby + 0x68));
    for (i = 0; i < store[0]; i++) {
        char *entry = (char *)store + 4 + i * 16;
        if (*(s32 *)entry != offset) continue;
        if (*(u16 *)(entry + 8) != size) continue;
        if (uid != *(s16 *)(entry + 0xC)) continue;
        if (class_id != *(s16 *)(entry + 0xE)) continue;
        tag = *(s16 *)(entry + 0xA);
        if (tag != 0) {
            copy_memory_aligned(entry + 4, data, size);
            return;
        }
    }
    used = store[0];
    new_entry = (char *)store + 4 + used * 16;
    store[0] = used + 1;
    *(s32 *)new_entry = offset;
    copy_memory_aligned(new_entry + 4, data, size);
    *(u16 *)(new_entry + 8) = size;
    *(s16 *)(new_entry + 0xA) = tag;
    *(s16 *)(new_entry + 0xC) = uid;
    *(s16 *)(new_entry + 0xE) = class_id;
}
/* localdecomp:end func_L04_004B3440 */
