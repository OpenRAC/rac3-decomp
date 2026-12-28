#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A35F0 */

extern struct MpMemcardBlock mp_memcard_block_us;

/* Sets the previous and current values of the global state record `mp_memcard_block_us` to -1 and sets the
 * global at 0x240578 to 6. */
void save_l39_card_state_recheck_us(void) {
    mp_memcard_block_us.request = -1;
    *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 6;
    mp_memcard_block_us.request_card = -1;
}
/* localdecomp:end func_L39_005A35F0 */
