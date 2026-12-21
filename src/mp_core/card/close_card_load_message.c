#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_close_card_load_message */
extern void (*mp_card_completion_callback)(void);
extern s32 mp_card_dialog_flags[];
extern s32 mp_card_dialog_state[];
/* mp_close_card_load_message: Run and clear the load completion callback and leave the dialog
   once the message bit clears. */
void mp_close_card_load_message(void) {
    if (mp_card_completion_callback != 0) {
        mp_card_completion_callback();
        mp_card_completion_callback = 0;
    }
    if (!(mp_card_dialog_flags[0] & 0x40)) mp_card_dialog_state[0] = 4;
}
/* localdecomp:end mp_close_card_load_message */
