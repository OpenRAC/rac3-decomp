#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3B28 */

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CEC_sda;

/* If the menu is in mode 2 with nothing selected, selects entry 9, clears bits 2 and 0x10 of the
 * flags word, zeroes field 0x168 and sets the screen state to 0x11. */
void save_card_state_create_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    s32 flags;
    if (state->state == 2 && state->request < 0) {
        flags = D_001D4CEC_sda;
        flags &= ~2;
        flags &= ~0x10;
        state->request = 9;
        *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) = flags;
        state->request_card = 0;
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 0x11;
    }
}
/* localdecomp:end func_L39_005A3B28 */
