#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_screen_pause.h"

/* localdecomp:start func_L01_00516010 */
extern s32 gui_screen_get_state_00516010(s32);
extern void gui_screen_set_state(s32, s32);
/* If the screen is running (state 1), sets state 2, probably paused. Returns 1 when it did. */
s32 gui_screen_pause(s32 screen) {
    if (gui_screen_get_state_00516010(screen) != 1) return 0;
    gui_screen_set_state(screen, 2);
    return 1;
}
/* localdecomp:end func_L01_00516010 */

/* localdecomp:start func_L01_00516050 */
extern s32 gui_screen_get_state_00516050(s32);
extern void gui_screen_set_state(s32, s32);
/* If the screen is in state 2 (probably paused), sets it running again (state 1). Returns 1 when
   it did. */
s32 gui_screen_resume(s32 screen) {
    if (gui_screen_get_state_00516050(screen) != 2) return 0;
    gui_screen_set_state(screen, 1);
    return 1;
}
/* localdecomp:end func_L01_00516050 */

/* localdecomp:start func_L01_00516090 */
extern void gui_screen_set_state_00516090(s32, s32);
extern void gui_screen_set_stopped(void *p);
extern void gui_screen_set_stopped(void *);


/* Stops a screen by setting its state to 0. */
void gui_screen_set_stopped(void *screen) {
    ((void (*)(void *, s32))gui_screen_set_state_00516090)(screen, 0);
}
/* localdecomp:end func_L01_00516090 */
