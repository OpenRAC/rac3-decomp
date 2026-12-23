#include "common.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_003FB350 */
/* Returns 1 if the moby's current or next animation is 7, 8, 0xB or 0xC, else 0. */
s32 soldier_bot_l20_torso_in_aim_anim(void *moby) {
    s32 result;
    s32 current_anim;
    u8 next_anim;

    result = 0;
    current_anim = *(u8 *)((u8 *)moby + 0x42);
    if (((u32) (current_anim - 7) < 2U) || ((current_anim & 0xFF) == 0xB) || ((current_anim & 0xFF) == 0xC) || (next_anim = (*(u8 *)((u8 *)moby + 0x43)), (next_anim == 7)) || (next_anim == 8) || (next_anim == 0xB) || (next_anim == 0xC)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L20_003FB350 */

/* localdecomp:start func_L20_003FB3B0 */
/* Returns 1 if the moby's current or next animation is 0x12 or 0x13, else 0. */
s32 soldier_bot_l20_in_thruster_anim(void *moby) {
    s32 result;
    u8 next_anim;

    result = 0;
    if (((u32) ((*(u8 *)((u8 *)moby + 0x42)) - 0x12) < 2U) || (next_anim = (*(u8 *)((u8 *)moby + 0x43)), (next_anim == 0x13)) || (next_anim == 0x12)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L20_003FB3B0 */
