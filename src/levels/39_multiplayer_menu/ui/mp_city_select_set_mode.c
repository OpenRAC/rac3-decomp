#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006C87E0 */
/* Set the caller's list mode. Modes 2 and 3 include an extra choice. */
void mp_city_select_set_mode(struct MpCitySelectSetModeScreen *screen, s32 mode) {
    screen->mode = mode;
}
/* localdecomp:end func_L39_006C87E0 */
