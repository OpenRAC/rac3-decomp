#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E45D8 */
extern s32 mp_player_menu_open_get(s32);
extern s32 options_screen_get(s32);
extern s32 gui_screen_get_state_mp(s32);
extern void mp_player_menu_open_set(s32, s32);
extern void gui_context_select(s32);
extern void gui_screen_open(s32);
/* Opens the menu for a player unless one is already open or the screen is busy. Returns 1 when
   it opened it. */
s32 mp_menu_open(s32 player) {
    if (mp_player_menu_open_get(player) != 0) {
        return 0;
    }
    if (gui_screen_get_state_mp(options_screen_get(player)) != 0) {
        return 0;
    }
    mp_player_menu_open_set(player, 1);
    gui_context_select(player);
    gui_screen_open(options_screen_get(player));
    return 1;
}
/* localdecomp:end func_L39_005E45D8 */
