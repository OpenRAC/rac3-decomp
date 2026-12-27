#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_003AD358 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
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

    p->unk_08 = (s32)((f32)p->unk_08 * 60.0f);
    p->unk_10 = -1;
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
    p->unk_0C = i;
    if (p->unk_00 != 0) {
        moby_set_state(obj, 3, -1);
        p->unk_04 = p->unk_08;
    } else {
        moby_set_state(obj, 1, -1);
        p->unk_04 = 0;
    }
}
/* localdecomp:end func_L19_003AD358 */
