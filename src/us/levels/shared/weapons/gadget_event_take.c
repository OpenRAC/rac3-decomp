#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/shared_collision_records.h"
#include "structs/weapons_types.h"
extern s32 net_time_us[];
extern void copy_memory_aligned_us(void *, void *, s32);

/* localdecomp:start func_L39_00670988 */


typedef struct Net_006732D0 {
    u8 pad0[0xC31];
    u8 unk_C31;
    u8 padC32[2];
    s32 unk_C34;
} Net_006732D0;


typedef struct G_006732D0 {
    u8 pad0[0x450];
    GadgetEventTakeSlot slots[8];
    u8 pad6D0[0x1A14 - 0x6D0];
    u8 unk_1A14;
    u8 pad1A15[0x2558 - 0x1A15];
    Net_006732D0 *unk_2558;
} G_006732D0;

typedef struct Ctx_006732D0 {
    u8 pad0[0x360];
    u8 timer;
    u8 pad361[3];
    GadgetEventTakeView *event;
    G_006732D0 *ratchet;
} Ctx_006732D0;

extern void hero_ammo_use_mp(void *, s32, s32);

/* Finds the entry with the given id (byte +2, optionally needing flag bits 0xC) in the context's
 * linked list, checks its timestamp and a position test, unlinks it, marks it free (0xFF) and
 * decrements the list count; returns 0 when none qualifies. */
s32 gadget_event_take_us(void *p, s32 a1, s32 a2, s32 a3) {
    Ctx_006732D0 *a0 = p;
    u8 id = a1;
    GadgetEventTakeView *e;
    GadgetEventTakeView *prev;
    s32 t;

    if (a0->event == 0) return 0;
    e = a0->event;
    prev = 0;
    while (e->unk_02 != id || (a2 != 0 && (e->unk_03 & 0xC) == 0)) {
        prev = e;
        e = e->event;
        if (e == 0) return 0;
    }
    if (e == 0 || net_time_us[0] < e->unk_04) return 0;
    if (a0->ratchet->unk_1A14 == 0) {
        t = e->gadget_id;
        if (t == 6 || t == 12) {
            s32 b = e->unk_2D;
            s32 c = e->subframe;
            if ((a0->ratchet->unk_2558->unk_C34 < b && b - a0->ratchet->unk_2558->unk_C34 < 100) ||
                (b < a0->ratchet->unk_2558->unk_C34 && b + 256 - a0->ratchet->unk_2558->unk_C34 < 100)) {
                return 0;
            }
            if (a0->ratchet->unk_2558->unk_C34 == b && c < a0->ratchet->unk_2558->unk_C31) return 0;
        }
    }
    if (prev != 0) {
        prev->event = e->event;
    } else {
        a0->event = e->event;
    }
    a0->timer--;
    e->unk_02 = 0xFF;
    if (a0->ratchet->unk_1A14 == 0) {
        if (e->unk_03 == 8) {
            hero_ammo_use_mp(a0->ratchet, e->gadget_id, 1);
        }
    }
    if (a0->ratchet->slots[id].unk_28 != e->gadget_id) return 0;
    if (a3 != 0) {
        copy_memory_aligned_us((void *)a3, e, 0x50);
        ((struct LevelLoadGameplayRecord *)a3)->slot_id = id;
    }
    return e->unk_03;
}
/* localdecomp:end func_L39_00670988 */
