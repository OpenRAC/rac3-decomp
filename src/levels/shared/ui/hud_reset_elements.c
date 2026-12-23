#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"

/* localdecomp:start func_L01_0041C9E8 */
typedef struct {
    u8 pad0[108];
    s32 x6C;
    u8 pad70[12];
    s32 x7C;
    u8 pad80[16];
} HudWidgetSlot;

extern HudWidgetSlot hud_widget_slots_level[];
extern void front_hud_widget_set(s32, s32, s32, s32, s32, s32, s32);
extern void hud_widget_start(HudWidgetSlot *);

/* Resets all 13 HUD widget slots and applies the empty settings at once. */
void func_L01_0041C9E8(void)
{
    s32 i;

    for (i = 0; i < 13; i++) {
        front_hud_widget_set(i, 0xFFFF, 0, 0, 0, 0, 1);
        hud_widget_slots_level[i].x7C = 0;
        hud_widget_slots_level[i].x6C = -6;
        hud_widget_start(&hud_widget_slots_level[i]);
    }
}
/* localdecomp:end func_L01_0041C9E8 */
