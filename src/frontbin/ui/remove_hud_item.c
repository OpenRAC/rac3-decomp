#include "common.h"
#include "names/frontbin.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */

extern struct FrontHudWidgetSlots front_hud_widget_slots[];
extern s32 front_hud_widget_set();
/* localdecomp:start func_003934B8 */
/* Finds the HUD widget with this handle and replaces its contents with nothing (animation
   0xFFFF, no callbacks). Returns 1 if the handle was found, else 0. */
s32 remove_hud_item(s32 handle) {
    s32 i;
    struct FrontHudWidgetSlots *widgets = front_hud_widget_slots;
    for (i = 0; i < 13; i++) {
        if (widgets[i].id == handle) break;
    }
    if (i < 13) {
        front_hud_widget_set(i, 0xFFFF, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003934B8 */
