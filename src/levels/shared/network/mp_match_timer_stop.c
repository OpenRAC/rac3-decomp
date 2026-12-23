#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005E2B30 */
extern u8 mp_match_timer_open;
extern s32 gui_slot_release_mp();
/* Stop callback of the match timer HUD: clears its open flag and releases GUI slot 22. */
void mp_match_timer_stop(void) {
    mp_match_timer_open = 0;
    gui_slot_release_mp(22);
}
/* localdecomp:end func_L39_005E2B30 */
