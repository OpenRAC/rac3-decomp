#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


typedef struct { u8 p0[4]; f32 *size; u8 p8[0x28]; u32 full_width; u32 max_value; } BarWidget;
/* localdecomp:start func_003ABBE8 */
/* US draft of `front_bar_widget_set_value` (rac3-uya-decomp func_003A6640, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* Sets a bar widget's value to `value`, capped at the maximum, by setting the filled width in
   proportion to the full width. */
void front_bar_widget_set_value(BarWidget *widget, u32 value) {
    u32 max_value = widget->max_value; u32 clamped;
    if (max_value < value) clamped = max_value; else clamped = value;
    if ((f32)max_value == 0.0f) { *widget->size = 0.0f; } else { *widget->size = (f32)clamped / (f32)widget->max_value * (f32)widget->full_width; }
}
/* localdecomp:end func_003ABBE8 */
