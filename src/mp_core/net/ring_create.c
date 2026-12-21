#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 head;
    u32 reserved[3];
    u32 tail;
} RingControl;

typedef struct {
    u32 length;
    RingControl *control;
} RingConfig;

typedef struct {
    s32 semaphore_id;
    u8 pad04[0x18];
    u8 *read_cursor;
    u8 *write_cursor;
    u32 length;
    u8 *start;
    u8 *limit;
    RingControl *control;
    u8 pad34[0x10];
    DmeBuffer storage;
} Ring;

typedef struct {
    s32 current;
    s32 max_count;
    s32 init_count;
    s32 waiters;
    u32 attr;
    u32 option;
} Semaphore;

extern void *func_0011D534(void *, s32, u32);
extern s32 func_00126260(Semaphore *);
extern s32 net_ring_alloc(void *, s32);
extern s32 net_ring_free(void *);
extern s32 net_ring_alloc_aligned(DmeBuffer *, u32, u32);

/* localdecomp:start net_ring_create */
/* net_ring_create: Allocate a ring and aligned storage using config, reset both shared cursors
 * and set out. Return zero or -1 on allocation failure. */
s32 net_ring_create(RingConfig *config, Ring **out) {
    Ring *ring;
    Semaphore sem;
    s32 semaphoreId;

    ring = 0;
    if (net_ring_alloc(&ring, sizeof(Ring)) != 0) {
        return -1;
    }
    func_0011D534(ring, 0, sizeof(Ring));
    if (net_ring_alloc_aligned(&ring->storage, config->length, 0x40) != 0) {
        net_ring_free(&ring);
        return -1;
    }

    func_0011D534(ring->storage.data, 0, config->length);
    ring->length = config->length;
    ring->start = (u8 *)((u32)ring->storage.data | 0x20000000U);
    ring->limit = (u8 *)((u32)ring->storage.data | 0x20000000U) + config->length;
    ring->control = (RingControl *)((u32)config->control | 0x20000000U);
    ring->control->head = 0;
    ring->control->tail = 0;
    ring->read_cursor = ring->start;
    ring->write_cursor = ring->start;

    func_0011D534(&sem, 0, sizeof(Semaphore));
    sem.init_count = 1;
    sem.max_count = 1;
    semaphoreId = func_00126260(&sem);
    ring->semaphore_id = semaphoreId;
    *out = ring;
    return 0;
}
/* localdecomp:end net_ring_create */

typedef struct {
    u32 data[4];
} Record16;

typedef struct {
    u8 pad00[0x24];
    Record16 local;
    Record16 remote;
} RingDescriptors;

/* localdecomp:start net_ring_get_descriptor */
/* net_ring_get_descriptor: Copy the local 16-byte ring descriptor from record to out for the
 * IOP exchange. Return zero. */
s32 net_ring_get_descriptor(RingDescriptors *record, Record16 *out) {
    *out = record->local;
    return 0;
}
/* localdecomp:end net_ring_get_descriptor */

/* localdecomp:start net_ring_set_descriptor */
/* net_ring_set_descriptor: Store the IOP descriptor from src in record and return zero. */
s32 net_ring_set_descriptor(RingDescriptors *record, Record16 *src) {
    record->remote = *src;
    return 0;
}
/* localdecomp:end net_ring_set_descriptor */
