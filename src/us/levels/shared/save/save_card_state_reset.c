#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A34B0 */
extern s32 mp_first_card_result_us[];
extern s32 D_L39_00240578;

/* Clears `mp_first_card_result_us`[0] and sets D_L39_00240578 to 4. */
void save_card_state_reset_us(void) {
    mp_first_card_result_us[0] = 0;
    D_L39_00240578 = 4;
}
/* localdecomp:end func_L39_005A34B0 */
