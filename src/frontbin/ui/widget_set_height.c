#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/widget_set_height.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
/* --- end of declarations from other files --- */


/* localdecomp:start func_003ABD10 */
/* Stores `value` at +0x2C of a bar widget (the bars here are given 1). */
void func_003ABD10(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 0x2C) = value;
}
/* localdecomp:end func_003ABD10 */

/* localdecomp:start func_003ABD18 */
/* Sets the height of a widget (second float of its size block). */
void widget_set_height(void *widget, s32 height) {
    *(f32 *)(*(u8 **)((u8 *)widget + 4) + 4) = (f32)height;
}
/* localdecomp:end func_003ABD18 */

/* localdecomp:start func_003ABD30 */
/* Sets the bar widget's background color. */
void bar_widget_set_back_color(void *widget, s32 color) {
    *(s32 *)((u8 *)widget + 0x38) = color;
}
/* localdecomp:end func_003ABD30 */
