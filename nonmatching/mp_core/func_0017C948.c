/* PAL mp_core near miss for src/mp_core/17C948.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 13 differing words (tools/check.py), register allocation only: retail keeps
 * `sequence & 0x1FFFFFFF` in $a3 and the 0xFFFFFFD constant in $a0, ours $a0 and $v1.
 * Tried: a diff local, `diff != 0 && diff < 0xFFFFFFF`, s32 index, s32 size, an age
 * local (all 13); no index local (59) and index set after the null test (24). */
#include "common.h"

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

void func_0017C948(Ring_17C948 *ring, u32 sequence, void *data, u32 size) {
    Slot_17C948 *slot;
    u32 slotIndex = sequence & 0x3F;
    u32 index = sequence & 0x1FFFFFFF;

    if (ring == 0) {
        return;
    }
    slot = &ring->slots[slotIndex];
    if (slot->size != 0) {
        if ((((slot->sequence & 0x3F) - index) & 0x1FFFFFFF) - 1 < 0xFFFFFFE) {
            return;
        }
        slot->size = 0;
        ring->count--;
    }
    if (sequence & 0x40000000) {
        if ((index - (ring->latest & 0x1FFFFFFF)) & 0x40) {
            ring->latest = sequence;
        }
    }
    slot->sequence = sequence;
    if (size == 0) {
        return;
    }
    if (size > 0x1F8) {
        return;
    }
    func_0011D380(slot->data, data, size);
    slot->size = size;
    ring->count++;
}
