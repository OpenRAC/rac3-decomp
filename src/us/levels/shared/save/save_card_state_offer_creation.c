#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A3A78 */
extern s32 mp_first_card_type_us[];
extern s32 D_001D4CEC_sda;
extern s32 D_001D4CE8_sda;

/* Sets a mode word to 4 unless the state at `mp_first_card_type_us` is 2; otherwise, when flag bits 0x12 are set
 * in D_001D4CEC_sda, writes 15 to the word at 0x00240578. */
void save_card_state_offer_creation_us(void) {
    if (mp_first_card_type_us[0] != 2) {
        D_001D4CE8_sda = 4;
        return;
    }
    if (D_001D4CEC_sda & 0x12) {
        *(s32 *)0x00240578 = 15;
    }
}
/* localdecomp:end func_L39_005A3A78 */
