#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_monitor_card_presence */
extern s32 mp_card_dialog_state_002885E0;
__asm__(".extern mp_card_dialog_state_002885E0, 16");
extern s32 mp_first_card_type[];
/* Return to state 4 when the first port no longer reports a type 2 card. */
void mp_monitor_card_presence(void) {
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_002885E0 = 4;
    }
}
/* localdecomp:end mp_monitor_card_presence */
