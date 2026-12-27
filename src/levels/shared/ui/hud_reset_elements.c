#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_0041C9E8 */

extern struct HudWidgetSlotsLevel hud_widget_slots_level[];
extern void front_hud_widget_set(s32, s32, s32, s32, s32, s32, s32);
extern void hud_widget_start(struct HudWidgetSlotsLevel *);

/* Resets all 13 HUD widget slots and applies the empty settings at once. */
void hud_reset_elements(void)
{
    s32 i;

    for (i = 0; i < 13; i++) {
        front_hud_widget_set(i, 0xFFFF, 0, 0, 0, 0, 1);
        hud_widget_slots_level[i].unk_7C = 0;
        hud_widget_slots_level[i].unk_6C = -6;
        hud_widget_start(&hud_widget_slots_level[i]);
    }
}
/* localdecomp:end func_L01_0041C9E8 */
