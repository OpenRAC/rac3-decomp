#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

extern s32 mp_card_dialog_flags;
extern s32 mp_card_dialog_state;
extern s32 mp_first_card_type[];

/* localdecomp:start mp_route_card_request */
/* mp_route_card_request: Select a load, save or rescan state. Pending message requests take
   precedence over the card type check. */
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
/* localdecomp:end mp_route_card_request */
