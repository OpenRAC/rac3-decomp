#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E04A0 */
extern s32 mp_radar_timer[2];
extern u8 mp_radar_expired[4];
extern s32 mp_radar_screen_get(void);
extern s32 gui_screen_get_state_mp(s32 a0);
extern void gui_element_set_flags(s32 a0, s32 a1, s32 a2);

/* Keeps the player's radar up for the given number of frames, while the radar screen is in state
   1. */
void mp_radar_keep_alive(s32 player, s32 frames) {
    if (gui_screen_get_state_mp(mp_radar_screen_get()) == 1) {
        mp_radar_timer[player] = frames;
        mp_radar_expired[player] = 0;
        gui_element_set_flags(0x30000, 1, 1);
    }
}
/* localdecomp:end func_L39_005E04A0 */
