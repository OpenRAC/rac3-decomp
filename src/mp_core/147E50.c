#include "structs/mp_dme.h"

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
extern s32 func_0014A3A0(void *, s32);
extern s32 func_0014A3C8(void *);
extern s32 func_0014A3F0(DmeBuffer *, u32, u32);

/* localdecomp:start func_00147E50 */
s32 func_00147E50(RingConfig *config, Ring **out) {
    Ring *ring;
    Semaphore sem;
    s32 id;

    ring = 0;
    if (func_0014A3A0(&ring, sizeof(Ring)) != 0) {
        return -1;
    }
    func_0011D534(ring, 0, sizeof(Ring));
    if (func_0014A3F0(&ring->storage, config->length, 0x40) != 0) {
        func_0014A3C8(&ring);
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
    id = func_00126260(&sem);
    ring->semaphore_id = id;
    *out = ring;
    return 0;
}
/* localdecomp:end func_00147E50 */
