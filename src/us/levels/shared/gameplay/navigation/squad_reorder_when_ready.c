#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00558C38 */
typedef struct {
    u8 reserved0[0x14C];
    u8 active;
    u8 reserved14D;
    u16 counter;
} SquadOffsetVars;

typedef struct {
    u8 reserved0[0x68];
    SquadOffsetVars *state;
} TimedFlagSquadVars;

/* Counts up state->counter while the state is active, and at 301 clears both the active flag and
 * the counter. */
void squad_tick_timed_flag_us(TimedFlagSquadVars *owner) {
    SquadOffsetVars *state = owner->state;
    if (state->active == 1) {
        s32 next = state->counter + 1;
        state->counter = next;
        if ((s16)next >= 301) {
            state->active = 0;
            state->counter = 0;
        }
    }
}
/* localdecomp:end func_L39_00558C38 */
