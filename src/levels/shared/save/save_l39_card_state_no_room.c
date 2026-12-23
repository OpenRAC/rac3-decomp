#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A5AA0 */
extern int mp_card_dialog_state[] __attribute__((section(".sdata")));
extern int mp_first_card_type[];

/* Save screen state 21, not enough room: returns to state 4 when the card is no longer ready. */
void save_l39_card_state_no_room(void) {
    if (mp_first_card_type[0] != 2)
        mp_card_dialog_state[0] = 4;
}
/* localdecomp:end func_L39_005A5AA0 */
