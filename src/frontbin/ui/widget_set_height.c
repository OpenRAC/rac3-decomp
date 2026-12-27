#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 height;
} WidgetSetHeightUnk00;


/* localdecomp:start func_003ABD10 */
/* Stores `value` of a bar widget (the bars here are given 1). */
void func_003ABD10(struct Widget2 *widget, s32 value) {
    widget->unk_2C = value;
}
/* localdecomp:end func_003ABD10 */

/* localdecomp:start func_003ABD18 */
/* Sets the height of a widget (second float of its size block). */
void widget_set_height(struct Widget2 *widget, s32 height) {
    ((WidgetSetHeightUnk00 *)(*(u8 **)&widget->unk_00[4]))->height = (f32)height;
}
/* localdecomp:end func_003ABD18 */

/* localdecomp:start func_003ABD30 */
/* Sets the bar widget's background color. */
void bar_widget_set_back_color(struct Widget2 *widget, s32 color) {
    widget->color = color;
}
/* localdecomp:end func_003ABD30 */
