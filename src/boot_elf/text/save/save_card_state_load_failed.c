#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 39BCB0.c's earlier functions */
extern s32 save_card_step[];
extern s32 save_screen_flags[];

/* localdecomp:start func_0039BD48 */
extern void (*save_card_load_done_callback)(void);
/* Save screen state 22, load failed message: runs the after-load callback once and returns to
   state 4 when the message is dismissed. */
void save_card_state_load_failed(void) {
    if (save_card_load_done_callback != 0) {
        save_card_load_done_callback();
        save_card_load_done_callback = 0;
    }
    if (!(save_screen_flags[0] & 0x40)) save_card_step[0] = 4;
}
/* localdecomp:end func_0039BD48 */
