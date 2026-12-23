#include "common.h"

/* localdecomp:start func_L20_003FB2A8 */
extern void func_003C3A10(u8 *, s32, s32, s32);

/* If the moby is not already blending to animation a1, blends both it and its partner to it (a2
   is the keyframe, a3 the ticks). */
void func_L20_003FB2A8(u8 *moby, s32 anim, s32 keyframe, s32 ticks) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x43] != anim) {
        func_003C3A10(moby, anim, keyframe, ticks);
        func_003C3A10(*(u8 **)(pvars + 0x2EC), anim, keyframe, ticks);
    }
}
/* localdecomp:end func_L20_003FB2A8 */
