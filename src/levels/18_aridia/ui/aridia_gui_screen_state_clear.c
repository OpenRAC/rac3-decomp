#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_18.h"

/* localdecomp:start func_L18_00528E70 */
extern void aridia_gui_screen_state_clear(void *p);
extern void aridia_gui_screen_state_clear(void *);

extern void gui_screen_set_state(void *, s32);

/* Sets the screen's state to 0. */
void aridia_gui_screen_state_clear(void *screen) {
    gui_screen_set_state(screen, 0);
}
/* localdecomp:end func_L18_00528E70 */
