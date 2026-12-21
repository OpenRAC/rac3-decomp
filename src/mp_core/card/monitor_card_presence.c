#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_monitor_card_presence */
extern s32 mp_card_dialog_state_002885E0;
__asm__(".extern mp_card_dialog_state_002885E0, 16");
extern s32 mp_first_card_type[];
/* mp_monitor_card_presence: Return to state 4 when the first port no longer reports a type 2
   card. */
void mp_monitor_card_presence(void) {
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_002885E0 = 4;
    }
}
/* localdecomp:end mp_monitor_card_presence */
