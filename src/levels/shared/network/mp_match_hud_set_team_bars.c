#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D8D18 */
extern u8 mp_match_hud_open_flag;
extern s32 D_L39_00243628;
extern s32 *mp_local_player_count[];
extern f32 mp_hud_bar_fraction_team0[];
extern f32 mp_hud_bar_fraction_team1[];
extern f32 mp_hud_bar_flash_team0[];
extern f32 mp_hud_bar_flash_team1[];
extern void gui_context_select(s32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* While the match HUD is open, stores the two teams' bar fractions and flash amounts for its
   update and shows the screen. */
void mp_match_hud_set_team_bars(s32 value, f32 *fractions, f32 *flashes) {
    if (mp_match_hud_open_flag) {
        gui_context_select(*mp_local_player_count[0] < 2 ? 0 : 4);
        D_L39_00243628 = value;
        mp_hud_bar_fraction_team0[0] = fractions[0];
        mp_hud_bar_fraction_team1[0] = fractions[1];
        mp_hud_bar_flash_team0[0] = flashes[0];
        mp_hud_bar_flash_team1[0] = flashes[1];
        gui_element_set_flags(0x70000, 1, 1);
    }
}
/* localdecomp:end func_L39_005D8D18 */
