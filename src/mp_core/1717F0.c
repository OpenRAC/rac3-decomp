#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001717F0(s32 *, s32);
/* --- end of declarations from other files --- */

extern s32 func_00151B80(DmeRing *, u32 *);
extern ObjectSlot *func_0016F130(u32 index);

/* localdecomp:start func_001717F0 */
s32 func_001717F0(s32 *out, s32 id)
{
    u32 used = 0;
    ObjectSlot *slot;

    if (out == 0) {
        return 0x17;
    }
    *out = 0;
    slot = func_0016F130(id);
    if (slot == 0) {
        return 0x17;
    }
    if (slot->state != 2) {
        return 9;
    }
    if (slot->active != 0) {
        return 9;
    }
    if (&slot->buffer == 0) {
        return 9;
    }
    if (func_00151B80(&slot->buffer, &used) == 0) {
        *out = used;
        return 0;
    }
    return 9;
}
/* localdecomp:end func_001717F0 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00171878);
