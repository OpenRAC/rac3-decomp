#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A3550 */
extern void (*D_001D7960_sda)(void);
extern struct MpMemcardBlock mp_memcard_block_us;

/* Calls the pending callback in global D_001D7960_sda if there is one and clears it, sets a flag
 * when flag16C is 0, and writes 1 to the word at 0x00240578. */
void save_card_state_load_done_us(void) {
    void (*callback)(void) = D_001D7960_sda;
    if (callback != 0) {
        callback();
        D_001D7960_sda = 0;
    }
    if (mp_memcard_block_us.error == 0) {
        mp_memcard_block_us.pending = 1;
    }
    *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 1;
}
/* localdecomp:end func_L39_005A3550 */
