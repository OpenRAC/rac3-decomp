#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E1EA0 */
extern s32 gui_context_index(void);
extern void gui_slot_release_mp(s32);
extern u8 mp_radar_open[8];
/* Stop callback of the multiplayer radar: clears the current context's open flag and releases
   GUI slot 21. */
void mp_radar_stop(void) {
    mp_radar_open[gui_context_index()] = 0;
    gui_slot_release_mp(21);
}
/* localdecomp:end func_L39_005E1EA0 */

/* localdecomp:start func_L39_005E1ED0 */
extern s32 mp_radar_screen_get(s32);
extern void mp_radar_update();

typedef struct { u8 b[16]; } HudWeaponScreens;
extern void mp_radar_start(s32);
extern void mp_radar_stop(void);
extern void mp_radar_update(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 mp_radar_screen_ready_0;
extern s32 mp_radar_screen_ready_1;
extern s32 mp_radar_screen_ready_2;
extern s32 mp_radar_screen_ready_3;
extern s32 mp_radar_screen_record_0[2];
extern s32 mp_radar_screen_record_1[2];
extern s32 mp_radar_screen_record_2[2];
extern s32 mp_radar_screen_record_3[2];
extern HudWeaponScreens mp_radar_screen_table[];
/* Returns the radar screen record of a player, constructing all four on first use. */
s32 mp_radar_screen_get(s32 player) {
    HudWeaponScreens screens;
    if (mp_radar_screen_ready_0 == 0) {
        gui_screen_init(mp_radar_screen_record_0, (s32)mp_radar_start, (s32)mp_radar_stop, (s32)mp_radar_update, 0, 0);
        mp_radar_screen_ready_0 = 1;
    }
    if (mp_radar_screen_ready_1 == 0) {
        gui_screen_init(mp_radar_screen_record_1, (s32)mp_radar_start, (s32)mp_radar_stop, (s32)mp_radar_update, 0, 0);
        mp_radar_screen_ready_1 = 1;
    }
    if (mp_radar_screen_ready_2 == 0) {
        gui_screen_init(mp_radar_screen_record_2, (s32)mp_radar_start, (s32)mp_radar_stop, (s32)mp_radar_update, 0, 0);
        mp_radar_screen_ready_2 = 1;
    }
    if (mp_radar_screen_ready_3 == 0) {
        gui_screen_init(mp_radar_screen_record_3, (s32)mp_radar_start, (s32)mp_radar_stop, (s32)mp_radar_update, 0, 0);
        mp_radar_screen_ready_3 = 1;
    }
    screens = mp_radar_screen_table[0];
    return *(s32 *)(screens.b + (player << 2));
}
/* localdecomp:end func_L39_005E1ED0 */

/* localdecomp:start func_L39_005E2010 */
__asm__(".extern D_L39_00241120, 16");
extern s32 *mp_local_player_count;
extern s32 hud_gauges_screen(s32);
extern s32 gui_screen_get_state_mp(s32);
extern void gui_screen_pause(s32);
extern void gui_context_select(s32);
extern void gui_element_set_flags(s32, s32, s32);

/* Selects the GUI context for the player count, and if the match timer screen is in state 1,
   hides it and calls `gui_screen_pause` on it. */
void mp_match_timer_dismiss(void) {
    gui_context_select((*mp_local_player_count < 2) ? 0 : 4);
    if (gui_screen_get_state_mp(hud_gauges_screen(0)) == 1) {
        gui_element_set_flags(0x40000, 1, 0);
        gui_screen_pause(hud_gauges_screen(0));
    }
}
/* localdecomp:end func_L39_005E2010 */
