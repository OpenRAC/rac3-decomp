#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_finish_card_save */
typedef struct SaveStatus {
    u8 pad0[0x24];
    s32 recordErrors;
    u8 pad28[0x15C - 0x28];
    s32 state;
    u8 pad160[4];
    s32 request;
    u8 pad168[4];
    s32 error;
} SaveStatus;

extern SaveStatus mp_memcard_block;
extern s32 mp_card_dialog_flags;
extern s32 mp_card_dialog_state;
__asm__(".extern mp_card_save_completion_callback, 4");
extern void (*mp_card_save_completion_callback)(void);

/* mp_finish_card_save: Clear the save request and wait for idle. Report card or record errors
   and run the pending completion callback. */
void mp_finish_card_save(void) {
    s32 flags = mp_card_dialog_flags & ~2;

    mp_card_dialog_flags = flags;
    if (mp_memcard_block.state == 2) {
        if (mp_memcard_block.request < 0) {
            if (mp_memcard_block.error != 0 || mp_memcard_block.recordErrors != 0) {
                mp_card_dialog_flags = flags | 0x40;
                mp_card_dialog_state = 0x18;
            } else {
                mp_card_dialog_state = 1;
            }
            if (mp_card_save_completion_callback != 0) {
                mp_card_save_completion_callback();
                mp_card_save_completion_callback = 0;
            }
        }
    }
}
/* localdecomp:end mp_finish_card_save */

/* localdecomp:start mp_card_dialog_idle */
/* mp_card_dialog_idle: Return without changing the card dialog or its request flags. */
void mp_card_dialog_idle(void) {
}
/* localdecomp:end mp_card_dialog_idle */
