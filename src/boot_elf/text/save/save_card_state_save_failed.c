#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0039BDF0 */
extern s32 save_screen_flags[];
extern s32 save_card_step[];

/* Save screen state 24, save failed message: returns to state 4 once the message is dismissed. */
void save_card_state_save_failed(void) {
    if (!(save_screen_flags[0] & 0x40)) save_card_step[0] = 4;
}
/* localdecomp:end func_0039BDF0 */
