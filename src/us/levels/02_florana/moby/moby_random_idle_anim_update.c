#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "structs/florana_records.h"

/* localdecomp:start func_L02_0034F320 */
s32 rand_below_us(s32);
void moby_anim_blend_us(void *, s32, s32, s32);

/* Steps a moby's idle animation: on state 0 and when an animation ends, picks a random animation
 * (rand_below) and blends to it with moby_anim_blend. */
void moby_random_idle_anim_update_us(struct MobyRandomIdleRecord *arg0) {
    s32 temp_s0_2;
    s32 temp_s1;
    u8 temp_s0;
    u8 temp_s0_3;

    if ((arg0->state) == 0) {
        temp_s0 = arg0->temp_s0;
        if (temp_s0 != rand_below_us(4)) {
            temp_s1 = rand_below_us(4);
            temp_s0_2 = rand_below_us(2);
            moby_anim_blend_us(arg0, temp_s1, temp_s0_2, rand_below_us(0xA));
        }
        arg0->state = 1U;
    }
    if ((arg0->state) == 1) {
        if ((arg0->anim_flags) & 2) {
            temp_s0_3 = arg0->temp_s0;
            if (temp_s0_3 != rand_below_us(4)) {
                moby_anim_blend_us(arg0, rand_below_us(4), 0, 0x14);
            }
        }
    }
}
/* localdecomp:end func_L02_0034F320 */
