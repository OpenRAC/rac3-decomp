#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_set_screen_size_only.h"

/* localdecomp:start func_L06_004FCCF8 */
extern void gui_set_screen_size();

/* Calls `gui_set_screen_size` and does nothing else. */
void gui_set_screen_size_only(void) {
    gui_set_screen_size();
}
/* localdecomp:end func_L06_004FCCF8 */
