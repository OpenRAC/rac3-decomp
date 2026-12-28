#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"

/* localdecomp:start func_L06_00350AC8 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void megabot_change_walk_anim(u8 *, u8 *, s32);
extern void megabot_set_body_anim(u8 *, u8 *, s32, s32, s32);
/* Switches to animation 5, 0x14 or 0x15 if it is not already playing, setting the matching
   walking speed; 0x15 has a negative one (probably walking backwards). Other values do nothing.
   */
void megabot_set_walk_anim_us(struct Moby *a0, u8 *a1, s32 st) {
    if (a0->cur_seq == st) {
        return;
    }
    switch (st) {
    case 5:
        walker_set_params(a0, 0.004166667f, 0.16666667f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        megabot_change_walk_anim(a0, a1, 5);
        break;
    case 0x14:
        walker_set_params(a0, 0.003888889f, 0.083333336f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        megabot_set_body_anim(a0, a1, 0x14, 0, 10);
        break;
    case 0x15:
        walker_set_params(a0, 0.003888889f, -0.083333336f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        megabot_set_body_anim(a0, a1, 0x15, 0, 10);
        break;
    }
}
/* localdecomp:end func_L06_00350AC8 */
