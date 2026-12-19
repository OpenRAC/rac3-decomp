#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0017C748(void *source, s32 *size, void *buffer, u32 capacity);
/* --- end of declarations from other files --- */

/* A file of its own: 0017C748 is EE gcc 2.96 code, while 17C5A8.c keeps the SN flags of the
   function before it. */
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start func_0017C748 */
/* One packet of a 64-slot receive ring; sequence is the stream position it carries. */
typedef struct {
    u32 sequence;
    u32 size;
    u8 data[0xF8];
} Slot_17C748;

/* An enum, not s32: retail loads state before the store through `stamp`, which only an alias
   set of its own allows. */
typedef enum { RING_IDLE, RING_CLOSED, RING_DRAINING } RingState_17C748;

typedef struct {
    RingState_17C748 state;
    u32 stamp;
    u32 head;
    u32 count;
    Slot_17C748 slots[64];
} Ring_17C748;

/* Copy the ring's packets, from the head on and in order, into buffer while they fit; returns
   the number of bytes copied. A closed ring gives nothing; a draining ring goes idle again
   once fewer than four packets are left. */
s32 func_0017C748(void *source, s32 *stamp, void *buffer, u32 capacity) {
    Ring_17C748 *ring = source;
    Slot_17C748 *slot;
    u32 total = 0;
    u32 size;
    s32 i;
    s32 start;

    if (ring == 0) {
        return 0;
    }
    i = ring->head & 0x3F;
    *stamp = ring->stamp;
    start = i;
    if (ring->state == RING_CLOSED) {
        return 0;
    }
    while (capacity != 0) {
        slot = &ring->slots[i];
        size = slot->size;
        if (capacity < size) {
            break;
        }
        if (size != 0) {
            func_0011D380((u8 *)buffer + total, slot->data, size);
            total += size;
            slot->size = 0;
            capacity -= size;
            ring->count--;
            ring->head = slot->sequence + 1;
        } else if (ring->state != RING_DRAINING) {
            return total;
        }
        i = (i + 1) & 0x3F;
        if (i == start) {
            break;
        }
    }
    if (ring->state == RING_DRAINING && ring->count < 4) {
        ring->state = RING_IDLE;
    }
    return total;
}
/* localdecomp:end func_0017C748 */
TEXT_FILL(1);
