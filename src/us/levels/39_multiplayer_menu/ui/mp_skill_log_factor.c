#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_006DE168 */
extern f32 D_001A6BC4 __attribute__((section(".data")));

/* Return the natural logarithm of ten divided by the rating scale for the expected score
   calculation. */
f32 mp_skill_log_factor_us(void) {
    return 2.3025851f / D_001A6BC4;
}
/* localdecomp:end func_L39_006DE168 */
