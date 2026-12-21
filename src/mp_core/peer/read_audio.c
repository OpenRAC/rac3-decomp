#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 peer_read_audio(void *source, s32 *size, void *buffer, u32 capacity);
/* --- end of declarations from other files --- */

/* A file of its own: 0017C748 is EE gcc 2.96 code, while 17C5A8.c keeps the SN flags of the
   function before it. */
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start peer_read_audio */
/* One packet of a 64-slot receive ring; sequence is the stream position it carries. */
typedef struct {
    u32 sequence;
    u32 size;
    u8 data[0xF8];
} AudioSlot_17C748;

/* An enum, not s32: retail loads state before the store through `stamp`, which only an alias
   set of its own allows. */
typedef enum { RING_IDLE, RING_CLOSED, RING_DRAINING } RingState_17C748;

typedef struct {
    RingState_17C748 state;
    u32 codecType;
    u32 head;
    u32 count;
    AudioSlot_17C748 slots[64];
} AudioRing_17C748;

/* peer_read_audio: Copy whole packets from source into buffer up to capacity. Report codecType
 * and return the byte count, or 0 for a closed queue. A draining queue goes idle below four
 * packets. */
s32 peer_read_audio(void *source, s32 *codecType, void *buffer, u32 capacity) {
    AudioRing_17C748 *ring = source;
    AudioSlot_17C748 *slot;
    u32 total = 0;
    u32 size;
    s32 slotIndex;
    s32 start;

    if (ring == 0) {
        return 0;
    }
    slotIndex = ring->head & 0x3F;
    *codecType = ring->codecType;
    start = slotIndex;
    if (ring->state == RING_CLOSED) {
        return 0;
    }
    while (capacity != 0) {
        slot = &ring->slots[slotIndex];
        size = slot->size;
        if (capacity < size) {
            break;
        }
        /* Only a draining queue can skip missing packets. */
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
        slotIndex = (slotIndex + 1) & 0x3F;
        if (slotIndex == start) {
            break;
        }
    }
    if (ring->state == RING_DRAINING && ring->count < 4) {
        ring->state = RING_IDLE;
    }
    return total;
}
/* localdecomp:end peer_read_audio */
TEXT_FILL(1);
