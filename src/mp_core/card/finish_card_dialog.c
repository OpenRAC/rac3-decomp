#include "common.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_card_dialog */
__asm__(".extern mp_card_completion_callback_00287D00, 4");
extern s32 mp_card_dialog_state_00287D00;
extern s32 (*mp_card_completion_callback_00287D00)();
extern struct MpMemcardBlock mp_memcard_block_00287D00[];

/*
 * Run and clear the optional completion callback. Mark the card when status is zero and resume
 * dialog state 1. Ps2EeAs only uses $gp for this if it knows it is small before the use.
 */
void mp_finish_card_dialog(void) {
    if (mp_card_completion_callback_00287D00 != 0) {
        mp_card_completion_callback_00287D00();
        mp_card_completion_callback_00287D00 = 0;
    }
    if (mp_memcard_block_00287D00->error == 0) {
        mp_memcard_block_00287D00->pending = 1;
    }
    mp_card_dialog_state_00287D00 = 1;
}
/* localdecomp:end mp_finish_card_dialog */

/* localdecomp:start mp_wait_card_dialog_active */
extern u8 mp_card_dialog_flags_00287D50;
extern s32 mp_card_dialog_state_00287D50;
/* Return to the card check in state 4 when the active bit clears. */
void mp_wait_card_dialog_active(void) {
    if ((mp_card_dialog_flags_00287D50 ^ 1) & 1) {
        mp_card_dialog_state_00287D50 = 4;
    }
}
/* localdecomp:end mp_wait_card_dialog_active */
