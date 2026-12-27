#include "common.h"
#include "names/frontbin.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern struct FrontHudWidgetSlots front_hud_widget_slots[];

/* localdecomp:start func_003935B0 */
/* Sets the flags of the HUD widget with this handle. The pending flags are always updated, the
   live ones only when no new settings are waiting to be applied. */
void set_animation_parameter_copy(s32 handle, s32 flags) {
    s32 i;
    for (i = 0; i < 13; i++) {
        if (front_hud_widget_slots[i].id == handle) break;
    }
    if (i < 13) {
        front_hud_widget_slots[i].flags2 = flags;
        if (!front_hud_widget_slots[i].pending) front_hud_widget_slots[i].flags = flags;
    }
}
/* localdecomp:end func_003935B0 */
