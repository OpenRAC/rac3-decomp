#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3888 */

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CE8_sda;

/* Sets the menu value D_001D4CE8_sda from the global state block (to 14, 4 or 21 depending on its
 * fields and a total under 600) when mode 2 has no selection; also writes 18 to a fixed address in
 * one case. */
void save_card_state_search_wait_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    s16 phase;
    if (state->state != 2 || state->request >= 0) {
        return;
    }
    if (state->error != 0) {
        D_001D4CE8_sda = 14;
        return;
    }
    if (state->type != 2) {
        D_001D4CE8_sda = 4;
        return;
    }
    phase = state->file_status;
    if (phase == -2) {
        if (state->free_clusters + state->reclaimable < 600) {
            D_001D4CE8_sda = 21;
        } else {
            D_001D4CE8_sda = 14;
        }
        return;
    }
    if (phase >= -1) {
        *(s32 *)0x00240578 = 18;
    }
}
/* localdecomp:end func_L39_005A3888 */
