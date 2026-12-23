#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0047DAF8 */
extern s32 pause_menu_exit_action[];

/* Sets the pause menu's exit action to 11. */
void pause_menu_set_exit_action_11(void) {
    pause_menu_exit_action[0] = 11;
}
/* localdecomp:end func_L01_0047DAF8 */
