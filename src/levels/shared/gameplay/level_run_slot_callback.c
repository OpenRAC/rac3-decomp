#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0041C828 */
typedef struct {
    u8 pad[16];
    void (*fn)(void *);
    u8 pad2[124];
} HudWidgetSlot;
extern HudWidgetSlot hud_widget_slots_level[];
/* Runs the callback of the HUD widget slot given by the low four bits of a0, if it has one.
   Returns whether it ran. */
s32 hud_run_slot_callback(s32 slot_flags) {
    HudWidgetSlot *widget = &hud_widget_slots_level[slot_flags & 0xF];
    s32 ran = 0;
    if (widget != 0 && widget->fn != 0) {
        widget->fn(widget);
        ran = 1;
    }
    return ran;
}
/* localdecomp:end func_L01_0041C828 */
