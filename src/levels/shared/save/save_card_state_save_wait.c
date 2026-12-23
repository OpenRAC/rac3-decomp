#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/save/save_card_state_save_wait.h"

/* localdecomp:start func_L39_005A5B98 */
typedef struct MpCardSaveWaitView {
    u8 pad0[0x24];
    s32 load_errors;
    u8 pad28[0x15C - 0x28];
    s32 state;
    u8 pad160[4];
    s32 queued_state;
    u8 pad168[4];
    s32 error_code;
} MpCardSaveWaitView;

extern MpCardSaveWaitView mp_memcard_block;
extern s32 card_dialog_flags_mp;
extern s32 card_dialog_state_mp;
__asm__(".extern D_001D7998_sda, 4");
extern void (*save_card_save_done_callback_mp)(void);

/* Waits for the save to finish (probably save screen state 25): goes to the save failed message
   (24) on an error, otherwise to state 1, and runs the after-save callback once. */
void save_card_state_save_wait(void) {
    s32 flags = card_dialog_flags_mp & ~2;

    card_dialog_flags_mp = flags;
    if (mp_memcard_block.state == 2) {
        if (mp_memcard_block.queued_state < 0) {
            if (mp_memcard_block.error_code != 0 || mp_memcard_block.load_errors != 0) {
                card_dialog_flags_mp = flags | 0x40;
                card_dialog_state_mp = 0x18;
            } else {
                card_dialog_state_mp = 1;
            }
            if (save_card_save_done_callback_mp != 0) {
                save_card_save_done_callback_mp();
                save_card_save_done_callback_mp = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_005A5B98 */
