#include "common.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_card_rescan */
extern struct MpMemcardBlock mp_memcard_block_00288128;
extern s32 mp_card_dialog_state;
extern s32 mp_card_dialog_flags;
extern s32 mp_saved_card_slot;
__asm__(".extern mp_saved_card_slot, 4");
extern void (*mp_card_probe_callback)(void);
__asm__(".extern mp_card_probe_callback, 4");

/*
 * Check the scan and available space, restore a saved slot selection when requested, then run the
 * one-shot scan callback.
 */
void mp_finish_card_rescan(void)
{
    struct MpMemcardBlock *card = &mp_memcard_block_00288128;
    s32 fileStatus;
    s32 flags;

    if (card->state != 2 || card->request >= 0)
        return;
    if (card->error != 0) {
        mp_card_dialog_state = 0x18;
        mp_card_dialog_flags |= 0x40;
    } else if (card->type != 2) {
        mp_card_dialog_state = 4;
    } else {
        fileStatus = card->file_status;
        if (fileStatus == -2) {
            if (card->free_clusters + card->reclaimable < 600) {
                mp_card_dialog_state = 0x15;
            } else {
                mp_card_dialog_state = 0x18;
                mp_card_dialog_flags |= 0x40;
            }
        } else if (fileStatus < -1) {
        } else if (fileStatus != -1) {
            mp_card_dialog_state = 0x12;
        } else {
            flags = mp_card_dialog_flags;
            if (flags & 0x1000) {
                card->file_status = mp_saved_card_slot;
                mp_saved_card_slot = fileStatus;
                mp_card_dialog_flags = flags & ~0x1000;
            }
            mp_card_dialog_state = 0x12;
        }
    }
    if (mp_card_probe_callback != 0) {
        mp_card_probe_callback();
        mp_card_probe_callback = 0;
    }
}
/* localdecomp:end mp_finish_card_rescan */
