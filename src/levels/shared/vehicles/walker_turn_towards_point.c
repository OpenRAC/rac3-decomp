#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L05_00454940 */
extern s32 walker_turn_towards_direction(struct Moby *a0, f32 *a1);

/* Turns a walking moby towards a point. Returns what the turn towards that direction returns. */
s32 walker_turn_towards_point(struct Moby *moby, u8 *point) {
    vu0_v4 direction;
    vec_sub_ab(&direction, point, &moby->position);
    return walker_turn_towards_direction(moby, &direction.x);
}
/* localdecomp:end func_L05_00454940 */

/* localdecomp:start func_L05_00454970 */
extern s32 has_varying_gravity;
extern f32 fast_atan2(f32, f32);
extern s32 walker_turn_towards(struct Moby *, f32);
extern struct WalkerRecord *moby_get_walker(struct Moby *);
extern f32 walker_gravity_turn(struct Moby *, struct WalkerRecord2 *, f32 *, s32);
/*
 * Turns a walking moby towards a direction, by yaw, or in levels with varying gravity about its
 * own up axis. In the latter case returns 1 once the leftover turn is within the walker's
 * tolerance.
 */
s32 walker_turn_towards_direction(struct Moby *moby, f32 *direction) {
    struct WalkerRecord *walker;
    if (has_varying_gravity == 0) {
        return walker_turn_towards(moby, fast_atan2(direction[0], direction[1]));
    }
    walker = moby_get_walker(moby);
    if (walker == 0) {
        return 0;
    }
    if (walker->turn_limit < walker_gravity_turn(moby, walker, direction, 0)) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L05_00454970 */
