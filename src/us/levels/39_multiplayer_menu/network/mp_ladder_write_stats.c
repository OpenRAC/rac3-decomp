#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006D46A0 */
extern s32 net_write_ladder_stats_us(s32, s32);

/* Calls `net_write_ladder_stats_us` with the second and third arguments and returns its result; the first
 * argument is unused. */
s32 mp_ladder_write_stats_us(s32 unused, s32 first, s32 second) {
    return net_write_ladder_stats_us(first, second);
}
/* localdecomp:end func_L39_006D46A0 */
