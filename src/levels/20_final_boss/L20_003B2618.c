#include "common.h"

/* localdecomp:start func_L20_003B2618 */
extern void func_003C3A10(u8 *, s32, s32, s32);

/* Blends the boss and both its part mobys to an animation sequence, unless the boss is already
   playing it. */
void func_L20_003B2618(u8 *moby, s32 sequence, s32 keyframe, s32 ticks) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x43] != sequence) {
        func_003C3A10(moby, sequence, keyframe, ticks);
        func_003C3A10(*(u8 **)(pvars + 0x2E4), sequence, keyframe, ticks);
        func_003C3A10(*(u8 **)(pvars + 0x2E0), sequence, keyframe, ticks);
    }
}
/* localdecomp:end func_L20_003B2618 */
