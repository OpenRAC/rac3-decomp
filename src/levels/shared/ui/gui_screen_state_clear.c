#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_screen_state_clear.h"

/* localdecomp:start func_L12_005177D8 */
extern void gui_screen_state_clear(void *p);
extern void gui_screen_state_clear(void *);

extern void gui_screen_set_state(void *, s32);

/* Calls `gui_screen_set_state` with p and 0. */
void gui_screen_state_clear(void *moby) {
    gui_screen_set_state(moby, 0);
}
/* localdecomp:end func_L12_005177D8 */
