#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3760 */

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CE8_sda;

/* Clears a field of the global state block at `mp_memcard_block_us`, sets two other fields (0 and 3) when the
 * selection field is negative, and sets a menu value D_001D4CE8_sda to 10. */
void save_card_state_format_pending_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    state->result = 0;
    if (state->request < 0) {
        state->request_card = 0;
        state->request = 3;
    }
    D_001D4CE8_sda = 10;
}
/* localdecomp:end func_L39_005A3760 */
