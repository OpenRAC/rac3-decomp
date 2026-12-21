#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_clear_card_action(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_dispatch_card_action */
extern s32 mp_card_mode_action;
extern void mp_run_card_overwrite(void);
extern void mp_run_card_save(void);
extern void mp_run_card_load(void);
extern void mp_run_card_save_prompt(void);
extern void mp_run_card_load_prompt(void);
extern void mp_delay_card_exit(void);
extern void mp_run_card_rescan(void);
extern void mp_leave_card_mode(void);
extern s32 mp_pop_mode(s32, s32);

/* mp_dispatch_card_action: Run one step of the action chosen on entry to mode 18. Actions 7 and
   8 draw their own prompts. An idle or unknown action pops the mode. */
void mp_dispatch_card_action(void)
{
    switch (mp_card_mode_action) {
    case 1:
        mp_run_card_overwrite();
        break;
    case 2:
        mp_run_card_save();
        break;
    case 3:
        mp_run_card_load();
        break;
    case 7:
        mp_run_card_save_prompt();
        break;
    case 8:
        mp_run_card_load_prompt();
        break;
    case 5:
        mp_delay_card_exit();
        break;
    case 4:
        mp_run_card_rescan();
        break;
    case 6:
        mp_leave_card_mode();
        break;
    case 0:
    default:
        mp_pop_mode(0, 0);
        break;
    }
}
/* localdecomp:end mp_dispatch_card_action */

/* localdecomp:start mp_clear_card_action */
__asm__(".extern mp_card_mode_action, 4");
extern s32 mp_card_mode_action;
/* mp_clear_card_action: Reset the card action to zero so the dispatcher leaves the mode on its
   next update. */
void mp_clear_card_action(void) {
    mp_card_mode_action = 0;
}
/* localdecomp:end mp_clear_card_action */
