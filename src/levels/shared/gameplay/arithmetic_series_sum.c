#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L40_003F2158 */
/* Sum of count terms of an arithmetic series: count * first + (count-1) * count * step / 2. */
float arithmetic_series_sum(int count, float first, float step)
{
    return (float)count * first + (float)((count - 1) * count) * step * 0.5f;
}
/* localdecomp:end func_L40_003F2158 */

/* localdecomp:start func_L40_003F2198 */
/* The step that makes a count-term series fall by total over its terms: -total / (count - 1). */
f32 arithmetic_series_step(s32 count, f32 total) {
    return -total / (f32) (count - 1);
}
/* localdecomp:end func_L40_003F2198 */
