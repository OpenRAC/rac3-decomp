#include "common.h"
#include "names/boot_elf.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void hud_widget_start();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393830 */
extern void hud_widget_set_anim();
/* Starts a widget with its pending settings: sets its animation, copies the pending values and
   callbacks into the live ones and runs the init callback. */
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
/* localdecomp:end func_00393830 */
