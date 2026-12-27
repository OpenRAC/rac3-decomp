#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L04_00379410 */
extern struct Moby *moby_spawn(s32, s32);
extern void laser_relay_init(struct LaserRelayRecord *);
extern void moby_update_bounds(struct LaserRelayRecord *);
/* Spawns the glowing relay (class 6239) at a point where a laser beam is redirected and returns
   it, or 0 if it could not be spawned. */
struct LaserRelayRecord *laser_relay_spawn(vu0_q *position) {
    struct Moby *relay = moby_spawn(6239, 128);
    if (relay != 0) {
        relay->draw_dist = 64;
        relay->update_dist = 40;
        relay->state = 0;
        *(vu0_q *)&relay->position = *position;
        laser_relay_init(relay);
        moby_update_bounds(relay);
    }
    return relay;
}
/* localdecomp:end func_L04_00379410 */
