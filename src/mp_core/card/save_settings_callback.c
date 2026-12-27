#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_save_settings_callback */
extern s32 * mp_request_settings_save();
/* Start writing multiplayer settings when the slot save invokes its callback. */
void mp_save_settings_callback(void) {
    mp_request_settings_save();
}
/* localdecomp:end mp_save_settings_callback */

/* localdecomp:start mp_leave_card_mode */
__asm__(".extern mp_card_action_step, 4");
extern s32 mp_card_action_step;
extern void (*mp_card_exit_callback)();
extern s32 mp_pop_mode(s32, s32);
extern void mp_clear_card_action(void);
/*
 * Invoke the pending exit callback once, pop the mode and allow a step for the change before
 * clearing the action.
 */
void mp_leave_card_mode(void) {
    s32 step = mp_card_action_step;
    switch (step) {
    case 0:
        if (mp_card_exit_callback != 0) {
            mp_card_exit_callback();
            mp_card_exit_callback = 0;
        }
        mp_pop_mode(0, 0);
        step = mp_card_action_step;
        step += 1;
        mp_card_action_step = step;
        break;
    case 1:
        mp_card_action_step = 2;
        break;
    case 2:
        mp_clear_card_action();
        break;
    }
}
/* localdecomp:end mp_leave_card_mode */
