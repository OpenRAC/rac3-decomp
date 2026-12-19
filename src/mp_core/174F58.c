#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *D_001E7DF8[4];
extern s32 func_00152150(void *, unsigned long);
extern s32 func_001521C0(void *);

/* localdecomp:start func_00174F58 */
PeerSlot *func_00174F58(s32 id, s32 count) {
    PeerSlot *group;
    PeerRecipient *entry;
    PeerSlot **slot;
    s32 i;

    if (count < 1 || count > 256) {
        return 0;
    }

    slot = D_001E7DF8 + id;
    if (*slot == 0 && func_00152150(slot, 0x19CUL) != 0) {
        return 0;
    }

    group = *slot;
    if (group->items) {
        func_001521C0(&group->items);
    }

    if (func_00152150(&group->items, (u32)(count * 16)) != 0) {
        func_001521C0(slot);
        return 0;
    }

    entry = group->items;
    i = 0;
    while (i < count) {
        entry->destination = i;
        ++i;
        ++entry;
    }
    group->id = id;
    group->capacity = count;
    return group;
}
/* localdecomp:end func_00174F58 */
