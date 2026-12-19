/* PAL mp_core near miss for src/mp_core/17C948.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 18 differing words (tools/check.py), a swap of $a2/$a3 between `expected` and
 * `start`/`n`. Declaration order, s32/u32 for start, i and n, and storing field0
 * from the value instead of from `expected` (this draft, from 19) do not swap them. */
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

s32 func_0017CA38(Ring_17C948 *ring) {
    u32 head;
    u32 expected;
    u32 last = 0;
    s32 total = 0;
    u32 value;
    s32 start;
    s32 i;
    u32 n;
    Slot_17C948 *slot;

    if (ring == 0) {
        return 0;
    }
    head = ring->field0;
    expected = head & 0x1FFFFFFF;
    start = head & 0x3F;
    if (ring->count == 0) {
        return 0;
    }
    if (ring->slots[start].size == 0 || !(ring->slots[start].sequence & 0x20000000)) {
        i = start;
        for (;;) {
            i = (i + 1) & 0x3F;
            if (i == start) {
                break;
            }
            if (ring->slots[i].size != 0 && (ring->slots[i].sequence & 0x20000000)) {
                break;
            }
        }
        value = ring->slots[i].sequence;
        if (head < (value & 0x1FFFFFFF)) {
            ring->field0 = value & 0x1FFFFFFF;
            expected = value & 0x1FFFFFFF;
            start = value & 0x3F;
        } else {
            return 0;
        }
    }
    i = start;
    for (n = 0; n < 64; n++) {
        slot = &ring->slots[i];
        value = slot->sequence;
        if (value & 0x20000000) {
            last = value;
            total = slot->size;
            expected = last & 0x1FFFFFFF;
        } else if (total == 0 || slot->size == 0 || expected != (value & 0x1FFFFFFF)) {
            total = 0;
            goto next;
        } else {
            total += slot->size;
            if (value & 0x40000000) {
                break;
            }
        }
        expected++;
    next:
        i = (i + 1) & 0x3F;
    }
    if (n == 64) {
        total = 0;
    }
    if (total != 0) {
        ring->field0 = last;
    }
    return total;
}
