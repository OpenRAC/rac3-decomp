#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L01_00418260 */
typedef struct {
    s32 value0;
    u8 reserved4[0x34];
    s16 active38;
    u8 reserved3A[2];
    s32 timer3C;
} HelpHoldState;

extern HelpHoldState help_state_us;
extern void dismiss_help(void);

/* Once only: sets the active flag, a 60-frame timer and calls dismiss_help, and defaults value0 to
 * 8 if it was 0. */
void help_hold_us(void) {
    HelpHoldState *state = &help_state_us;
    if (state->active38 == 0) {
        state->active38 = 1;
        state->timer3C = 60;
        dismiss_help();
        if (state->value0 == 0) {
            state->value0 = 8;
        }
    }
}
/* localdecomp:end func_L01_00418260 */
