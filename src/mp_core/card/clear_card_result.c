#include "common.h"
#include "version.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_clear_card_result */
#ifdef VERSION_ASIA
extern s32 mp_first_card_result_us[];
extern s32 D_L39_00240578;
extern s32 save_screen_restore_state;
__asm__(".extern save_screen_restore_state, 4");
__asm__(".extern save_message_state, 16");
extern s32 save_message_state;

void mp_clear_card_result(void) {
    mp_first_card_result_us[0] = 0;
    save_message_state = 4;
    save_screen_restore_state = 5;
}
#else
extern s32 mp_first_card_result[];
extern s32 mp_card_dialog_state;

/* Clear the first card result and return the dialog to state 4. */
void mp_clear_card_result(void) {
    mp_first_card_result[0] = 0;
    mp_card_dialog_state = 4;
}
#endif
/* localdecomp:end mp_clear_card_result */

/* localdecomp:start mp_select_card_dialog */
extern s32 mp_first_card_type[];
__asm__(".extern mp_card_dialog_state, 16");
extern s32 mp_card_dialog_flags;
__asm__(".extern mp_card_dialog_flags, 16");

/*
 * Choose a dialog state from the card type and request bits. Requests 0x80 and 0x100 override the
 * normal branch.
 */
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
