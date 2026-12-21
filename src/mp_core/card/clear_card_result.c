#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_clear_card_result */
extern s32 mp_first_card_result[];
extern s32 mp_card_dialog_state;

/* mp_clear_card_result: Clear the first card result and return the dialog to state 4. */
void mp_clear_card_result(void) {
    mp_first_card_result[0] = 0;
    mp_card_dialog_state = 4;
}
/* localdecomp:end mp_clear_card_result */

/* localdecomp:start mp_select_card_dialog */
extern s32 mp_first_card_type[];
extern s32 mp_card_dialog_state;
__asm__(".extern mp_card_dialog_state, 16");
extern s32 mp_card_dialog_flags;
__asm__(".extern mp_card_dialog_flags, 16");

/* mp_select_card_dialog: Choose a dialog state from the card type and request bits. Requests
   0x80 and 0x100 override the normal branch. */
void mp_select_card_dialog(void) {
    s32 flags, nextState, remainingFlags;
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state = 4;
    } else if (mp_card_dialog_flags & 4) {
        mp_card_dialog_state = 0x1E;
    } else if (mp_card_dialog_flags & 2) {
        mp_card_dialog_state = 0x1D;
    }
    flags = mp_card_dialog_flags;
    if (flags & 0x80) {
        nextState = 0x18;
        remainingFlags = flags ^ 0x80;
    } else if (flags & 0x100) {
        nextState = 0x16;
        remainingFlags = flags ^ 0x100;
    } else {
        return;
    }
    remainingFlags |= 0x40;
    mp_card_dialog_state = nextState;
    mp_card_dialog_flags = remainingFlags;
}
/* localdecomp:end mp_select_card_dialog */
