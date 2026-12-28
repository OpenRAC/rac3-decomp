#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A37F0 */
extern s32 mp_first_card_type_us[];
extern s32 D_001D4CEC_sda;
extern s32 D_001D4CE8_sda;

/* Probably the unformatted-memory-card case: sets D_001D4CE8_sda to 4 unless `mp_first_card_type_us`[0] is 2, in
 * which case it sets the screen state word to 12 if flag bits 0x806 are set. */
void save_card_state_check_existing_save_us(void) {
    if (mp_first_card_type_us[0] != 2) {
        D_001D4CE8_sda = 4;
        return;
    }
    if (D_001D4CEC_sda & 0x806) {
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 12;
    }
}
/* localdecomp:end func_L39_005A37F0 */
