#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_start_card_mode(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_start_card_mode */
extern s32 mp_card_mode_action;
extern s32 mp_card_action_step;
/* mp_start_card_mode: Set the requested card action and rewind its step counter when entering
   mode 18. */
void mp_start_card_mode(s32 action) { mp_card_mode_action = action; mp_card_action_step = 0; }
/* localdecomp:end mp_start_card_mode */
