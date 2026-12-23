#include "common.h"

/* localdecomp:start func_L31_00346998 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Src_00346998;

typedef struct {
    vu0_q pos;
    vu0_q vel;
    u8 pad20[0x8];
    s32 f28;
} Dst_00346998;

/* Resets a motion record: position copied from the moby, velocity zeroed and the flags word at
   +0x28 cleared. */
void func_L31_00346998(Src_00346998 *moby, Dst_00346998 *motion) {
    vu0_q pos = moby->pos;

    motion->f28 = 0;
    qzero(&motion->vel);
    motion->pos = pos;
}
/* localdecomp:end func_L31_00346998 */
