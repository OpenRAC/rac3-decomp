#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

/*
 * NTSC-U version of `vidcomic_conveyor_carry_hero`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
/* localdecomp:start func_L30_0039F688 */
extern struct Hero hero_us;
extern f32 D_L30_001E2258_0039F688 __attribute__((section(".data")));
extern f32 D_L30_001DE8C0_0039F688;
extern f32 angle_between_us(f32, f32);


/* When the hero's lock target is this moby, sets the hero's turn rate to a global rate per frame,
 * positive or negative by whether the angle to a global target is under 90 degrees. */
void vidcomic_conveyor_carry_hero_us(struct Hero *a0) {
    struct Hero *h = &hero_us;
    if (h->ground_moby == a0 && h->ground_frames != 0) {
        if (angle_between_us(a0->intended_vel.z, D_L30_001E2258_0039F688) < 1.5707964f) {
            h->carry_accum.x = D_L30_001DE8C0_0039F688 * 0.0166666675f;
        } else {
            h->carry_accum.x = -(D_L30_001DE8C0_0039F688 * 0.0166666675f);
        }
    }
}
/* localdecomp:end func_L30_0039F688 */
