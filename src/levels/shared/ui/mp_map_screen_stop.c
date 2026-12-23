#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005DE6B8 */
extern u8 mp_map_open;
extern s32 gui_slot_release_mp();
/* Stop callback of the multiplayer map screen: clears its open flag and releases GUI slot 23. */
void mp_map_screen_stop(void) {
    mp_map_open = 0;
    gui_slot_release_mp(23);
}
/* localdecomp:end func_L39_005DE6B8 */
