#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L01_00516000 */
extern s32 gui_screen_get_state();

/* Returns a GUI screen's state: its first word. */
s32 gui_screen_get_state(struct GuiScreenRecord3 *screen) {
    return screen->widget;
}
/* localdecomp:end func_L01_00516000 */
