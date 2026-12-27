#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"

/* localdecomp:start func_L10_003B9078 */
extern void moby_anim_blend(void *, s32, s32, s32);

/* Blends the armed enemy and its weapon moby to the same animation sequence, unless the body is
   already playing it. */
void armed_walker_anim_blend(struct Moby *moby, s32 sequence, s32 frame, s32 blend_frames) {
    struct ArmedWalkerVars *pvars = moby->pvar;
    if (moby->cur_seq != sequence) {
        moby_anim_blend(moby, sequence, frame, blend_frames);
        moby_anim_blend(&pvars->held_moby->bsphere, sequence, frame, blend_frames);
    }
}
/* localdecomp:end func_L10_003B9078 */
