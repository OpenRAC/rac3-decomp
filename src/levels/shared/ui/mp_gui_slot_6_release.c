#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005DA638 */
extern s32 gui_context_index(void);
extern void gui_slot_release_mp(s32);
extern u8 D_L39_00243660[8];
/* Clears the current player's byte in D_L39_00243660 and releases GUI slot 6. */
void mp_gui_slot_6_release(void) {
    D_L39_00243660[gui_context_index()] = 0;
    gui_slot_release_mp(6);
}
/* localdecomp:end func_L39_005DA638 */
