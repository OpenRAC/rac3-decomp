#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/shared_collision_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00670818 */


typedef struct G_00673160 {
    u8 pad0[0x1A14];
    u8 unk_1A14;
    u8 pad1A15[0x2558 - 0x1A15];
    GadgetEventPeekView *unk_2558;
} G_00673160;

typedef struct Ctx_00673160 {
    u8 pad0[0x364];
    GadgetEventTakeView *unk_364;
    G_00673160 *unk_368;
} Ctx_00673160;

extern s32 net_time_us[];
extern void copy_memory_aligned_us(void *, void *, s32);

/* Looks up in a linked list the entry with id a1 (and a flag bit when a2 is set), checks its timing
 * and sequence number against the hero's, and returns its flag byte; optionally copies the entry
 * (0x50 bytes) to a3, else returns 0. */
s32 gadget_event_peek_us(void *p, s32 a1, s32 a2, s32 a3) {
    Ctx_00673160 *a0 = p;
    u8 id = a1;
    GadgetEventTakeView *e;
    s32 t;

    if (a0->unk_364 == 0) return 0;
    e = a0->unk_364;
    while (e->unk_02 != id || (a2 != 0 && (e->unk_03 & 0xC) == 0)) {
        e = e->event;
        if (e == 0) return 0;
    }
    if (e == 0 || net_time_us[0] < e->unk_04) return 0;
    if (a0->unk_368->unk_1A14 == 0) {
        t = e->gadget_id;
        if (t == 6 || t == 12) {
            s32 b = e->unk_2D;
            s32 c = e->subframe;
            if ((a0->unk_368->unk_2558->unk_C34 < b && b - a0->unk_368->unk_2558->unk_C34 < 100) ||
                (b < a0->unk_368->unk_2558->unk_C34 && b + 256 - a0->unk_368->unk_2558->unk_C34 < 100)) {
                return 0;
            }
            if (a0->unk_368->unk_2558->unk_C34 == b && c < a0->unk_368->unk_2558->unk_C31) return 0;
        }
    }
    if (*(s32 *)((u8 *)a0->unk_368 + 0x478 + id * 0x50) != e->gadget_id) return 0;
    if (a3 != 0) {
        copy_memory_aligned_us((void *)a3, e, 0x50);
        ((struct LevelLoadGameplayRecord *)a3)->slot_id = id;
    }
    return e->unk_03;
}
/* localdecomp:end func_L39_00670818 */
