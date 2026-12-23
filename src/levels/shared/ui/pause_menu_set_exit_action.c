#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"


/* localdecomp:start func_L01_0047DAD0 */
extern s32 pause_menu_exit_action[];
/* Sets what the pause menu does once it has closed (the action word at +0x74 of its state). */
void pause_menu_set_exit_action(s32 action) {
    pause_menu_exit_action[0] = action;
}
/* localdecomp:end func_L01_0047DAD0 */
