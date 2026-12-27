#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00598770 */
extern s32 D_L39_0025F4D4[];

/*
 * Stores the state of the multiplayer menu. Nothing in src/ calls this setter and nothing reads
 * the word either, so its meaning is unknown.
 */
void mp_menu_state_set(s32 value) {
    D_L39_0025F4D4[0] = value;
}
/* localdecomp:end func_L39_00598770 */
