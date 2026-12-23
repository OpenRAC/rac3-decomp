#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00610490 */
/*
 * Returns the word at +0 of the object p.
 */
extern s32 gui_screen_get_state_mp();

s32 gui_screen_get_state_mp(void *obj) {
    return *(s32 *)((u8 *)obj + 0x0);
}
/* localdecomp:end func_L39_00610490 */
