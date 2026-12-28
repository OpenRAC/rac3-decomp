#include "common.h"
#include "version.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 mp_card_dialog_flags;
extern s32 mp_card_dialog_state;
extern s32 mp_first_card_type[];

/* localdecomp:start mp_route_card_request */
#ifdef VERSION_ASIA
extern s32 D_001D4CEC_sda_002884D0;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern s32 save_message_state;
extern struct {
     s32 unk_00[2];
     s32 type;
     s32 unk_0C;
     s32 result;
} mp_first_card;
__asm__(".extern save_message_state, 16");
__asm__(".extern D_001D4CEC_sda_002884D0, 4");

void mp_route_card_request(void) {
    s32 w = card_dialog_flags_mp_us;

    if (w & 4) {
        D_L39_00240578 = 0x1E;
    }
    if (w & 2) {
        D_L39_00240578 = 0x1D;
    }
    if (w & 0x800) {
        D_L39_00240578 = 0xC;
    }
    if (w & 0x80) {
        D_L39_00240578 = 0x18;
        D_001D4CEC_sda_002884D0 = (w ^ 0x80) | 0x40;
    } else if (w & 0x100) {
        D_L39_00240578 = 0x16;
        D_001D4CEC_sda_002884D0 = (w ^ 0x100) | 0x40;
    }
    else if (mp_first_card.type != 2) {
        D_L39_00240578 = 4;
    } else if (mp_first_card.result != 0) {
        save_message_state = 5;
    }
}
#else
/*
 * Select a load, save or rescan state. Pending message requests take precedence over the card type
 * check.
 */
void mp_route_card_request(void) {
    s32 cardType;

    if (mp_card_dialog_flags & 4)
        mp_card_dialog_state = 30;
    if (mp_card_dialog_flags & 2)
        mp_card_dialog_state = 29;
    if (mp_card_dialog_flags & 0x800)
        mp_card_dialog_state = 12;

    if (mp_card_dialog_flags & 0x80) {
        mp_card_dialog_state = 24;
        mp_card_dialog_flags = (mp_card_dialog_flags ^ 0x80) | 0x40;
        return;
    }
    if (mp_card_dialog_flags & 0x100) {
        mp_card_dialog_state = 22;
        mp_card_dialog_flags = (mp_card_dialog_flags ^ 0x100) | 0x40;
        return;
    }
    cardType = mp_first_card_type[0];
    if (cardType != 2)
        mp_card_dialog_state = 4;
}
#endif
/* localdecomp:end mp_route_card_request */
