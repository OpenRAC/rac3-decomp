#include "common.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_update_card_dialog(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_update_card_dialog */
__asm__(".extern D_002444F8, 16");
__asm__(".extern mp_card_dialog_frames, 16");
__asm__(".extern mp_card_dialog_flags, 16");
__asm__(".extern mp_card_dialog_state_00287B50, 16");
extern struct MpMemcardBlock mp_memcard_block;
extern char D_002444F8;
extern int mp_card_dialog_frames;
extern int mp_card_dialog_flags;
extern int mp_card_dialog_state_00287B50;
extern int mp_card_dialog_state_00287B50 __attribute__((section(".sdata")));
extern void (*mp_card_dialog_handlers[])(void);

/*
 * Handle pending dialog requests, dispatch the current card handler and count frames in that
 * state. Reset the counter on a transition.
 */
void mp_update_card_dialog(void) {
    int previousState;
    if (mp_memcard_block.error != 0 || (mp_memcard_block.type == 2 && mp_memcard_block.result != 0) || mp_memcard_block.load_errors > 0)
        D_002444F8 = 1;
    previousState = mp_card_dialog_state_00287B50;
    if (mp_card_dialog_flags & 0x80) {
        mp_card_dialog_state_00287B50 = 24;
        mp_card_dialog_flags = (mp_card_dialog_flags & ~0x80) | 0x40;
    }
    if (mp_card_dialog_flags & 0x100) {
        mp_card_dialog_state_00287B50 = 22;
        mp_card_dialog_flags = (mp_card_dialog_flags & ~0x100) | 0x40;
    }
    mp_card_dialog_handlers[mp_card_dialog_state_00287B50]();
    mp_card_dialog_frames++;
    if (mp_card_dialog_state_00287B50 != previousState)
        mp_card_dialog_frames = 0;
}
/* localdecomp:end mp_update_card_dialog */
