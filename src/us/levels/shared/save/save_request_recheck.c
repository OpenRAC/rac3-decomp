#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A42D8 */
extern s32 mp_selected_card_index_us[];
extern s32 D_001D4CEC_sda;

/* Clears `mp_selected_card_index_us`[0] and sets bit 0x800 in the screen flags word. */
void save_request_recheck_us(void) {
    s32 previous = *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C);
    mp_selected_card_index_us[0] = 0;
    D_001D4CEC_sda = previous | 0x800;
}
/* localdecomp:end func_L39_005A42D8 */
