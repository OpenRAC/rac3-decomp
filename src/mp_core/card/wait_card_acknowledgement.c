#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_wait_card_acknowledgement */
extern s32 mp_card_dialog_flags[];
extern s32 mp_card_dialog_state[];

/* mp_wait_card_acknowledgement: Resume state 4 once the active card notification has been
   acknowledged. */
void mp_wait_card_acknowledgement(void) {
    if (!(mp_card_dialog_flags[0] & 0x40)) mp_card_dialog_state[0] = 4;
}
/* localdecomp:end mp_wait_card_acknowledgement */
