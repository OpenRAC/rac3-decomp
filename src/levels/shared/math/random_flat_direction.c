#include "common.h"

/* localdecomp:start func_L40_00420998 */
extern f32 func_L39_005B4410(void);
extern f32 func_L39_005B44C8(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* random_flat_direction: Writes a random vector in the xy plane: random length times the sine and cosine of two random angles; z is 0.
 * @param out three floats.
 */
void func_L40_00420998(f32 *out) {
    f32 length = func_L39_005B4410();
    f32 angle_a = func_L39_005B44C8();
    f32 angle_b = func_L39_005B44C8();
    out[0] = func_0038D098(angle_a) * func_0038D0B0(angle_b) * length;
    out[1] = func_0038D0B0(angle_a) * func_0038D0B0(angle_b) * length;
    out[2] = 0.0f;
}
/* localdecomp:end func_L40_00420998 */
