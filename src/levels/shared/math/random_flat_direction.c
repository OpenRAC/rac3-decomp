#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00420998 */
extern f32 rand_range_mp(void);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* random_flat_direction: Writes a random vector in the xy plane: random length times the sine and cosine of two random angles; z is 0.
 * @param out three floats.
 */
void random_flat_direction(f32 *out) {
    f32 length = rand_range_mp();
    f32 angle_a = rand_angle_mp();
    f32 angle_b = rand_angle_mp();
    out[0] = fast_cos(angle_a) * fast_sin(angle_b) * length;
    out[1] = fast_sin(angle_a) * fast_sin(angle_b) * length;
    out[2] = 0.0f;
}
/* localdecomp:end func_L40_00420998 */
