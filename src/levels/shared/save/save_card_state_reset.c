#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_card_state_reset.h"

/* localdecomp:start func_L39_005A5120 */
extern s32 mp_first_card_result[];
extern s32 card_dialog_state_mp_sda;

/* Save screen state 0: clears the card's last info result and goes to state 4. */
void save_card_state_reset(void) {
    mp_first_card_result[0] = 0;
    card_dialog_state_mp_sda = 4;
}
/* localdecomp:end func_L39_005A5120 */

/* localdecomp:start func_L39_005A5138 */
extern s32 mp_first_card_type[];
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403F8, 16");
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");

/* Save screen state 1, the card has a usable save: moves on for a load or save request or a
   failure, and to state 4 when the card stops being ready. */
void save_card_state_ready(void) {
    s32 flags, next_state, new_flags;
    if (mp_first_card_type[0] != 2) {
        card_dialog_state_mp = 4;
    } else if (card_dialog_flags_mp & 4) {
        card_dialog_state_mp = 0x1E;
    } else if (card_dialog_flags_mp & 2) {
        card_dialog_state_mp = 0x1D;
    }
    flags = card_dialog_flags_mp;
    if (flags & 0x80) {
        next_state = 0x18;
        new_flags = flags ^ 0x80;
    } else if (flags & 0x100) {
        next_state = 0x16;
        new_flags = flags ^ 0x100;
    } else {
        return;
    }
    new_flags |= 0x40;
    card_dialog_state_mp = next_state;
    card_dialog_flags_mp = new_flags;
}
/* localdecomp:end func_L39_005A5138 */

/* localdecomp:start func_L39_005A51C0 */
typedef struct {
    u8 pad0[0x16C];
    s32 error_code;
    u8 pad170[0x17C - 0x170];
    s32 w17C;
} MpCardLoadDoneView;

extern void (*save_card_load_done_callback_mp)(void);
extern MpCardLoadDoneView mp_memcard_block;
extern s32 card_dialog_state_mp;
__asm__(".extern D_L39_002403F8, 16");

/* Save screen state 2: runs the pending after-load callback once and goes to state 1. */
void save_card_state_load_done(void) {
    if (save_card_load_done_callback_mp != 0) {
        save_card_load_done_callback_mp();
        save_card_load_done_callback_mp = 0;
    }
    if (mp_memcard_block.error_code == 0) {
        mp_memcard_block.w17C = 1;
    }
    card_dialog_state_mp = 1;
}
/* localdecomp:end func_L39_005A51C0 */
