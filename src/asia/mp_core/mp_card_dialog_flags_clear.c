#include "common.h"

extern s32 mp_card_dialog_flags;

/* Clears the memory card dialog's flags 2, 4, 0x1000, 8 and 0x10. */
void mp_card_dialog_flags_clear(void) {
    mp_card_dialog_flags &= ~2;
    mp_card_dialog_flags &= ~4;
    mp_card_dialog_flags &= ~0x1000;
    mp_card_dialog_flags &= ~8;
    mp_card_dialog_flags &= ~0x10;
}
