#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D6458 */
extern u8 mp_player_menu_open[8];

/* Returns byte `index` of the 8-byte array `mp_player_menu_open`. */
u8 mp_player_menu_open_get(s32 index) {
    return mp_player_menu_open[index];
}
/* localdecomp:end func_L39_005D6458 */

/* localdecomp:start func_L39_005D6468 */
extern u8 mp_player_menu_open[8];

/* Sets byte `index` of the 8-byte array `mp_player_menu_open` to `value`. */
void mp_player_menu_open_set(s32 index, u8 value) {
    mp_player_menu_open[index] = value;
}
/* localdecomp:end func_L39_005D6468 */
