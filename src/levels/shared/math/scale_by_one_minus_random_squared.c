#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_00443AC0 */
extern float scale_by_one_minus_random_squared(float scale);
extern int random_next(void);

/* from rac2-decomp's func_L02_0031E918, renamed */
float scale_by_one_minus_random_squared(float scale)
{
  float roll = ((float) (0xFFF & (random_next() >> 16))) * (1.0f / 4096.0f);
  float squared;
  squared = roll * roll;
  squared = 1.0f - squared;
  return squared * scale;
}
/* localdecomp:end func_L01_00443AC0 */

/* localdecomp:start func_L01_00443B18 */
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Writes a random horizontal vector (z = 0): uniform angle, length from `scale_by_one_minus_random_squared` up to
   `max_length`. */
void random_vector_xy(f32 *out, f32 max_length) {
    f32 angle = rand_angle();
    f32 length = scale_by_one_minus_random_squared(max_length);
    qzero(out);
    out[0] = fast_cos(angle) * length;
    out[1] = fast_sin(angle) * length;
}
/* localdecomp:end func_L01_00443B18 */

/* localdecomp:start func_L01_00443B88 */
extern f32 rand_range(void);

/* Writes a vector of random direction and random length. The length range is whatever the caller
   left in the float argument registers, which go straight to rand_range. */
void vec_random_direction_length(f32 *out) {
    f32 length;
    f32 yaw;
    f32 pitch;

    length = rand_range();
    yaw = rand_angle();
    pitch = rand_angle();
    out[0] = fast_cos(yaw) * fast_sin(pitch) * length;
    out[1] = fast_sin(yaw) * fast_sin(pitch) * length;
    out[2] = fast_cos(pitch) * length;
}
/* localdecomp:end func_L01_00443B88 */
