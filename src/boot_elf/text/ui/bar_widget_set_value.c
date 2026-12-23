#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/bar_widget_set_value.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
/* --- end of declarations from other files --- */

typedef struct { u8 p0[4]; f32 *size; u8 p8[0x28]; u32 full_width; u32 max_value; } BarWidget;
/* localdecomp:start func_003ABFA0 */
/* from frontbin's `sprite_widget_destroy` */

/* Sets a bar widget's value to `value`, capped at the maximum, by setting the filled width in
   proportion to the full width. */
void front_bar_widget_set_value(BarWidget *widget, u32 value) {
    u32 max_value = widget->max_value; u32 clamped;
    if (max_value < value) clamped = max_value; else clamped = value;
    if ((f32)max_value == 0.0f) { *widget->size = 0.0f; } else { *widget->size = (f32)clamped / (f32)widget->max_value * (f32)widget->full_width; }
}
/* localdecomp:end func_003ABFA0 */

/* localdecomp:start func_003AC0C8 */
/* Stores `value` at +0x2C of a bar widget (the bars here are given 1). */
void func_003AC0C8(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 0x2C) = value;
}
/* localdecomp:end func_003AC0C8 */

/* localdecomp:start func_003AC0D0 */
/* Sets the height of a widget (second float of its size block). */
void widget_set_height(void *widget, s32 height) {
    *(f32 *)(*(u8 **)((u8 *)widget + 4) + 4) = (f32)height;
}
/* localdecomp:end func_003AC0D0 */

/* localdecomp:start func_003AC0E8 */
/* Sets the bar widget's background color. */
void bar_widget_set_back_color(void *widget, s32 color) {
    *(s32 *)((u8 *)widget + 0x38) = color;
}
/* localdecomp:end func_003AC0E8 */
