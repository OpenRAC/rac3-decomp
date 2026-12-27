#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_ui_records.h"
/* localdecomp:start func_L03_003B7BF8 */
extern s32 D_001DF540_sda;
typedef int Pair133 __attribute__((mode(DI)));
extern s32 PulseColor(s32,s32,f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} RingCoverSegmentRecordParent;


/*
 * Copies a field pair from the moby's parent, clears a flag bit, and sets its colour from
 * PulseColor driven by a 120-frame cycle of the frame counter.
 */
void ring_cover_segment_update_us(struct RingCoverSegmentRecord *obj) {
    if (obj->parent) {
        *(Pair133 *)&obj->unk_38=*(Pair133 *)&((RingCoverSegmentRecordParent *)obj->parent)->unk_38;
    }
    { s32 time=D_001DF540_sda;
    s32 period=120;
    obj->mode_flags&=0xFF7F;
    obj->glow_color=PulseColor(0x55200000,0x55100000,(time%period)*6.2831855f/(f32)period-3.1415927f);
    }
}
/* localdecomp:end func_L03_003B7BF8 */
