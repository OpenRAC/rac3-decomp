#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/marcadia_gui_screen_state_clear.h"

/* localdecomp:start func_L04_00520908 */
extern void marcadia_gui_screen_state_clear(void *p);
extern void marcadia_gui_screen_state_clear(void *);

extern void gui_screen_set_state(void *, s32);

/* Sets the GUI screen's state word to 0. */
void marcadia_gui_screen_state_clear(void *screen) {
    gui_screen_set_state(screen, 0);
}
/* localdecomp:end func_L04_00520908 */
