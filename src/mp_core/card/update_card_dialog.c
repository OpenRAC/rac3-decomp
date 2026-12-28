#include "common.h"
#include "version.h"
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
#ifdef VERSION_ASIA
extern s32 save_card_settle_frames;
__asm__(".extern save_card_settle_frames, 4");
extern s32 mp_card_dialog_flags_near;
__asm__(".extern mp_card_dialog_flags_near, 4");
extern s32 mp_card_dialog_state_near;
__asm__(".extern mp_card_dialog_state_near, 4");
#endif

/*
 * Handle pending dialog requests, dispatch the current card handler and count frames in that
 * state. Reset the counter on a transition.
 */
void mp_update_card_dialog(void) {
    int previousState;
#ifdef VERSION_ASIA
    int flags;
    /* Frames left in which the dialog does not yet report a missing card. */
    int frames = save_card_settle_frames - 1;
    save_card_settle_frames = frames >= 0 ? frames : 0;
    if (mp_memcard_block.error != 0 || (mp_memcard_block.type == 2 && mp_memcard_block.result != 0) || mp_memcard_block.load_errors > 0) {
        do { D_002444F8 = 1; } while (0);
        flags = mp_card_dialog_flags;
    } else {
        flags = mp_card_dialog_flags_near;
    }
    previousState = mp_card_dialog_state_near;
    if (flags & 0x80) {
        mp_card_dialog_state_00287B50 = 24;
        mp_card_dialog_flags = (flags & ~0x80) | 0x40;
    }
#else
    if (mp_memcard_block.error != 0 || (mp_memcard_block.type == 2 && mp_memcard_block.result != 0) || mp_memcard_block.load_errors > 0)
        D_002444F8 = 1;
    previousState = mp_card_dialog_state_00287B50;
    if (mp_card_dialog_flags & 0x80) {
        mp_card_dialog_state_00287B50 = 24;
        mp_card_dialog_flags = (mp_card_dialog_flags & ~0x80) | 0x40;
    }
#endif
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
