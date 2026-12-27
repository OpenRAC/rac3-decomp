#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005A3E30 */
extern s32 mp_first_card_type_us[];

/* Sets the menu state word at 0x00240578 to 4 when `mp_first_card_type_us`[0] is not 2. */
void save_l39_card_state_no_room_us(void) {
    if (mp_first_card_type_us[0] != 2) {
        *(s32 *)0x00240578 = 4;
    }
}
/* localdecomp:end func_L39_005A3E30 */
