#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006774C8 */
void mp_map_screen_hide(s32);
void mp_scoreboard_hide();

/*
 * Hides the scoreboard and the map. Part of the per-player GUI setup run at the lobby screens (see
 * `mp_menu_start`): calls `mp_scoreboard_hide` and then `mp_map_screen_hide` with -1.
 */
void mp_overlay_screens_hide(void) {
    mp_scoreboard_hide();
    mp_map_screen_hide(-1);
}
/* localdecomp:end func_L39_006774C8 */
