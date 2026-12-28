#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3830 */

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CEC_sda;

/* When the menu state is mode 2 with nothing selected, selects entry 7, resets two fields, stores
 * 13 in a global and clears bit 0x800 in a flags word. */
void save_card_state_search_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    if (state->state == 2 && state->request < 0) {
        state->result = 0;
        state->request = 7;
        state->request_card = 0;
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 13;
        *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) = D_001D4CEC_sda & ~0x800;
    }
}
/* localdecomp:end func_L39_005A3830 */
