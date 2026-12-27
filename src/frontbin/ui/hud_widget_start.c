#include "common.h"
#include "names/frontbin.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_widget_start();
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */

/* localdecomp:start func_00393450 */
extern void hud_widget_set_anim();
/* Applies a widget's pending settings: sets its animation, copies the pending flags, maximum,
   value pointer and callbacks into the live fields, runs the init callback and clears the
   pending mark. */
void hud_widget_start(HudWidgetStart *widget) {
    hud_widget_set_anim(widget, widget->unk_20);
    widget->unk_04 = widget->unk_24;
    widget->unk_14 = widget->unk_34;
    widget->unk_18 = widget->unk_38;
    widget->unk_0C = widget->unk_2C;
    widget->unk_08 = widget->unk_28;
    widget->unk_10 = widget->unk_30;
    if (widget->unk_10) widget->unk_10(widget);
    widget->unk_68 = 0;
}
/* localdecomp:end func_00393450 */
