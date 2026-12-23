#include "common.h"
#include "names/levels/frontbin.h"

/* localdecomp:start func_L18_00528E70 */
extern void func_L18_00528E70(void *p);
extern void func_L18_00528E70(void *);

extern void gui_screen_set_state(void *, s32);

/* Sets the screen's state to 0. */
void func_L18_00528E70(void *screen) {
    gui_screen_set_state(screen, 0);
}
/* localdecomp:end func_L18_00528E70 */
