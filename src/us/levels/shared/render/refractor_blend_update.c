#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00366058 */
extern s32 hero_state_us[];
extern s32 D_L01_001E1CE0_00366058;
extern f32 refractor_blend_us;

/* Steps a counter up to 40 while the flag in `hero_state_us` is 1, else down to 0, and stores the
 * counter divided by 40 as a 0..1 fade fraction. */
void refractor_blend_update_us(void) {
    s32 incremented;
    s32 decremented;
    if (hero_state_us[0] == 1) {
        incremented = D_L01_001E1CE0_00366058 + 1;
        D_L01_001E1CE0_00366058 = incremented;
        if (incremented >= 41) {
            D_L01_001E1CE0_00366058 = 40;
        }
    } else {
        decremented = D_L01_001E1CE0_00366058 - 1;
        D_L01_001E1CE0_00366058 = decremented;
        if (decremented < 0) {
            D_L01_001E1CE0_00366058 = 0;
        }
    }
    refractor_blend_us = (f32)D_L01_001E1CE0_00366058 / 40.0f;
}
/* localdecomp:end func_L01_00366058 */
