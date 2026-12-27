#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"

/* localdecomp:start func_L39_0063A9F8 */
extern void quick_select_cancel_mp(u8);

/* When the flag byte at 0x1A14 or enabled is set and field 0x251C is nonzero, clears it, sets a
 * flag at 0x24AA, calls `quick_select_cancel_mp` and sets a 20-frame timer if it is 0. */
void hero_drop_flag_mp_us(void *object, s32 enabled) {
    struct HeroDropFlagRecord *state = object;
    if ((state->unk_1A14 != 0 || enabled != 0) && state->unk_251C != 0) {
        state->unk_251C = 0;
        state->unk_24AA = 1;
        quick_select_cancel_mp(state->unk_24C9);
        if (state->unk_24A8 == 0) {
            state->unk_24A8 = 0x14;
        }
    }
}
/* localdecomp:end func_L39_0063A9F8 */
