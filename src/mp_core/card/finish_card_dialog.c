#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_card_dialog */
/* Ps2EeAs only uses $gp for this if it knows it is small before the use. */
__asm__(".extern mp_card_completion_callback_00287D00, 4");
extern s32 mp_card_dialog_state_00287D00;
extern s32 (*mp_card_completion_callback_00287D00)();
typedef struct { u8 pad0[0x16C]; s32 status; u8 pad170[0xC]; s32 pending; } DialogStatus;
extern DialogStatus mp_memcard_block_00287D00[];

/* mp_finish_card_dialog: Run and clear the optional completion callback. Mark the card when
   status is zero and resume dialog state 1. */
void mp_finish_card_dialog(void) {
    if (mp_card_completion_callback_00287D00 != 0) {
        mp_card_completion_callback_00287D00();
        mp_card_completion_callback_00287D00 = 0;
    }
    if (mp_memcard_block_00287D00->status == 0) {
        mp_memcard_block_00287D00->pending = 1;
    }
    mp_card_dialog_state_00287D00 = 1;
}
/* localdecomp:end mp_finish_card_dialog */

/* localdecomp:start mp_wait_card_dialog_active */
extern u8 mp_card_dialog_flags_00287D50;
extern s32 mp_card_dialog_state_00287D50;
/* mp_wait_card_dialog_active: Return to the card check in state 4 when the active bit clears. */
void mp_wait_card_dialog_active(void) {
    if ((mp_card_dialog_flags_00287D50 ^ 1) & 1) {
        mp_card_dialog_state_00287D50 = 4;
    }
}
/* localdecomp:end mp_wait_card_dialog_active */
