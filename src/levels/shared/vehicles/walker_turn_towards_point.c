#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_00454940 */
extern s32 walker_turn_towards_direction(u8 *a0, f32 *a1);

/* Turns a walking moby towards a point. Returns what the turn towards that direction returns. */
s32 walker_turn_towards_point(u8 *moby, u8 *point) {
    vu0_v4 direction;
    vec_sub_ab(&direction, point, moby + 0x10);
    return walker_turn_towards_direction(moby, &direction.x);
}
/* localdecomp:end func_L05_00454940 */

/* localdecomp:start func_L05_00454970 */
extern s32 has_varying_gravity;
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(u8 *, f32);
extern u8 *moby_get_walker(u8 *);
extern f32 walker_gravity_turn(u8 *, u8 *, f32 *, s32);
/* Turns a walking moby towards a direction, by yaw, or in levels with varying gravity about its
   own up axis. In the latter case returns 1 once the leftover turn is within the walker's
   tolerance (+0x30). */
s32 walker_turn_towards_direction(u8 *moby, f32 *direction) {
    u8 *walker;
    if (has_varying_gravity == 0) {
        return walker_turn_towards(moby, fast_atan2(direction[0], direction[1]));
    }
    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 0;
    }
    if (*(f32 *)(walker + 48) < walker_gravity_turn(moby, walker, direction, 0)) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L05_00454970 */
