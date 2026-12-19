/* Near miss of func_001481C8 (src/mp_core/1481C8.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 59 diff (tools/check.py --target mp_core).
   What differs: gcse's PRE hoists `wr - start` into all three branches (retail computes it
   only in the wrap branch and again in the tail), which shifts registers and the stores after
   it; retail also loads ring->count into $v0 (here $v1). Writing the tail as
   `control->tail = ring->write_cursor - start` removes the PRE hoist and gives retail's shape
   for the tail, but 75 diff: start gets $t2 (retail $a3), the first test is beqz (retail beql)
   and the dma[0].addr store of the first branch is not shared with the third. Also tried:
   constant dma[0]/dma[1] indexes (83), `wr > rd` tests (75), ring->start in the tail (75),
   read/write locals (79). Ring_1481C8 here has the fields past `control` that the file's
   declaration leaves out. */
#include "common.h"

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
    u8 pad34[4];
    u8 *iop_data;
    u8 pad3C[4];
    u8 *iop_control;
} Ring_1481C8;

typedef struct {
    void *data;
    void *addr;
    u32 size;
    u32 mode;
} DmaData_1481C8;

extern void *func_0011D534(void *, s32, u32);
extern s32 func_00126600(s32);
extern s32 func_00126620(DmaData_1481C8 *, s32);

s32 func_001481C8(Ring_1481C8 *ring) {
    DmaData_1481C8 dma[3];
    s32 *ids;
    s32 i;
    s32 free_slot;
    s32 n;
    u32 saved;
    s32 id;
    u8 *wr;
    u8 *rd;
    u8 *start;
    RingControl_1481C8 *control;

    ids = ring->dma_ids;
    n = 0;
    free_slot = -1;
    for (i = 0; i < 5; i++) {
        if (ids[i] != 0) {
            if (func_00126600(ids[i]) >= 0)
                continue;
            ids[i] = 0;
        }
        free_slot = i;
    }
    if (free_slot == -1)
        return 0;
    if (ring->count == 0)
        return 0;
    func_0011D534(dma, 0, sizeof(dma));
    wr = ring->write_cursor;
    rd = ring->read_cursor;
    if (rd < wr) {
        start = ring->start;
        dma[n].data = rd;
        dma[n].size = wr - rd;
        dma[n].addr = ring->iop_data + (rd - start);
    } else if (wr < rd) {
        start = ring->start;
        dma[n].data = rd;
        dma[n].size = ring->limit - rd;
        dma[n].addr = ring->iop_data + (rd - start);
        n++;
        dma[n].data = start;
        dma[n].addr = ring->iop_data;
        dma[n].size = wr - start;
    } else {
        start = ring->start;
        dma[n].data = start;
        dma[n].size = ring->length;
        dma[n].addr = ring->iop_data;
    }
    control = ring->control;
    n++;
    saved = control->tail;
    control->tail = wr - start;
    dma[n].data = &control->tail;
    dma[n].size = 0x10;
    dma[n].addr = ring->iop_control + 0x10;
    id = func_00126620(dma, n + 1);
    ids[free_slot] = id;
    if (id != 0) {
        ring->read_cursor = ring->write_cursor;
        ring->count = 0;
    } else {
        ring->control->tail = saved;
    }
    return 0;
}
