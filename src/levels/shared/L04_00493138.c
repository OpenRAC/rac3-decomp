#include "common.h"
#include "names/variants/levels/shared/l04_00493138.h"

/* localdecomp:start func_L04_00493138 */
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);

/* Passes the result of `pause_menu_exit_screen` to `gui_screen_set_next`. */
void func_L04_00493138(void) {
    gui_screen_set_next(pause_menu_exit_screen());
}
/* localdecomp:end func_L04_00493138 */
