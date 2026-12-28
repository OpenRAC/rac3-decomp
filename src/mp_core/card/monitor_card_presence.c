#include "common.h"
#include "version.h"
#include "structs/globals_save.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_monitor_card_presence */
extern s32 mp_card_dialog_state_002885E0;
__asm__(".extern mp_card_dialog_state_002885E0, 16");
extern s32 mp_first_card_type[];
#ifdef VERSION_ASIA
extern struct MemoryCardState mp_first_card[];
extern s32 mp_card_dialog_state_near;
__asm__(".extern mp_card_dialog_state_near, 4");
/*
 * Return to state 4 when the first port no longer reports a type 2 card, and to state 5 when the
 * card then needs formatting.
 */
void mp_monitor_card_presence(void) {
    struct MemoryCardState *card = mp_first_card;
    if (card->type != 2) {
        mp_card_dialog_state_near = 4;
        return;
    }
    if (card->unk_10 != 0) mp_card_dialog_state_002885E0 = 5;
}
#else
/* Return to state 4 when the first port no longer reports a type 2 card. */
void mp_monitor_card_presence(void) {
    if (mp_first_card_type[0] != 2) {
        mp_card_dialog_state_002885E0 = 4;
    }
}
#endif
/* localdecomp:end mp_monitor_card_presence */
