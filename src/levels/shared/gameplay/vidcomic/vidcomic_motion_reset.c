#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_00346998 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} MotionSourceMoby;

typedef struct {
    vu0_q pos;
    vu0_q vel;
    u8 pad20[0x8];
    s32 f28;
} VidcomicMotion;

/* Resets a motion record: position copied from the moby, velocity zeroed and the flags word at
   +0x28 cleared. */
void vidcomic_motion_reset(MotionSourceMoby *moby, VidcomicMotion *motion) {
    vu0_q pos = moby->pos;

    motion->f28 = 0;
    qzero(&motion->vel);
    motion->pos = pos;
}
/* localdecomp:end func_L31_00346998 */
