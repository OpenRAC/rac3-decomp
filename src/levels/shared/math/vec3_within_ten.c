#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003F5248 */
/* vec3_within_ten: 1 when every one of the three components of the vector lies within -10 and 10, else 0.
 * @param vec three floats
 * @return 1 or 0 */
s32 vec3_within_ten(f32 *vec) {
    if (vec[0] < -10.0f) return 0;
    if (vec[1] < -10.0f) return 0;
    if (vec[2] < -10.0f) return 0;
    if (vec[0] > 10.0f) return 0;
    if (vec[1] > 10.0f) return 0;
    if (vec[2] > 10.0f) return 0;
    return 1;
}
/* localdecomp:end func_L40_003F5248 */
