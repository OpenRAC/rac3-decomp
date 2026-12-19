#include "common.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 head;
} RingControl_147FF0;

typedef struct {
    s32 semaphore_id;
    s32 count;
    u8 pad08[0x14];
    u8 *read_cursor;
    u8 *write_cursor;
    u32 length;
    u8 *start;
    u8 *limit;
    RingControl_147FF0 *control;
    u8 pad34[0x10];
    DmeBuffer storage;
} Ring_147FF0;

extern s32 func_00126270(s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0014A3C8(void *);
extern s32 func_0014A418(DmeBuffer *);

/* localdecomp:start func_00147FF0 */
s32 func_00147FF0(Ring_147FF0 *handle) {
    Ring_147FF0 *ring = handle;

    func_00126270(ring->semaphore_id);
    func_0014A418(&ring->storage);
    func_0014A3C8(&ring);
    return 0;
}
/* localdecomp:end func_00147FF0 */
/* localdecomp:start func_00148030 */
s32 func_00148030(Ring_147FF0 *ring, u32 size, u8 **out1, u32 *len1, u8 **out2, u32 *len2) {
    u32 blocks;
    u32 total;
    u8 *pos;
    u32 before;
    u32 after;
    u32 *hdr;
    u32 n;
    u32 rest;

    blocks = (size + 8) / 64 + (((size + 8) & 0x3F) != 0);
    total = blocks * 64;
    pos = ring->start + ring->control->head;
    if (pos < ring->write_cursor) {
        before = pos - ring->start;
        after = ring->limit - ring->write_cursor;
    } else if (ring->write_cursor < pos) {
        after = pos - ring->write_cursor;
        before = 0;
    } else {
        before = pos - ring->start;
        after = ring->limit - pos;
    }
    if (before != 0)
        before -= 64;
    else
        after -= 64;
    if (after + before < total)
        return -1;
    hdr = (u32 *)ring->write_cursor;
    func_0011D534(hdr, 0, 8);
    hdr[0] = size;
    hdr[1] = blocks;
    *out1 = (u8 *)(hdr + 2);
    *out2 = 0;
    n = total < after ? total : after;
    ring->write_cursor += n;
    *len1 = n - 8;
    *len2 = 0;
    if (ring->write_cursor >= ring->limit) {
        rest = total < after ? 0 : total - after;
        ring->write_cursor = ring->start;
        *len2 = rest;
        if (rest != 0) {
            *out2 = ring->start;
            ring->write_cursor += rest;
        }
    }
    ring->count++;
    return 0;
}
/* localdecomp:end func_00148030 */
