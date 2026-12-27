#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3B88 */

extern struct MpMemcardBlock mp_memcard_block_us;
extern s32 D_001D4CEC_sda;

/* When the state's mode is 2 and selected is negative, either sets D_001D4CEC_sda flag 0x40 and
 * writes 0x14 to the word at 0x00240578, or clears field 0x148, writes 0x1F there and resets the
 * phase. */
void save_card_state_create_wait_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    if (state->state != 2 || state->request >= 0) {
        return;
    }
    if (state->error != 0) {
        D_001D4CEC_sda = *(s32 *)0x0024057C | 0x40;
        *(s32 *)0x00240578 = 0x14;
    } else {
        state->card_index = 0;
        *(s32 *)0x00240578 = 0x1F;
        state->file_status = 0;
    }
}
/* localdecomp:end func_L39_005A3B88 */
