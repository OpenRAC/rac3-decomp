#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006C87E0 */
/* mp_city_select_set_mode: (screen, mode) Set the caller's list mode. Modes 2 and 3 include an
 * extra choice. */
void mp_city_select_set_mode(void *screen, s32 mode) {
    *(s32 *)((u8 *)screen + 0x3A8) = mode;
}
/* localdecomp:end func_L39_006C87E0 */
