#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L01_00418260 */

extern struct HelpState help_state_us;
extern void dismiss_help(void);

/* Once only: sets the active flag, a 60-frame timer and calls dismiss_help, and defaults value0 to
 * 8 if it was 0. */
void help_hold_us(void) {
    struct HelpState *state = &help_state_us;
    if (state->hold == 0) {
        state->hold = 1;
        state->timer3_c = 60;
        dismiss_help();
        if (state->state == 0) {
            state->state = 8;
        }
    }
}
/* localdecomp:end func_L01_00418260 */
