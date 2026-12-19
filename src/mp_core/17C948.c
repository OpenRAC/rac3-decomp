#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017CBE0();
/* --- end of declarations from other files --- */

typedef struct {
    u32 sequence;
    u32 size;
    u8 data[0x1F8];
} Slot_17C948;

typedef struct {
    u32 field0;
    u32 latest;
    s32 count;
    Slot_17C948 slots[64];
} Ring_17C948;


extern void *func_0011D380(void *, const void *, u32);
extern s32 func_0017CA38(Ring_17C948 *ring);

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0017C948);
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_0017CA38);
/* localdecomp:start func_0017CBE0 */
s32 func_0017CBE0(Ring_17C948 *ring, u8 *buffer, u32 capacity) {
    Slot_17C948 *slot;
    u32 total;
    u32 expected;
    u32 value;
    s32 i;
    s32 start;
    u32 n;

    total = func_0017CA38(ring);
    if (total == 0) {
        return 0;
    }
    if (capacity < total) {
        return -1;
    }
    expected = ring->field0 & 0x1FFFFFFF;
    start = ring->field0 & 0x3F;
    total = 0;
    if (ring->count == 0) {
        return 0;
    }
    i = start;
    for (n = 0; n < 64; n++) {
        slot = &ring->slots[i];
        value = slot->sequence;
        if (value & 0x20000000) {
            func_0011D380(buffer + total, slot->data, slot->size);
            total += slot->size;
            slot->size = 0;
            expected = slot->sequence & 0x1FFFFFFF;
            ring->count--;
            expected++;
        } else if (total == 0 || slot->size == 0 || expected != (value & 0x1FFFFFFF)) {
            total = 0;
        } else {
            func_0011D380(buffer + total, slot->data, slot->size);
            total += slot->size;
            slot->size = 0;
            ring->count--;
            if (slot->sequence & 0x40000000) {
                break;
            }
            expected++;
        }
        i = (i + 1) & 0x3F;
    }
    if (n == 64) {
        total = 0;
    }
    if (total != 0) {
        ring->field0 = expected + 1;
    }
    return total;
}
/* localdecomp:end func_0017CBE0 */
