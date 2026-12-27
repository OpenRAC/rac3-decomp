#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L22_0041FCC8 */
extern struct HelpState help_state;

/*
 * Stores a and b + 1 of `help_state` (probably a vertical offset for the help message box and how
 * long it applies).
 */
void help_box_set_y_offset(s32 a, s32 b) {
    help_state.unk_44 = b + 1;
    help_state.unk_40 = a;
}
/* localdecomp:end func_L22_0041FCC8 */
