#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/system/hermite_interpolate.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AF658 */
extern u8 gui_math_util_source_path[];
extern u8 gui_hermite_range_assert_text[];
extern void assert_fail(void *, s32, void *);
/* Cubic Hermite interpolation at t between p0 and p1 with tangents m0 and m1. A t outside 0..1
   is reported through `assert_fail` (probably an assert) but still evaluated. */
f32 hermite_interpolate(f32 t, f32 p0, f32 m0, f32 m1, f32 p1) {
    f32 t_squared, t_cubed;
    if (!(t >= 0.0f && t <= 1.0f)) {
        assert_fail(gui_math_util_source_path, 0x24, gui_hermite_range_assert_text);
    }
    t_squared = t * t;
    t_cubed = t_squared * t;
    p0 *= 1.0f + (2.0f * t_cubed - 3.0f * t_squared);
    m0 *= t_cubed - 2.0f * t_squared + t;
    m1 *= t_cubed - t_squared;
    p1 *= -(2.0f * t_cubed) + 3.0f * t_squared;
    return p0 + m0 + m1 + p1;
}
/* localdecomp:end func_003AF658 */
