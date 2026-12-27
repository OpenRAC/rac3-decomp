#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_00349958 */
extern f32 moby_anim_frame_position(struct Moby *);
extern f32 approach_float(f32 *, f32, f32);
extern f32 moby_jump_anim_speed_step;
__asm__(".extern D_L32_001DD000, 4");

/* Eases the moby's animation speed towards the rate that would reach animation frame f in a1
   ticks, limited to 0 to 2. Always returns 0. */
s32 moby_anim_reach_frame(struct Moby *moby, s32 ticks, f32 frame) {
    f32 remaining = frame - moby_anim_frame_position(moby);
    f32 speed;

    remaining = remaining + remaining;
    speed = remaining / (f32)ticks;
    if (speed > 2.0f) {
        speed = 2.0f;
    } else if (speed < 0.0f) {
        speed = 0.0f;
    }
    approach_float(&moby->anim_speed, speed, moby_jump_anim_speed_step);
    return 0;
}
/* localdecomp:end func_L32_00349958 */
