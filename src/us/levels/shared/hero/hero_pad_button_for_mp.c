#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_005C2098 */

extern struct MpPlayerSettings mp_player_settings_us;

/* Maps a value for an input slot: when the slot's flag is set, turns 0x40 into 0x44, 4 into 1 and 8
 * into 2; any other value is returned unchanged. */
s32 hero_pad_button_for_mp_us(s32 value, u32 index) {
    if (mp_player_settings_us.time[index] != 0) {
        switch (value) {
        case 0x40:
            return 0x44;
        case 4:
            return 1;
        case 8:
            return 2;
        }
    }
    return value;
}
/* localdecomp:end func_L39_005C2098 */
