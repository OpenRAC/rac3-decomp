#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_card_load */
typedef struct { u8 pad[0x15C]; s32 state; u8 pad2[4]; s32 request; u8 pad3[4]; s32 error; } LoadStatus;
extern LoadStatus mp_memcard_block_00288650;
extern s32 mp_card_dialog_flags_00288650;
extern s32 mp_card_dialog_state_00288650;
/* mp_finish_card_load: Consume the load request. Once idle, select the completion state on
   success or latch the load error message. */
void mp_finish_card_load(void) {
    LoadStatus *card = &mp_memcard_block_00288650;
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
