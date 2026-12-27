#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"




/* localdecomp:start func_L39_006A74B8 */
void mp_menu_close(s32);
void music_play_random_mp(s32, s32, s32);
s32 mp_menu_slot_pop();

/* from rac4-decomp's func_L00_007457B0, renamed */
/* Pop the results page and reset the shared display effect. */
void mp_results_close(s32 screen) {
    mp_menu_slot_pop();
    mp_menu_close(screen);
    music_play_random_mp(0, 0, 0x400);
}
/* localdecomp:end func_L39_006A74B8 */
