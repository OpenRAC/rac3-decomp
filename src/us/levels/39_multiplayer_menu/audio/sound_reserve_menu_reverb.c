#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005EEFF0 */
extern s32 D_L39_001F852C[];
extern void sound_reserve_reverb_us(s32, s32);

/* Reserves reverb for core 2 using the menu sound parameter. */
void sound_reserve_menu_reverb_us(void) {
    sound_reserve_reverb_us(2, D_L39_001F852C[0]);
}
/* localdecomp:end func_L39_005EEFF0 */
