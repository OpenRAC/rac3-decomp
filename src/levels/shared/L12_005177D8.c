#include "common.h"
#include "names/levels/frontbin.h"
#include "names/variants/levels/shared/l12_005177d8.h"

/* localdecomp:start func_L12_005177D8 */
extern void func_L12_005177D8(void *p);
extern void func_L12_005177D8(void *);

extern void gui_screen_set_state(void *, s32);

/* Calls `gui_screen_set_state` with p and 0. */
void func_L12_005177D8(void *moby) {
    gui_screen_set_state(moby, 0);
}
/* localdecomp:end func_L12_005177D8 */
