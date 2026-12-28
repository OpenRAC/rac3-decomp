#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A4020 */
extern s32 D_001D4CE8_sda;
extern s32 D_001D4CEC_sda;
extern s32 mp_first_card_type_us[];

/* If the state is not 2, sets a global to 4. Otherwise, when flag 0x20 or 0x2000 is set, sets the
 * global at 0x240578 to 14 and clears those two flags. */
void save_card_state_warn_no_save_us(void) {
    s32 flags;
    s32 state = mp_first_card_type_us[0];
    if (2 != state) {
        D_001D4CE8_sda = 4;
        return;
    }
    flags = D_001D4CEC_sda;
    if (flags & 0x2020) {
        s32 updated = flags & ~0x20;
        *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = 14;
        *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) = updated & ~0x2000;
    }
}
/* localdecomp:end func_L39_005A4020 */
