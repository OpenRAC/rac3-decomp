#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern struct HudWidgetSlots hud_widget_slots[];
/* --- end of declarations from other files --- */

/* localdecomp:start func_00393990 */
/* the copy of `set_animation_parameter_copy` */
void set_animation_parameter_copy(s32 id, s32 v) {
    s32 i;
    for (i = 0; i < 13; i++) {
        if (hud_widget_slots[i].id == id) break;
    }
    if (i < 13) {
        hud_widget_slots[i].flags = v;
        if (!hud_widget_slots[i].pending) hud_widget_slots[i].unk_04 = v;
    }
}
/* localdecomp:end func_00393990 */
