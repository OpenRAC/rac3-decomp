#include "common.h"
#include "names/variants/levels/shared/l04_00520908.h"

/* localdecomp:start func_L04_00520908 */
extern void func_L04_00520908(void *p);
extern void func_L04_00520908(void *);

extern void gui_screen_set_state(void *, s32);

/* Sets the GUI screen's state word to 0. */
void func_L04_00520908(void *screen) {
    gui_screen_set_state(screen, 0);
}
/* localdecomp:end func_L04_00520908 */
