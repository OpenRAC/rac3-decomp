#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006077F8 */
extern u8 mp_math_util_assert_file[];
extern u8 mp_hermite_assert_expression[];
extern void assert_failed(void *, s32, void *);

/* from rac4-decomp's func_004EEDC8, renamed */
/* Cubic Hermite interpolation at t between two values with their tangents. A t outside 0 to 1 is
   reported through the assert routine but still evaluated. */
f32 hermite_interpolate_mp(f32 t, f32 start_value, f32 start_tangent, f32 end_tangent, f32 end_value) {
    f32 t_squared, t_cubed;
    if (t >= 0.0f && t <= 1.0f) {
    } else {
        assert_failed(mp_math_util_assert_file, 0x24, mp_hermite_assert_expression);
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
