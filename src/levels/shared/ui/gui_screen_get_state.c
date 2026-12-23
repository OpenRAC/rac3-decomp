#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00516000 */
extern s32 gui_screen_get_state();

/* Returns a GUI screen's state: its first word. */
s32 gui_screen_get_state(void *screen) {
    return *(s32 *)((u8 *)screen + 0x0);
}
/* localdecomp:end func_L01_00516000 */
