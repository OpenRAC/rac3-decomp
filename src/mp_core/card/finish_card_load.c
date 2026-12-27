#include "common.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_card_load */
extern struct MpMemcardBlock mp_memcard_block_00288650;
extern s32 mp_card_dialog_flags_00288650;
extern s32 mp_card_dialog_state_00288650;
/*
 * Consume the load request. Once idle, select the completion state on success or latch the load
 * error message.
 */
void mp_finish_card_load(void) {
    struct MpMemcardBlock *card = &mp_memcard_block_00288650;
    mp_card_dialog_flags_00288650 &= ~4;
    if (card->state == 2 && card->request < 0) {
        if (card->error != 0) {
            mp_card_dialog_flags_00288650 |= 0x40;
            mp_card_dialog_state_00288650 = 0x16;
        } else {
            mp_card_dialog_state_00288650 = card->state;
        }
    }
}
/* localdecomp:end mp_finish_card_load */
