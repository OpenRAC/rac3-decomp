#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L40_0053C788 */
typedef struct {
    u8 reserved0[0x30];
    u8 active;
    u8 reserved31[0xB];
    s32 setting3C;
    s32 setting40;
} State_L40_0053C788;

typedef struct {
    u8 reserved0[0x90];
    State_L40_0053C788 *state;
} Owner_L40_0053C788;

extern s32 net_client_index_us[];

/* Marks the owner's state as active and stores a global setting and the given value in it,
 * returning 1; returns 0 when it has no state. */
s32 moby_guber_take_ownership(Owner_L40_0053C788 *owner, s32 value) {
    State_L40_0053C788 *state = owner->state;
    if (state != 0) {
        state->active = 1;
        state->setting3C = net_client_index_us[0];
        state->setting40 = value;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_0053C788 */
