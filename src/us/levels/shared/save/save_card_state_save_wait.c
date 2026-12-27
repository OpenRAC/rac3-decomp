#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3F28 */

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
__asm__(".extern D_001D7958_sda, 4");
extern void (*D_001D7958_sda)(void);

/* Clears flag 2 of `card_dialog_flags_mp_us`; if the state's word 0x15C is 2 and 0x164 is negative, sets
 * either flag 0x40 and 0x18 or value 1 at D_L39_00240578, then calls and clears a pending callback. */
void save_card_state_save_wait_us(void) {
    s32 v = card_dialog_flags_mp_us & ~2;

    card_dialog_flags_mp_us = v;
    if (mp_memcard_block_us.state == 2) {
        if (mp_memcard_block_us.request < 0) {
            if (mp_memcard_block_us.error != 0 || mp_memcard_block_us.load_errors != 0) {
                card_dialog_flags_mp_us = v | 0x40;
                D_L39_00240578 = 0x18;
            } else {
                D_L39_00240578 = 1;
            }
            if (D_001D7958_sda != 0) {
                D_001D7958_sda();
                D_001D7958_sda = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_005A3F28 */
