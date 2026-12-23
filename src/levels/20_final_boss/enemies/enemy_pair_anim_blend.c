#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_003FB2A8 */
extern void moby_anim_blend(u8 *, s32, s32, s32);

/* If the moby is not already blending to animation a1, blends both it and its partner to it (a2
   is the keyframe, a3 the ticks). */
void enemy_pair_anim_blend(u8 *moby, s32 anim, s32 keyframe, s32 ticks) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x43] != anim) {
        moby_anim_blend(moby, anim, keyframe, ticks);
        moby_anim_blend(*(u8 **)(pvars + 0x2EC), anim, keyframe, ticks);
    }
}
/* localdecomp:end func_L20_003FB2A8 */
