#include "common.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 head;
} NetRingHead;

typedef struct {
    s32 semaphore_id;
    s32 count;
    u8 pad08[0x14];
    u8 *read_cursor;
    u8 *write_cursor;
    u32 length;
    u8 *start;
    u8 *limit;
    NetRingHead *control;
    u8 pad34[0x10];
    DmeBuffer storage;
} NetWriteRing;

extern s32 func_00126270(s32);
extern void *func_0011D534(void *, s32, u32);
extern s32 net_ring_free(void *);
extern s32 net_ring_free_aligned(DmeBuffer *);

/* localdecomp:start net_ring_destroy */
/* net_ring_destroy: Delete the semaphore and release storage and handle. Return zero. */
s32 net_ring_destroy(NetWriteRing *handle) {
    NetWriteRing *ring = handle;

    func_00126270(ring->semaphore_id);
    net_ring_free_aligned(&ring->storage);
    net_ring_free(&ring);
    return 0;
}
/* localdecomp:end net_ring_destroy */
/* localdecomp:start net_ring_reserve */
/* net_ring_reserve: Reserve size payload bytes plus a header in ring. Return spans in out1 and
 * out2 with capacities len1 and len2. Return -1 if full or zero on success. */
s32 net_ring_reserve(NetWriteRing *ring, u32 size, u8 **out1, u32 *len1, u8 **out2, u32 *len2) {
    u32 blocks;
    u32 total;
    u8 *head;
    u32 wrapSpace;
    u32 linearSpace;
    u32 *header;
    u32 linearBytes;
    u32 wrappedBytes;

    blocks = (size + 8) / 64 + (((size + 8) & 0x3F) != 0);
    total = blocks * 64;
    head = ring->start + ring->control->head;
    if (head < ring->write_cursor) {
        wrapSpace = head - ring->start;
        linearSpace = ring->limit - ring->write_cursor;
    } else if (ring->write_cursor < head) {
        linearSpace = head - ring->write_cursor;
        wrapSpace = 0;
    } else {
        wrapSpace = head - ring->start;
        linearSpace = ring->limit - head;
    }
    if (wrapSpace != 0)
        /* Leave one block free so the producer cannot catch the consumer. */
        wrapSpace -= 64;
    else
        linearSpace -= 64;
    if (linearSpace + wrapSpace < total)
        return -1;
    header = (u32 *)ring->write_cursor;
    func_0011D534(header, 0, 8);
    header[0] = size;
    header[1] = blocks;
    *out1 = (u8 *)(header + 2);
    *out2 = 0;
    linearBytes = total < linearSpace ? total : linearSpace;
    ring->write_cursor += linearBytes;
    *len1 = linearBytes - 8;
    *len2 = 0;
    if (ring->write_cursor >= ring->limit) {
        wrappedBytes = total < linearSpace ? 0 : total - linearSpace;
        ring->write_cursor = ring->start;
        *len2 = wrappedBytes;
        if (wrappedBytes != 0) {
            *out2 = ring->start;
            ring->write_cursor += wrappedBytes;
        }
    }
    ring->count++;
    return 0;
}
/* localdecomp:end net_ring_reserve */

/* localdecomp:start func_001481C0 */
/* net_ring_commit_stub: Finish a ring reservation without further work. Return zero. */
s32 func_001481C0(void) {
    return 0;
}
/* localdecomp:end func_001481C0 */
