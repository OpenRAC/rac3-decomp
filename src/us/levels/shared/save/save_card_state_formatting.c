#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3790 */

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CEC_sda;

/* Probably part of the save card menu: when the menu mode is 2 and nothing is selected, sets the
 * next screen to 0x13 (adding flag 0x40 to a global) if extra is set, else to 0x10. */
void save_card_state_formatting_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    if (state->state != 2 || state->request >= 0) {
        return;
    }
    if (state->error != 0) {
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 0x13;
        D_001D4CEC_sda = *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) | 0x40;
        return;
    }
    *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 0x10;
}
/* localdecomp:end func_L39_005A3790 */
