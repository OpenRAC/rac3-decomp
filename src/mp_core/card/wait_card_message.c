#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_wait_card_message */
extern s32 mp_card_dialog_flags[];
extern s32 mp_card_dialog_state[];

/* Stay in the current dialog until the message bit clears, then resume card detection. */
void mp_wait_card_message(void) {
    if (!(mp_card_dialog_flags[0] & 0x40)) mp_card_dialog_state[0] = 4;
}
/* localdecomp:end mp_wait_card_message */

/* localdecomp:start mp_close_card_probe_message */
extern void (*mp_card_probe_callback)(void);
/* Consume the one-shot scan callback and return to card detection when the message closes. */
void mp_close_card_probe_message(void) {
    if (mp_card_probe_callback != 0) {
        mp_card_probe_callback();
        mp_card_probe_callback = 0;
    }
    if (!(mp_card_dialog_flags[0] & 0x40)) mp_card_dialog_state[0] = 4;
}
/* localdecomp:end mp_close_card_probe_message */
