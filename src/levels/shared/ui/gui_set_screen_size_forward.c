#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_set_screen_size_forward.h"

/* localdecomp:start func_L03_00507030 */
extern void gui_set_screen_size();

/* Forwards to `gui_set_screen_size`, which stores the two floats left in the argument registers
   (probably the screen size) and rescales the GUI. */
void gui_set_screen_size_forward(void) {
    gui_set_screen_size();
}
/* localdecomp:end func_L03_00507030 */
