#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E20A8 */
extern s32 *mp_local_player_count;
extern s32 mp_match_timer_frames;
extern u8 mp_match_timer_expired;
extern s32 hud_gauges_screen(s32);
extern s32 gui_screen_get_state_mp(s32);
extern void gui_context_select(s32);
extern void gui_element_set_flags(s32, s32, s32);
extern void hud_bolts_resume(void);

/* Keeps the match timer on screen for the given number of frames. If its screen is in state 2
   instead, calls `hud_bolts_resume`. */
void mp_match_timer_keep_alive(s32 arg0, s32 frames) {
    if (gui_screen_get_state_mp(hud_gauges_screen(0)) == 1) {
        gui_context_select((*mp_local_player_count < 2) ? 0 : 4);
        mp_match_timer_frames = frames;
        mp_match_timer_expired = 0;
        gui_element_set_flags(0x40000, 1, 1);
    } else if (gui_screen_get_state_mp(hud_gauges_screen(0)) == 2) {
        hud_bolts_resume();
    }
}
/* localdecomp:end func_L39_005E20A8 */
