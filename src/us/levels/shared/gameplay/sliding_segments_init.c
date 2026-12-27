#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_003AD358 */
typedef struct {
    s32 done;
    s32 progress;
    s32 duration;
    s32 count;
    s32 sound_slot;
    u8 pad14[0xC];
    s32 ids[8];
    u8 quads[0x80];
} SlidingSegmentsVars;

extern void moby_set_state(void *, s32, s32);
extern u8 *D_L19_001DF71C_003AD358;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xE0];
} SlidingSegmentsInitDataEntry;


/* Initializes a moby: converts its time field to ticks (x60), copies up to 8 quad entries from a
 * table by id, stores the count, and sets state 3 (with timer) or state 1 depending on a flag. */
void sliding_segments_init_us(struct Moby *obj)
{
    SlidingSegmentsVars *p = obj->pvar;
    s32 i;
    s32 *src;
    u8 *dst;

    p->duration = (s32)((f32)p->duration * 60.0f);
    p->sound_slot = -1;
    i = 0;
    if (p->ids[0] >= 0) {
        src = p->ids;
        dst = p->quads;
        do {
            i++;
            *(vu0_q *)dst = ((SlidingSegmentsInitDataEntry *)D_L19_001DF71C_003AD358)[*src].unk_10;
            src++;
            dst += 16;
        } while (i < 8 && *src >= 0);
    }
    p->count = i;
    if (p->done != 0) {
        moby_set_state(obj, 3, -1);
        p->progress = p->duration;
    } else {
        moby_set_state(obj, 1, -1);
        p->progress = 0;
    }
}
/* localdecomp:end func_L19_003AD358 */
