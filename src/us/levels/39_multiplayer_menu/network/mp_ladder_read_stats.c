#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006D46C0 */
extern s32 net_read_ladder_stats_us(s32, s32, s32);

/* Wrapper that drops its first argument and returns `net_read_ladder_stats_us` called with the other three. */
s32 mp_ladder_read_stats_us(s32 unused, s32 first, s32 second, s32 third) {
    return net_read_ladder_stats_us(first, second, third);
}
/* localdecomp:end func_L39_006D46C0 */
