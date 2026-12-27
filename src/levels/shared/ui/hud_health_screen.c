#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_0047B638 */
extern s32 hud_health_screen(s32);
extern void hud_health_update();

extern void hud_health_create(s32);
extern void hud_health_close(void);
extern void hud_health_update(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 hud_health_screen_ready_0;
extern s32 hud_health_screen_ready_1;
extern s32 hud_health_screen_ready_2;
extern s32 hud_health_screen_ready_3;
extern s32 hud_health_screen_record_0[2];
extern s32 hud_health_screen_record_1[2];
extern s32 hud_health_screen_record_2[2];
extern s32 hud_health_screen_record_3[2];
extern struct HudHealthScreenTable hud_health_screen_table_l01[];
/* Returns the health HUD screen record for index idx, constructing the four records with their
   start, stop and update callbacks on first use. */
s32 hud_health_screen(s32 index) {
    struct HudHealthScreenTable screens;
    if (hud_health_screen_ready_0 == 0) {
        gui_screen_init(hud_health_screen_record_0, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_ready_0 = 1;
    }
    if (hud_health_screen_ready_1 == 0) {
        gui_screen_init(hud_health_screen_record_1, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_ready_1 = 1;
    }
    if (hud_health_screen_ready_2 == 0) {
        gui_screen_init(hud_health_screen_record_2, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_ready_2 = 1;
    }
    if (hud_health_screen_ready_3 == 0) {
        gui_screen_init(hud_health_screen_record_3, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_ready_3 = 1;
    }
    screens = hud_health_screen_table_l01[0];
    return *(s32 *)(screens.unk_00 + (index << 2));
}
/* localdecomp:end func_L01_0047B638 */
