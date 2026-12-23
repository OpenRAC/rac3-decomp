#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_00379410 */
typedef int u128_00378010 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void laser_relay_init(u8 *);
extern void moby_update_bounds(u8 *);
/* Spawns the glowing relay (class 6239) at a point where a laser beam is redirected and returns
   it, or 0 if it could not be spawned. */
u8 *laser_relay_spawn(u128_00378010 *position) {
    u8 *relay = moby_spawn(6239, 128);
    if (relay != 0) {
        *(s16 *)(relay + 50) = 64;
        relay[48] = 40;
        relay[32] = 0;
        *(u128_00378010 *)(relay + 16) = *position;
        laser_relay_init(relay);
        moby_update_bounds(relay);
    }
    return relay;
}
/* localdecomp:end func_L04_00379410 */
