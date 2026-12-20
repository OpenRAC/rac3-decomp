/* PAL mp_core near miss for src/mp_core/17C5A8.c. 72 differing words with the file's flags
 * (`-O2 -G8 -fopt-stack -mno-check-zero-division`, the SN line); 75 with `@ee296 @newas -O2 -G0`,
 * which its code shows: the nops at 0017C694 and 0017C714 pad the labels after a `b` to 8 bytes,
 * as in func_0017C748 (the line is unchanged as it does not match). Stores one packet in the
 * 64-slot receive ring that func_0017C748 drains: a packet up to 63 behind the head or 128 or
 * more ahead is dropped, one further behind or 64 to 127 ahead moves the head to it, then the
 * packet is copied into its slot and the ring state follows the packet count.
 * Retail hoists ring + 4 out of the drop loop and addresses a slot's size as
 * (ring + 4) + ((index << 8) + 0x10), keeping that pointer in $s1 across the copy; this C adds
 * 0x14 to ring + (index << 8) (or reads 4($s1)) and the registers follow. One slot pointer for
 * both loops gives 85; a size pointer, plain array accesses, byte offsets, a sub-struct at +4
 * reached through a pointer (set before or after the checks) and for/while/do/goto loops give
 * 72 to 103. */
#include "common.h"

typedef struct {
    u32 sequence;
    u32 size;
    u8 data[0xF8];
} Slot_17C5A8;

typedef struct {
    s32 state; /* 0 idle, 1 closed, 2 draining (func_0017C748) */
    u32 stamp;
    s32 head;
    u32 count;
    Slot_17C5A8 slots[64];
} Ring_17C5A8;

extern void *func_0011D380(void *, const void *, u32);

void func_0017C5A8(Ring_17C5A8 *ring, u32 stamp, s32 sequence, const void *data, u32 size) {
    s32 index = sequence & 0x3F;
    Slot_17C5A8 *slot;
    Slot_17C5A8 *old;

    if (size >= 0xF8 || ring == 0 || size == 0) {
        return;
    }
    ring->stamp = stamp;
    if (sequence - ring->head < 0) {
        if (ring->head - sequence < 0x40) {
            return;
        }
        ring->head = sequence;
    } else if (sequence - ring->head >= 0x40) {
        if (sequence - ring->head >= 0x80) {
            return;
        }
        ring->head = sequence;
    }
    while (sequence - ring->head >= 0x40) {
        old = &ring->slots[ring->head & 0x3F];
        if (old->size != 0) {
            old->size = 0;
            ring->state = 2;
            ring->count--;
        }
        ring->head++;
    }
    slot = &ring->slots[index];
    if (slot->size != 0) {
        slot->size = 0;
        ring->count--;
    }
    slot->sequence = sequence;
    if (size != 0) {
        func_0011D380(slot->data, data, size);
        slot->size = size;
        ring->count++;
    }
    if (ring->state == 1 && ring->count >= 2) {
        ring->state = 0;
    }
    if (ring->count >= 4) {
        ring->state = 2;
    }
}
