#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/system/hermite_interpolate.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern f32 hermite_interpolate(f32, f32, f32, f32, f32);
/* --- end of declarations from other files --- */

extern u8 hermite_assert_file[];
extern u8 hermite_assert_expression[];
extern void assert_fail(void *, s32, void *);
/* localdecomp:start func_003AF2A0 */
/* from boot_elf's func_003AF658 */
/* Cubic Hermite interpolation at `t`: blends the start value, end value and their two tangents.
   Asserts when `t` is outside 0 to 1. */
f32 hermite_interpolate(f32 t, f32 start_value, f32 start_tangent, f32 end_tangent, f32 end_value) {
    f32 t2, t3;
    if (!(t >= 0.0f && t <= 1.0f)) {
        assert_fail(hermite_assert_file, 0x24, hermite_assert_expression);
    }
    t2 = t * t;
    t3 = t2 * t;
    start_value *= 1.0f + (2.0f * t3 - 3.0f * t2);
    start_tangent *= t3 - 2.0f * t2 + t;
    end_tangent *= t3 - t2;
    end_value *= -(2.0f * t3) + 3.0f * t2;
    return start_value + start_tangent + end_tangent + end_value;
}
/* localdecomp:end func_003AF2A0 */

LINKER_REMNANT("asm/remnants", func_003AF388);

extern void hud_gui_update_message_box(void *, s32);
/* localdecomp:start func_003AF3A8 */
extern s32 gui_memory_map;
/* Updates message box 0 of the GUI, if the GUI exists. */
void gui_update_message_boxes(void) {
    s32 i;
    if (gui_memory_map != 0) {
        for (i = 0; i < 1; i++) {
            hud_gui_update_message_box((void *)(gui_memory_map + 0x1FCA8), i);
        }
    }
}
/* localdecomp:end func_003AF3A8 */
