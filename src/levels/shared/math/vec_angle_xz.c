#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0034C9F8 */
extern f32 angle_wrap_front(f32 a);
extern f32 fast_atan2(f32 a, f32 b);

/* Returns the angle of a vector in the x-z plane, handling a zero x as straight up or down. */
f32 vec_angle_xz(f32 *vector) {
    if (vector[0] == 0.0f) {
        if (vector[2] > 0.0f) {
            return angle_wrap_front(1.5707964f);
        }
        return angle_wrap_front(-1.5707964f);
    }
    return fast_atan2(vector[0], vector[2]);
}
/* localdecomp:end func_L30_0034C9F8 */

/* localdecomp:start func_L30_0034CA78 */
extern u8 vidcomic_health_upgrade_bits[];
/* Returns the number of set bits in the byte `vidcomic_health_upgrade_bits`. */
s32 vidcomic_health_upgrade_count(void) {
    s32 bits = vidcomic_health_upgrade_bits[0];
    s32 count = 0;
    while (bits != 0) {
        count += bits % 2;
        bits >>= 1;
    }
    return count;
}
/* localdecomp:end func_L30_0034CA78 */
