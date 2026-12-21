#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_ring_alloc(void *, s32);
extern s32 net_ring_free(void *);
extern s32 net_ring_alloc_aligned(DmeBuffer *, u32, u32);
extern s32 net_ring_free_aligned(DmeBuffer *);
/* --- end of declarations from other files --- */

extern s32 dme_heap_alloc(void *, unsigned long);
extern s32 dme_heap_free(void *);
extern s32 dme_buffer_alloc(DmeBuffer *, u32, u16);
extern s32 dme_buffer_free(DmeBuffer *);

/* localdecomp:start net_ring_alloc */
/* net_ring_alloc: Allocate size bytes through the runtime allocator into out. Return zero or -1
 * on failure. */
s32 net_ring_alloc(void *out, s32 size) {
    return dme_heap_alloc(out, size) ? -1 : 0;
}
/* localdecomp:end net_ring_alloc */

/* localdecomp:start net_ring_free */
/* net_ring_free: Release the allocation referenced by slot. Return zero or -1 on failure. */
s32 net_ring_free(void *slot) {
    return dme_heap_free(slot) ? -1 : 0;
}
/* localdecomp:end net_ring_free */

/* localdecomp:start net_ring_alloc_aligned */
/* net_ring_alloc_aligned: Allocate size bytes at alignment and fill out with the buffer
 * descriptor. Return zero or -1 on failure. */
s32 net_ring_alloc_aligned(DmeBuffer *out, u32 size, u32 alignment) {
    return dme_buffer_alloc(out, size, alignment) ? -1 : 0;
}
/* localdecomp:end net_ring_alloc_aligned */

/* localdecomp:start net_ring_free_aligned */
/* net_ring_free_aligned: Release the backing allocation of buffer. Return zero or -1 on
 * failure. */
s32 net_ring_free_aligned(DmeBuffer *buffer) {
    return dme_buffer_free(buffer) ? -1 : 0;
}
/* localdecomp:end net_ring_free_aligned */
