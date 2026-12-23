#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_0050BF40 */
extern s32 hero_anim_jump_pending_us[] __attribute__((section(".data")));

/* Stores value in a global (`hero_anim_jump_pending_us`), replacing -1 with 5, and returns the stored value. */
s32 hero_anim_jump_next_step_us(s32 value) {
    if (value == -1) {
        value = 5;
    }
    hero_anim_jump_pending_us[0] = value;
    return value;
}
/* localdecomp:end func_L01_0050BF40 */
