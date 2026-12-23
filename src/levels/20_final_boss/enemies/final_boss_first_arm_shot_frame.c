#include "common.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003D6AE0 */
extern s32 anim_frame_reached(void *, f32);

/* Returns 1 if the moby's animation has just passed frame 112, 120, 128, 136 or 144 (the boss's
   first set of shot timings). */
s32 final_boss_first_arm_shot_frame(void *moby) {
    if (anim_frame_reached(moby, 112.0f) || anim_frame_reached(moby, 120.0f) ||
        anim_frame_reached(moby, 128.0f) || anim_frame_reached(moby, 136.0f) ||
        anim_frame_reached(moby, 144.0f)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L20_003D6AE0 */

/* localdecomp:start func_L20_003D6B78 */
extern s32 anim_frame_reached(void *, f32);

/* Returns 1 if the moby's animation has just passed frame 116, 124, 132 or 140 (the boss's
   second set of shot timings, between the first set's). */
s32 final_boss_second_arm_shot_frame(void *moby) {
    if (anim_frame_reached(moby, 116.0f) || anim_frame_reached(moby, 124.0f) ||
        anim_frame_reached(moby, 132.0f) || anim_frame_reached(moby, 140.0f)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L20_003D6B78 */
