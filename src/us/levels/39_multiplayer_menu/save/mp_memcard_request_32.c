#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005E09A8 */

extern struct MpMemcardBlock mp_memcard_block_us;

/*
 * If the field of the global state `mp_memcard_block_us` is negative, clears the field and sets
 * +0x164 to 32.
 */
void mp_memcard_request_32_us(void) {
    struct MpMemcardBlock *state = &mp_memcard_block_us;
    if (state->request < 0) {
        state->request_card = 0;
        state->request = 32;
    }
}
/* localdecomp:end func_L39_005E09A8 */
