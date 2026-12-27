#include "common.h"
#include "names/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003CEC48 */
extern s32 annihilation_moby_base;
s32 arena_enemy_is_done(s32);
s32 arena_group_is_done(void);

/* Returns 1 if the robot may engage: its walker flag at 0x144 is 1 and the optional mobys or
   groups it waits for allow it. */
s32 blade_bot_can_engage(struct Moby *moby) {
    struct BladeBotVars *vars;
    s32 link;

    vars = moby->pvar;
    if (vars->target_info.valid != 1) {
        return 0;
    }
    link = vars->link_420;
    if (link != -1) {
        if (arena_enemy_is_done(annihilation_moby_base + (link << 8)) == 0) {
            return 0;
        }
    }
    link = vars->link_424;
    if (link != -1) {
        if (arena_group_is_done() == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003CEC48 */

/* localdecomp:start func_L07_003CECD0 */
extern f32 D_L07_001DE720_sda;
__asm__(".extern D_L07_001DE720_sda, 4");

/* Returns the byte value b moved toward a by the fraction `blade_bot_trail_color_blend`. */
s32 byte_lerp(u8 target, u8 base) {
    if (target > base) {
        return (s32)((f32)base + D_L07_001DE720_sda * (f32)(target - base)) & 0xFF;
    }
    return (s32)((f32)base - D_L07_001DE720_sda * (f32)(base - target)) & 0xFF;
}
/* localdecomp:end func_L07_003CECD0 */
