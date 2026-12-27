#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003B2618 */
extern void moby_anim_blend(void *, s32, s32, s32);

/* Blends the boss and both its part mobys to an animation sequence, unless the boss is already
   playing it. */
void final_boss_anim_blend(struct Moby *moby, s32 sequence, s32 keyframe, s32 ticks) {
    struct FinalL20BossVars *pvars = moby->pvar;
    if (moby->cur_seq != sequence) {
        moby_anim_blend(moby, sequence, keyframe, ticks);
        moby_anim_blend(pvars->turret, sequence, keyframe, ticks);
        moby_anim_blend(&pvars->cannon->bsphere, sequence, keyframe, ticks);
    }
}
/* localdecomp:end func_L20_003B2618 */
