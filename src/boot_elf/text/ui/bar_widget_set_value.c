#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 height;
} BarWidgetSetValueUnk00;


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
/* Stores `value` of a bar widget (the bars here are given 1). */
void func_003AC0C8(struct Widget *widget, s32 value) {
    widget->unk_2C = value;
}
/* localdecomp:end func_003AC0C8 */

/* localdecomp:start func_003AC0D0 */
/* Sets the height of a widget (second float of its size block). */
void widget_set_height(struct Widget *widget, s32 height) {
    ((BarWidgetSetValueUnk00 *)(*(u8 **)&widget->unk_00[4]))->height = (f32)height;
}
/* localdecomp:end func_003AC0D0 */

/* localdecomp:start func_003AC0E8 */
/* Sets the bar widget's background color. */
void bar_widget_set_back_color(struct Widget *widget, s32 color) {
    widget->color = color;
}
/* localdecomp:end func_003AC0E8 */
