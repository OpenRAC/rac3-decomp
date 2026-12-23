#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00443AC0 */
extern float func_L01_00443AC0(float scale);
extern int func_0013D3E0(void);

/* from rac2-decomp's func_L02_0031E918, renamed */
float func_L01_00443AC0(float scale)
{
  float roll = ((float) (0xFFF & (func_0013D3E0() >> 16))) * (1.0f / 4096.0f);
  float squared;
  squared = roll * roll;
  squared = 1.0f - squared;
  return squared * scale;
}
/* localdecomp:end func_L01_00443AC0 */

/* localdecomp:start func_L01_00443B18 */
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Writes a random horizontal vector (z = 0): uniform angle, length from func_L01_00443AC0 up to
   `max_length`. */
void func_L01_00443B18(f32 *out, f32 max_length) {
    f32 angle = func_00382538();
    f32 length = func_L01_00443AC0(max_length);
    qzero(out);
    out[0] = func_0038D098(angle) * length;
    out[1] = func_0038D0B0(angle) * length;
}
/* localdecomp:end func_L01_00443B18 */

/* localdecomp:start func_L01_00443B88 */
extern f32 func_003824E0(void);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Writes a vector of random direction and random length. The length range is whatever the caller
   left in the float argument registers, which go straight to rand_range. */
void func_L01_00443B88(f32 *out) {
    f32 length;
    f32 yaw;
    f32 pitch;

    length = func_003824E0();
    yaw = func_00382538();
    pitch = func_00382538();
    out[0] = func_0038D098(yaw) * func_0038D0B0(pitch) * length;
    out[1] = func_0038D0B0(yaw) * func_0038D0B0(pitch) * length;
    out[2] = func_0038D098(pitch) * length;
}
/* localdecomp:end func_L01_00443B88 */
