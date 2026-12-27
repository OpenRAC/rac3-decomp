#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"


/* declared by functions of L19_003ADE70.c, which this file was cut from */

/* localdecomp:start func_L19_003AF080 */
#include "vu0.h"
typedef struct {
    s32 done;
    s32 progress;
    s32 duration;
    s32 count;
    s32 sound_slot;
    u8 pad14[0xC];
    s32 ids[8];
    vu0_q positions[8];
} SlidingSegmentsPlaceVars;
extern u8 *moby_array;
extern void vec_scale(void *, void *, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} SlidingSegmentsPlaceSegmentUnk24;


/* Places each segment moby according to the extension progress: they slide back along the line
   of the first two positions, and the ones not yet out are hidden and lose their collision. */
void sliding_segments_place(struct Moby *moby) {
    SlidingSegmentsPlaceVars *pvars = moby->pvar;
    f32 extent = (f32)pvars->progress / (f32)pvars->duration;
    vu0_q work[3];
    s32 i;
    work[0] = *(vu0_q *)&((struct Moby *)moby_array)[pvars->ids[0]].position;
    vec_sub_ab(&work[1], &pvars->positions[1], &pvars->positions[0]);
    vec_scale(&work[2], &work[1], (1.0f - extent) * (f32)pvars->count);
    for (i = 0; i < pvars->count; i++) {
        struct SlidingSegmentsPlaceSegment *segment = moby_array + (pvars->ids[i] << 8);
        vec_sub_ab(&segment->unk_10, &pvars->positions[i], &work[2]);
        if ((f32)(i + 1) / (f32)pvars->count <= 1.0f - extent) {
            segment->unk_34 |= 0x41;
            segment->unk_98 = 0;
        } else {
            segment->unk_34 &= 0xFFBE;
            segment->unk_98 = ((SlidingSegmentsPlaceSegmentUnk24 *)segment->unk_24)->unk_10;
        }
    }
}
/* localdecomp:end func_L19_003AF080 */
