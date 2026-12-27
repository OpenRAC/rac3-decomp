#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00346998 */
#include "vu0.h"


typedef struct {
    vu0_q pos;
    vu0_q vel;
    u8 pad20[0x8];
    s32 unk_28;
} VidcomicMotion;

/*
 * Resets a motion record: position copied from the moby, velocity zeroed and the flags word
 * cleared.
 */
void vidcomic_motion_reset(struct Moby *moby, VidcomicMotion *motion) {
    vu0_q pos = *(vu0_q *)&moby->position;

    motion->unk_28 = 0;
    qzero(&motion->vel);
    motion->pos = pos;
}
/* localdecomp:end func_L31_00346998 */
