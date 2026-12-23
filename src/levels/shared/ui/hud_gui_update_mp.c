#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00607330 */
extern s32 current_level_mp[];
extern s32 *mp_local_player_count[];
extern void quick_select_panel_update_mp(void *, s32);
extern void hud_gui_update_message_box_mp(void *, s32);

/* Except on level 39, updates each local player's quick select menu and message box. */
void hud_gui_update_mp(u8 *hud) {
    s32 player;

    if (current_level_mp[0] != 39) {
        for (player = 0; player < *mp_local_player_count[0]; player++) {
            quick_select_panel_update_mp(hud + 6304 + player * 2896, player);
            hud_gui_update_message_box_mp(hud, player);
        }
    }
}
/* localdecomp:end func_L39_00607330 */
