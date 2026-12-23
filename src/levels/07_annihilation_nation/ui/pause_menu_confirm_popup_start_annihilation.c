#include "common.h"
#include "names/levels/level_07.h"

/* localdecomp:start func_L07_0047EEC0 */
extern s8 pause_menu_popup_open_annihilation;

/* Sets the flag byte at `pause_menu_popup_open_annihilation` to 1. */
void pause_menu_confirm_popup_start_annihilation(void) {
    pause_menu_popup_open_annihilation = 1;
}
/* localdecomp:end func_L07_0047EEC0 */
