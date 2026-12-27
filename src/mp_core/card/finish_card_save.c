#include "common.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_card_save */

extern struct MpMemcardBlock mp_memcard_block;
extern s32 mp_card_dialog_flags;
extern s32 mp_card_dialog_state;
__asm__(".extern mp_card_save_completion_callback, 4");
extern void (*mp_card_save_completion_callback)(void);

/*
 * Clear the save request and wait for idle. Report card or record errors and run the pending
 * completion callback.
 */
void mp_finish_card_save(void) {
    s32 flags = mp_card_dialog_flags & ~2;

    mp_card_dialog_flags = flags;
    if (mp_memcard_block.state == 2) {
        if (mp_memcard_block.request < 0) {
            if (mp_memcard_block.error != 0 || mp_memcard_block.load_errors != 0) {
                mp_card_dialog_flags = flags | 0x40;
                mp_card_dialog_state = 0x18;
            } else {
                mp_card_dialog_state = 1;
            }
            if (mp_card_save_completion_callback != 0) {
                mp_card_save_completion_callback();
                mp_card_save_completion_callback = 0;
            }
        }
    }
}
/* localdecomp:end mp_finish_card_save */

/* localdecomp:start mp_card_dialog_idle */
/* Return without changing the card dialog or its request flags. */
void mp_card_dialog_idle(void) {
}
/* localdecomp:end mp_card_dialog_idle */
