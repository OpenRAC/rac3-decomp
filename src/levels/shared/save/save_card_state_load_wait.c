#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A5B10 */
typedef struct { u8 pad0[0x15C]; s32 state; s32 step; s32 queued_state; s32 queued_port; s32 error_code; } MpCardLoadWaitView;
extern MpCardLoadWaitView mp_memcard_block;
extern s32 card_dialog_flags_mp;
extern s32 card_dialog_state_mp;
/* Waits for the load to finish (save screen state 23): goes to the load failed message (22) on
   an error, otherwise to state 2. */
void save_card_state_load_wait(void) {
    card_dialog_flags_mp &= ~4;
    if (mp_memcard_block.state == 2 && mp_memcard_block.queued_state < 0) {
        if (mp_memcard_block.error_code != 0) {
            card_dialog_flags_mp |= 0x40;
            card_dialog_state_mp = 0x16;
        } else {
            card_dialog_state_mp = 2;
        }
    }
}
/* localdecomp:end func_L39_005A5B10 */
