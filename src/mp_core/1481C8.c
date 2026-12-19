#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 head;
    u32 reserved[3];
    u32 tail;
} RingControl_1481C8;

typedef struct {
    s32 semaphore_id;
    s32 count;
    s32 dma_ids[5];
    u8 *read_cursor;
    u8 *write_cursor;
    u32 length;
    u8 *start;
    u8 *limit;
    RingControl_1481C8 *control;
} Ring_1481C8;

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001481C8);
/* localdecomp:start func_001483A0 */
s32 func_001483A0(Ring_1481C8 *ring, u8 **out1, u32 *len1, u8 **out2, u32 *len2) {
    u32 *hdr;
    u8 *data;
    u8 *end;
    u32 size;
    u32 first;
    u32 rest;

    *out1 = 0;
    *len1 = 0;
    *out2 = 0;
    *len2 = 0;
    hdr = (u32 *)ring->read_cursor;
    if ((u8 *)hdr == ring->start + ring->control->tail)
        return 0;
    data = (u8 *)(hdr + 2);
    *out1 = data;
    size = hdr[1] << 6;
    end = (u8 *)hdr + size;
    if (ring->limit < end) {
        first = ring->limit - data;
        rest = size - (ring->limit - (u8 *)hdr);
        *len1 = first;
        *out2 = ring->start;
        *len2 = hdr[0] - first;
        ring->read_cursor = ring->start + rest;
    } else {
        *len1 = hdr[0];
        ring->read_cursor += size;
        if (ring->limit == end)
            ring->read_cursor = ring->start;
    }
    ring->count++;
    return 0;
}
/* localdecomp:end func_001483A0 */
