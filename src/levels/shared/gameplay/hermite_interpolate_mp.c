#include "common.h"

/* localdecomp:start func_L39_006077F8 */
extern u8 D_L39_00245720[];
extern u8 D_L39_00245738[];
extern void func_00118E98(void *, s32, void *);

/* from rac4-decomp's func_004EEDC8, renamed */
/* Cubic Hermite interpolation at t between two values with their tangents. A t outside 0 to 1 is
   reported through the assert routine but still evaluated. */
f32 func_L39_006077F8(f32 t, f32 start_value, f32 start_tangent, f32 end_tangent, f32 end_value) {
    f32 t_squared, t_cubed;
    if (!(t >= 0.0f && t <= 1.0f)) {
        func_00118E98(D_L39_00245720, 0x24, D_L39_00245738);
    }
    t_squared = t * t;
    t_cubed = t_squared * t;
    start_value *= 1.0f + (2.0f * t_cubed - 3.0f * t_squared);
    start_tangent *= t_cubed - 2.0f * t_squared + t;
    end_tangent *= t_cubed - t_squared;
    end_value *= -(2.0f * t_cubed) + 3.0f * t_squared;
    return start_value + start_tangent + end_tangent + end_value;
}
/* localdecomp:end func_L39_006077F8 */
