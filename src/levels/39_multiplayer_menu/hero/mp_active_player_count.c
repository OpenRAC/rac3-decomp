#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005C4350 */
/*
 * mp_active_player_count: Counts how many of the 8 player records in `mp_controllers_l39` (0x5C0
 * bytes each, flag byte at +0x558) have their flag set. Called by the menu code
 * (`mp_game_info_input`, `mp_create_input`).
 */
extern u8 mp_controllers_l39[];

s32 mp_active_player_count(void) {
    s32 set_count;
    s32 i;
    u8 *records;
    u8 *flag;

    set_count = 0;
    records = mp_controllers_l39;
    flag = records + 0x558;
    for (i = 7; i >= 0; i--) {
        if (*flag != 0) {
            set_count++;
        }
        flag += 0x5C0;
    }
    return set_count;
}
/* localdecomp:end func_L39_005C4350 */
